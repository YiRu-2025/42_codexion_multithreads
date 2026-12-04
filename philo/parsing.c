/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:51:41 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 16:37:54 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static inline bool is_digit(char c){
    return (c >= '0' && c <= '9');
}

static inline bool is_space(char c){
    return ((c >= 9 && c <= 13) || c == 32);
}
/*
1. check negatives
2. check if the number is legit
3. check for int_max: check for len(str) > 10 ? yes, then over int_max
                      (2_147_483_647 -> 9_999_999_999) still need to check
return to ptr
    why? the valid position of digit
*/
static const char *valid_input(const char *str)
{
    int         len;
    const char  *nbr;

    len = 0;

    while (is_space(*str))
        str++;

    if (*str == '+')
        str++;
    else if (*str == '-')
        error_exit("Should be positive value only");

    if (!is_digit(*str))
        error_exit("The input is not a correct digit");

    nbr = str;

    while (is_digit(*str))
    {
        len++;
        str++;
    }

    if (len > 10)
        error_exit("The value over INT_MAX limit");

    while (is_space(*str))
        str++;

    if (*str != '\0')
        error_exit("Invalid input");

    return (nbr);
}

static long ft_atol(const char *str)
{
    long num;

    num = 0;
    str = valid_input(str);

    while (is_digit(*str))
    {
        if (num > (INT_MAX - (*str - '0')) / 10)
            error_exit("The value over INT_MAX limit");

        num = num * 10 + (*str - '0');
        str++;
    }
    return (num);
}


/* ./codexion 5 20 10 3 3 6 2 edf
1. actual numbers
2. inside INT_MAX
3. timestamps > 60ms

usleep func wants usec not ms
*/

void parse_input(t_table *table, char **av){
    table->coder_nbr = ft_atol(av[1]);
    if (table->coder_nbr < 1)
        error_exit("coder should be at least 1.");
    table->time_to_burnout = ft_atol(av[2]) * 1e3; // ms -> us
    table->time_to_compile = ft_atol(av[3]) * 1e3;
    table->time_to_debug = ft_atol(av[4]) * 1e3;
    table->time_to_refactor = ft_atol(av[5]) * 1e3;
    table->nbr_compile_required = ft_atol(av[6]);
    table->dongle_cooldown = ft_atol(av[7]) * 1e3;
    if (table->time_to_burnout < 6e4
        || table->time_to_compile < 6e4
        || table->time_to_debug < 6e4
        || table->time_to_refactor < 6e4)
        error_exit("Use timestamps major than 60 ms");
    if (strcmp(av[8], "fifo") == 0)
        table->strategy = FIFO;
    else if (strcmp(av[8], "edf") == 0)
        table->strategy = EDF;
    else
        error_exit("Invalid schedule strategy");
}