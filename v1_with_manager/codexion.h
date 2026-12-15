#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

# define STRATEGY_FIFO 0
# define STRATEGY_EDF 1

typedef pthread_mutex_t t_mtx;
typedef pthread_cond_t t_cond;

typedef struct s_args
{
	int		n_coders;
	long	burnout;
	long	compile;
	long	debug;
	long	refactor;
	int		required;
	long	cooldown;
	int		strategy;
} t_args;

typedef struct s_node
{
	long	key;
	long	seq;
	int		id;
} t_node;

typedef struct s_heap
{
	t_node	*data;
	int		size;
	int		cap;
} t_heap;

typedef struct s_dongle
{
	int		in_use;
	long	able_time;
} t_dongle;

typedef struct s_manager
{
	t_mtx	mtx;
	t_cond	cond;
	t_heap	queue;
	long	next_seq;
	int		initialized;
} t_manager;

typedef struct s_table t_table;
typedef struct s_coder
{
	int			id;
	int			compile_cnt;
	int			resource_granted;
	long		last_comp_time;
	t_mtx		mtx;
	pthread_t	thread;
	t_dongle	*fst_dongle;
	t_dongle	*scd_dongle;
	t_table		*table;
} t_coder;

struct s_table
{
	t_args		arg;
	long		start_time;
	int			stop;
	int			started;
	int			monitor_on;
	int			coder_ready;
	int			log_ready;
	t_mtx		log_mtx;
	pthread_t	monitor;
	t_dongle	*dongles;
	t_coder		*coders;
	t_manager	manager;
};

int		parse_input(int ac, char **av, t_args *arg);
int		initial(t_table *table);
int		simulation(t_table *table);
void	* coder_func(void *data);
void	* monitor_func(void *data);
int		resource_request(t_coder *coder);
void	resource_release(t_coder *coder);
void	resource_manager_wake(t_table *table);
void	resource_manager_destroy(t_manager *manager);
int		heap_push(t_heap *hp, t_node node);
t_node	heap_pop(t_heap *hp);
t_node	heap_remove(t_heap *hp, int index);
int		heap_init(t_heap *hp, int cap);
void	heap_free(t_heap *hp);
long	gettime_ms(void);
void	print_phase(t_coder *c, char *msg, long sleeptime);
void	smart_sleep(t_table *table, long ms);
void	end_simulation(t_table *table, int id);
int		sim_stopped(t_table *table);
void	log_statue(t_coder *coder, char *msg);
void	join_threads(t_table *table);
void	clean_all(t_table *table);

#endif
