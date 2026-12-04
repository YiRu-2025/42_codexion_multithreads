/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:05:20 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 16:47:22 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h> // printf
#include <stdlib.h> // malloc, free
#include <unistd.h> // write, usleep
#include <stdbool.h>
#include <pthread.h> // mutex: init destroy lock unlock
                     // thread: create join detach
#include <sys/time.h> // gettimeofday
#include <limits.h> // INT_MAX
#include <string.h> // strcmp
#include <errno.h>

# define DEBUG_MODE 1
/*
coder states
*/
typedef enum e_status
{
    COMPILING,
    DEBUGGING,
    REFACTORING,
    TAKE_LEFT_DONGLE,
    TAKE_RIGHT_DONGLE,
    BURNOUT,
}   t_coder_status;
    
/*
opcode for mutex | thread funcs
*/
typedef enum e_opcode
{
    LOCK,
    UNLOCK,
    INIT,
    DESTROY,
    CREATE,
    JOIN,
    DETACH,
}   t_opcode;

typedef enum e_time_code
{
    SEC,
    MILISEC,
    MICROSEC,
}   t_time_code;
/* structures */
/*
* code more readable
*/
typedef pthread_mutex_t t_mtx;

/*
* IOU for compile
*/
typedef struct s_table t_table;
/*
* DONGLE
*/
typedef struct s_dongle
{
    t_mtx   dongle_mtx;
    int     dongle_id;
    bool    in_use;
    long    able_from;  // the able time to be used after cooldown
}   t_dongle;

/*
* CODER
* ./codexion 5 20 10 3 3 6 2 edf
* ./codexion 5 20 10 3 3 6 2 fifo
*/
typedef struct s_coder
{
    int         id;
    long        compile_cnt;
    bool        full;
    long        last_compile_time; // time passed from last compile
    t_dongle    *left_dongle;
    t_dongle    *right_dongle;
    pthread_t   thread_id; // a coder is a thread
    t_table     *table;
    t_mtx       coder_mtx; // used by monitor for races
}   t_coder;

/*
* scheduler
*/
typedef enum e_type
{
    FIFO,
    EDF,
}   t_type;

typedef struct s_scheduler
{
    // t_type  strategy;
    t_mtx   mutex;
    t_coder **queue; // store the waiting coder's address
    int     queue_size;
}   t_scheduler;

/*
* TABLE
* ./codexion 5 20 10 3 3 6 2 edf
the last one is strategy for schedulor, can only be edf or fifo
*/
typedef struct s_table
{
    long    coder_nbr;
    long    time_to_burnout;
    long    time_to_compile;
    long    time_to_debug;
    long    time_to_refactor;
    long    nbr_compile_required;
    long    dongle_cooldown;
    
    long    start_simulation;
    bool    end_simulation;

    t_dongle    *dongles; // array dongles
    t_coder     *coders; // array coders

    // Scheduler and synchronization fields
    t_scheduler scheduler;
    t_type      strategy;
    pthread_t   monitor_thread;

    bool        all_threads_ready;
    long        threads_running_nbr;

    t_mtx       state_mutex;
    t_mtx       log_mutex; // avoid race while reading from table

    pthread_cond_t  start_cond;  // notify all coders start
    pthread_cond_t  ready_cond;  // nofity monitor after all coders ready
    pthread_cond_t  state_cond;  // wake up waiting threads after simulation ends
}   t_table;

// *** PROTOTYES ***

// utils
void    error_exit(const char *msg);
long    gettime(t_time_code time_code);
void    precise_usleep(long usec, t_table *table);
void    clean(t_table *table);

// parsing
void    parse_input(t_table *table, char **av);

// initializing
void	data_init(t_table *table);

// safe funcs
void    *safe_malloc(size_t bytes);
void    safe_mutex_handle(t_mtx *mtx, t_opcode op);
void    safe_thread_handle(pthread_t *thread, void *(*foo)(void *), void *data, t_opcode op);

// setter and getters, very useful to write dry code
void    set_bool(t_mtx *mtx, bool *dest, bool val);
bool    get_bool(t_mtx *mtx, bool *val);
void    set_long(t_mtx *mtx, long *dest, long val);
long    get_long(t_mtx *mtx, long *val);
bool    simulation_finished(t_table *table);

// synchro utils
void    wait_all_threads(t_table *table);

// write status
void    write_status(t_coder_status status, t_coder *coder, bool debug);

// simulation
void	simulation_start(t_table *table);


// monitor
void    *monitor_func(void *data);