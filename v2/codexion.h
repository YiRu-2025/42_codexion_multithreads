/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:59:06 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 17:14:15 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

// header import
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>  // malloc, free
# include <string.h>
# include <sys/time.h>
# include <unistd.h>  // usleep

# define STRATEGY_FIFO 0
# define STRATEGY_EDF 1

typedef pthread_mutex_t t_mtx;
typedef pthread_cond_t  t_cond;

typedef struct s_args
{
    int	    n_coders;
	long	burnout;
	long	compile;
	long	debug;
	long	refactor;
	int 	required;
	long   	cooldown;
	int		strategy;
}           t_args;

typedef struct s_node
{
    long    key;
    long    seq;
    int     id;
}           t_node;

typedef struct s_heap
{
    t_node  *data;
    int    size;
    int    cap;
}          t_heap;

typedef struct s_dongle
{
    t_mtx   mtx;
    t_cond  cond;
    int     in_use;
    long    able_time;
    long    seq;
    t_heap  queue;
}           t_dongle;

typedef struct s_table t_table;
typedef struct s_coder
{
    int         id;
    int         compile_cnt;
    long        last_comp_time;
    t_mtx       mtx;
    pthread_t   thread;
    t_dongle    *fst_dongle;
    t_dongle    *scd_dongle;
    t_table     *table;
}               t_coder;

struct  s_table
{
    t_args      arg;
    long        start_time;
    int        stop;
    int        started;
    int        monitor_on;
    int        dongle_ready;
    int        coder_ready;
    t_mtx       log_mtx;
    pthread_t   monitor;
    t_dongle    *dongles;
    t_coder     *coders;
};

// parse input
int parse_input(int ac, char **av, t_args *arg);

// initialize program
int initial(t_table *table);

// simulation
int simulation(t_table *table);

// coder func
void    *coder_func(void *data);

// monitor func
void	*monitor_func(void *data);

// dongle
int     dongle_take(t_coder *coder, t_dongle *d);
void    dongle_release(t_coder *c, t_dongle *d);
void    dongle_destroy(t_dongle *d);

// heap
int     heap_push(t_heap *hp, t_node node);
t_node  heap_pop(t_heap *hp);
int     heap_init(t_heap *hp, int cap);
void    heap_free(t_heap *hp);

// utils
long    gettime_ms(void);
void    print_phase(t_coder *c, char *msg, long sleeptime);
void	smart_sleep(t_table *table, long ms);
void    end_simulation(t_table *table, int id);
int     sim_stopped(t_table *table);
void    log_statue(t_coder *coder, char *msg);
void    join_threads(t_table *table);
void    clean_all(t_table *table);

#endif