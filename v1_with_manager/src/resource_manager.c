#include "codexion.h"

static int node_before(t_node *a, t_node *b)
{
	if (a->key != b->key)
		return (a->key < b->key);
	return (a->seq < b->seq);
}

static long request_key(t_coder *coder)
{
	long key;

	if (coder->table->arg.strategy == STRATEGY_FIFO)
		return (0);
	pthread_mutex_lock(&coder->mtx);
	key = coder->last_comp_time + coder->table->arg.burnout;
	pthread_mutex_unlock(&coder->mtx);
	return (key);
}

static int requests_conflict(t_coder *a, t_coder *b)
{
	return (a->fst_dongle == b->fst_dongle
		|| a->fst_dongle == b->scd_dongle
		|| a->scd_dongle == b->fst_dongle
		|| a->scd_dongle == b->scd_dongle);
}

static int resources_ready(t_coder *coder, long now)
{
	t_dongle *a;
	t_dongle *b;

	a = coder->fst_dongle;
	b = coder->scd_dongle;
	if (a->in_use || now < a->able_time)
		return (0);
	if (b != a && (b->in_use || now < b->able_time))
		return (0);
	return (1);
}

static int blocked_by_older(t_table *table, int index)
{
	int i;
	t_node *candidate;
	t_node *other;
	t_coder *coder;
	t_coder *other_coder;

	candidate = &table->manager.queue.data[index];
	coder = &table->coders[candidate->id - 1];
	i = 0;
	while (i < table->manager.queue.size)
	{
		if (i != index)
		{
			other = &table->manager.queue.data[i];
			if (node_before(other, candidate))
			{
				other_coder = &table->coders[other->id - 1];
				if (requests_conflict(coder, other_coder))
					return (1);
			}
		}
		i++;
	}
	return (0);
}

static int best_grantable(t_table *table)
{
	int i;
	int best;
	long now;
	t_node *node;
	t_node *best_node;
	t_coder *coder;

	i = 0;
	best = -1;
	now = gettime_ms();
	while (i < table->manager.queue.size)
	{
		node = &table->manager.queue.data[i];
		coder = &table->coders[node->id - 1];
		if (!blocked_by_older(table, i) && resources_ready(coder, now))
		{
			if (best < 0)
				best = i;
			else
			{
				best_node = &table->manager.queue.data[best];
				if (node_before(node, best_node))
					best = i;
			}
		}
		i++;
	}
	return (best);
}

static void dispatch_requests(t_table *table)
{
	t_manager *manager;
	int index;
	t_node node;
	t_coder *coder;

	manager = &table->manager;
	while (!sim_stopped(table) && manager->queue.size > 0)
	{
		index = best_grantable(table);
		if (index < 0)
			break ;
		node = heap_remove(&manager->queue, index);
		coder = &table->coders[node.id - 1];
		coder->fst_dongle->in_use = 1;
		if (coder->scd_dongle != coder->fst_dongle)
			coder->scd_dongle->in_use = 1;
		coder->resource_granted = 1;
		pthread_cond_broadcast(&manager->cond);
	}
}

static void wait_for_event(t_table *table)
{
	int i;
	long next_time;
	long now;
	t_coder *coder;
	t_dongle *d;
	struct timespec ts;

	next_time = 0;
	i = 0;
	while (i < table->manager.queue.size)
	{
		coder = &table->coders[table->manager.queue.data[i].id - 1];
		d = coder->fst_dongle;
		if (!d->in_use && d->able_time > gettime_ms()
			&& (!next_time || d->able_time < next_time))
			next_time = d->able_time;
		d = coder->scd_dongle;
		if (d != coder->fst_dongle && !d->in_use
			&& d->able_time > gettime_ms()
			&& (!next_time || d->able_time < next_time))
			next_time = d->able_time;
		i++;
	}
	if (next_time)
	{
		now = gettime_ms();
		if (next_time <= now)
			return ;
		ts.tv_sec = next_time / 1000;
		ts.tv_nsec = (next_time % 1000) * 1000000L;
		pthread_cond_timedwait(&table->manager.cond,
			&table->manager.mtx, &ts);
	}
	else
		pthread_cond_wait(&table->manager.cond, &table->manager.mtx);
}

int resource_request(t_coder *coder)
{
	t_table *table;
	t_manager *manager;
	t_node node;
	int granted;

	table = coder->table;
	manager = &table->manager;
	node.id = coder->id;
	node.key = request_key(coder);
	pthread_mutex_lock(&manager->mtx);
	node.seq = manager->next_seq++;
	coder->resource_granted = 0;
	if (heap_push(&manager->queue, node) != 0)
	{
		pthread_mutex_unlock(&manager->mtx);
		return (0);
	}
	while (!sim_stopped(table) && !coder->resource_granted)
	{
		dispatch_requests(table);
		if (!coder->resource_granted && !sim_stopped(table))
			wait_for_event(table);
	}
	granted = coder->resource_granted;
	pthread_mutex_unlock(&manager->mtx);
	if (granted)
	{
		log_statue(coder, "has taken a dongle");
		if (coder->scd_dongle != coder->fst_dongle)
			log_statue(coder, "has taken a dongle");
	}
	return (granted);
}

void resource_release(t_coder *coder)
{
	t_manager *manager;
	long available_at;

	manager = &coder->table->manager;
	pthread_mutex_lock(&manager->mtx);
	available_at = gettime_ms() + coder->table->arg.cooldown;
	coder->fst_dongle->in_use = 0;
	coder->fst_dongle->able_time = available_at;
	if (coder->scd_dongle != coder->fst_dongle)
	{
		coder->scd_dongle->in_use = 0;
		coder->scd_dongle->able_time = available_at;
	}
	dispatch_requests(coder->table);
	pthread_cond_broadcast(&manager->cond);
	pthread_mutex_unlock(&manager->mtx);
}

void resource_manager_wake(t_table *table)
{
	t_manager *manager;

	manager = &table->manager;
	if (!manager->initialized)
		return ;
	pthread_mutex_lock(&manager->mtx);
	pthread_cond_broadcast(&manager->cond);
	pthread_mutex_unlock(&manager->mtx);
}

void resource_manager_destroy(t_manager *manager)
{
	if (!manager->initialized)
		return ;
	heap_free(&manager->queue);
	pthread_cond_destroy(&manager->cond);
	pthread_mutex_destroy(&manager->mtx);
	manager->initialized = 0;
}
