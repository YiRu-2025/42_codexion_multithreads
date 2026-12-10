/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:05:20 by yru               #+#    #+#             */
/*   Updated: 2026/12/06 17:08:59 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <assert.h> //tests
# include <stdio.h> // printf
# include <stdlib.h> // malloc, free
# include <unistd.h> // write, usleep
# include <stdbool.h>
# include <pthread.h> // mutex: init destroy lock unlock
                     // thread: create join detach
# include <time.h> // clock_gettime()
# include <stdint.h> // struct timespec
# include <limits.h> // INT_MAX
# include <string.h> // strcmp
# include <errno.h>

# define DEBUG_MODE 1

typedef int64_t t_time_us;
/*
coder states
*/
typedef enum e_coder_status
{
    WAITING,
    COMPILING,
    DEBUGGING,
    REFACTORING,
    FINISHED,
    BURNED_OUT
}   t_coder_status;
    
/*
opration code for mutex | thread funcs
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
    SIGNAL,
    BROADCAST,
    WAIT,
    TIMEWAIT,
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
typedef pthread_cond_t  t_cond;

/*
* IOU for compile
*/
typedef struct s_table t_table;
/*
* DONGLE
*/
typedef struct s_dongle
{
    int     id;
    bool    in_use;
    int     owner_id;
    long    available_at;  // the able time to be used after cooldown
    t_mtx   dongle_mtx;
}   t_dongle;

/*
* CODER
* ./codexion 5 20 10 3 3 6 2 edf
* ./codexion 5 20 10 3 3 6 2 fifo
*/
typedef struct s_coder
{
    int         id;
    pthread_t   thread_id; // a coder is a thread
    
    t_dongle    *left_dongle;
    t_dongle    *right_dongle;
    
    long        compile_cnt;
    long        last_compile_start; // time passed from last compile
    long        ddl; // keyvalue of edf sorting
    long        rqst_seq; // the sequence number when request enters into system
    
    bool        full;
    bool        waiting;
    bool        compiling;
    
    t_table     *table;
    t_mtx       coder_mtx; // used by monitor for races
}   t_coder;

/*
* scheduler
*/
typedef struct s_heap
{
    t_coder  **array;
    int      size;
    int      capacity;
}   t_heap;

typedef enum e_type
{
    FIFO,
    EDF,
}   t_type;

typedef struct s_scheduler
{
    t_mtx   mutex;
    t_heap  hp;
    // FIFO: compare rqst_seq. EDF: compare ddl, if same then rqst_seq
    long    nxt_rqst_seq;
}   t_scheduler;

/*
* TABLE
* ./codexion 5 700 100 300 200 6 100 edf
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
    
    long    start_time;
    bool    end_simulation;
    bool    all_coders_full;

    t_dongle    *dongles; // array dongles
    t_coder     *coders; // array coders

    // Scheduler and synchronization fields
    t_scheduler scheduler;
    t_type      strategy;
    pthread_t   monitor;

    t_mtx       state_mutex;
    t_mtx       log_mutex; // avoid race while reading from table

    t_cond  start_cond;  // notify all coders start
    t_cond  ready_cond;  // nofity monitor after all coders ready
    t_cond  state_cond;  // wake up waiting threads after simulation ends or state change
    t_cond  scheduler_cond; // notify scheduler for new request or resource state change  
}   t_table;

// *** PROTOTYES ***

// utils
void         error_exit(const char *msg);
t_time_us    get_time(void);
void         sleeping(t_time_us duration);

// safe func for memory, thread, mutex, cond
void    *safe_malloc(size_t bytes);
void    safe_cond_handle(t_cond *cond, t_opcode op, t_mtx * mtx);
void    safe_mutex_handle(t_mtx *mtx, t_opcode op);
void    safe_thread_handle(pthread_t *thread, void *(*foo)(void *),
                           void *data, t_opcode op);
int     cond_timedwait_us(t_cond *cond, t_mtx *mutex,
        t_time_us deadline);

// parsing
void    parse_input(t_table *table, char **av);

// initialization
void	data_init(t_table *table);

// heap
void        heap_init(t_heap *heap, long capacity);
void        heap_destroy(t_heap *heap);
bool        heap_push(t_heap *heap, t_coder *coder);
t_coder     *heap_pop(t_heap *heap);
t_coder     *heap_peek(t_heap *heap);
bool        heap_remove(t_heap *heap, t_coder *coder);

#endif