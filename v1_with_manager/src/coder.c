#include "codexion.h"

static int compiling(t_coder *coder, long compile_time)
{
	if (!resource_request(coder))
		return (0);
	pthread_mutex_lock(&coder->mtx);
	coder->last_comp_time = gettime_ms();
	pthread_mutex_unlock(&coder->mtx);
	print_phase(coder, "is compiling", compile_time);
	if (!sim_stopped(coder->table))
	{
		pthread_mutex_lock(&coder->mtx);
		coder->compile_cnt++;
		pthread_mutex_unlock(&coder->mtx);
	}
	resource_release(coder);
	return (1);
}

void *coder_func(void *data)
{
	t_coder *coder;
	t_args *arg;

	coder = (t_coder *)data;
	arg = &coder->table->arg;
	if (arg->n_coders == 1)
	{
		resource_request(coder);
		while (!sim_stopped(coder->table))
			usleep(200);
		return (NULL);
	}
	while (!sim_stopped(coder->table))
	{
		if (!compiling(coder, arg->compile))
			break ;
		print_phase(coder, "is debugging", arg->debug);
		print_phase(coder, "is refactoring", arg->refactor);
	}
	return (NULL);
}
