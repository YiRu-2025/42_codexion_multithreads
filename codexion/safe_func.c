/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_func.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:53:06 by yru               #+#    #+#             */
/*   Updated: 2026/12/06 17:00:13 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
module containing wrapper funcs with embedded controls on return
*/

void *safe_malloc(size_t bytes)
{
    void *res;
    
    if (bytes > SIZE_MAX)
        error_exit("over available memory");
    res = malloc(bytes);
    if (res == NULL)
        error_exit("Error with malloc");
    return (res);
}
/*
thread safe
*/
static void handle_thread_error(int status, t_opcode op)
{
    if (status == 0)
        return ;
    if (status == EINVAL && op == CREATE)
        error_exit("Invalid settings in attr.");
    else if (status == EINVAL && (op == JOIN || op == DETACH))
        error_exit("thread is not a joinable thread.");
    else if (status == EDEADLK)
        error_exit("A deadlock was detected; or thread specifies the calling thread.");
    else if (status == EBUSY)
        error_exit("The mutex is currently locked.");
    else if (status == EPERM)
        error_exit("No permission to set the scheduling policy and parameters specified in attr.");
    else if (status == EAGAIN)
        error_exit("Insufficient resources to create another thread.");
    else if (status == ESRCH)
        error_exit("No thread with the ID thread could be found.");
    error_exit("unknown error number in thread");
}

void    safe_thread_handle(pthread_t *thread, void *(*foo)(void *),
        void *data, t_opcode op)
{
    if (op == CREATE)
        handle_thread_error(pthread_create(thread, NULL, foo, data), op);
    else if (op == JOIN)
        handle_thread_error(pthread_join(*thread, NULL), op);
    else if (op == DETACH)
        handle_thread_error(pthread_detach(*thread), op);
    else
        error_exit("wrong operation code for thread_handle");
}

/*
mutex safe
*/
static void handle_mtx_error(int status, t_opcode op)
{
    if (status == 0)
        return ;
    if (status == EINVAL && (op == LOCK || op == UNLOCK))
        error_exit("The mutex has not been properly initialized.");
    else if (status == EDEADLK)
        error_exit("The mutex is already locked by the calling thread ('error checking' mutexes only).");
    else if (status == EBUSY)
        error_exit("The mutex is currently locked.");
    else if (status == EPERM)
        error_exit("The calling thread does not own the mutex ('error checking' mutexes only).");
    error_exit("unknown error in mutex");
}


void safe_mutex_handle(t_mtx *mtx, t_opcode op)
{
    if (op == LOCK)
        handle_mtx_error(pthread_mutex_lock(mtx), op);
    else if (op == UNLOCK)
        handle_mtx_error(pthread_mutex_unlock(mtx), op);
    else if (op == INIT)
        handle_mtx_error(pthread_mutex_init(mtx, NULL), op);
    else if (op == DESTROY)
        handle_mtx_error(pthread_mutex_destroy(mtx), op);
    else
        error_exit("wrong operation code for mutex handle");
}

static void handle_cond_error(int status, t_opcode op)
{
    if (status == 0)
        return ;
    else if (status == EBUSY && op == DESTROY)
        error_exit("Some threads are currently waiting on cond.");
    error_exit("unknown condition variable error");
}

void    safe_cond_handle(t_cond *cond, t_opcode op, t_mtx * mtx)
{
    if (op == INIT)
        handle_cond_error(pthread_cond_init(cond, NULL), op);
    else if (op == BROADCAST)
        handle_cond_error(pthread_cond_broadcast(cond), op);
    else if (op == SIGNAL)
        handle_cond_error(pthread_cond_signal(cond), op);
    else if (op == WAIT)
        handle_cond_error(pthread_cond_wait(cond, mtx), op);
    else
        error_exit("wrong operation code for condtion variable handle");
}

int cond_timedwait_us(t_cond *cond, t_mtx *mutex,
        t_time_us deadline)
{
    struct timespec now_real;
    struct timespec abstime;
    t_time_us remaining;

    remaining = deadline - get_time();
    if (remaining <= 0)
        return (ETIMEDOUT);
    if (clock_gettime(CLOCK_REALTIME, &now_real) != 0)
        error_exit("clock_gettime failed");
    abstime.tv_sec = now_real.tv_sec + remaining / 1000000;
    abstime.tv_nsec = now_real.tv_nsec
        + (remaining % 1000000) * 1000;
    if (abstime.tv_nsec >= 1000000000)
    {
        abstime.tv_sec++;
        abstime.tv_nsec -= 1000000000;
    }
    return (pthread_cond_timedwait(cond, mutex, &abstime));
}