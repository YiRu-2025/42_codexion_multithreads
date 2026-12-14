/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:49:31 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 17:18:51 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int  ft_atol(char *s, long *val)
{
    long    num;
    int     i;

    if (!s || !s[0])
        return (-1);
    num = 0;
    i = 0;
    if (strlen(s) > 10)
        return (-1);
    while (s[i])
    {
        if (s[i] < '0' || s[i] > '9')
            return (-1);
        num = num * 10 + (s[i] - '0');
        if (num > 2147483647L)
            return (-1);
        i++;
    }
    *val = num;
    return (0);
}

static int  ft_strategy(char *s, int *strategy)
{
    if (strcmp(s, "edf") == 0)
        *strategy = STRATEGY_EDF;
    else if (strcmp(s, "fifo") == 0)
        *strategy = STRATEGY_FIFO;
    else
        return (-1);
    return (0);
}

static void ft_setarg(t_args *arg, long *v)
{
    arg->n_coders = (int)v[0];
    arg->burnout = v[1];
    arg->compile = v[2];
    arg->debug = v[3];
    arg->refactor = v[4];
    arg->required = v[5];
    arg-> cooldown = v[6];
}

static int  check_range(t_args *arg)
{
    if (arg->n_coders < 1 || arg->required < 1)
        return (-1);
    if (arg->burnout < 1 || arg->compile < 1)
        return (-1);
    return (0);
}

int parse_input(int ac, char **av, t_args *arg)
{
    long    v[7];
    int     i;
    
    if (ac != 9)
        return (-1);
    i = 0;
    while (i < 7)
    {
        if (ft_atol(av[i + 1], &v[i]) != 0)
            return (-1);
        i++;
    }
    if (ft_strategy(av[8], &arg->strategy) != 0)
        return (-1);
    ft_setarg(arg, v);    
    return (check_range(arg));
}