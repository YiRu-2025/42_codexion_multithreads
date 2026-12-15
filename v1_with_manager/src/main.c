/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 12:37:41 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 16:02:54 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int  print_error(int error_type)
{
    if (error_type == 1)
    {
        fprintf(stderr, "Usage: ./codexion number_of_coders time_to_burnout ");
        fprintf(stderr, "time_to_compile time_to_debug time_to_refactor ");
        fprintf(stderr, "number_of_compiles_required dongle_cooldown scheduler\n");
        fprintf(stderr, "  scheduler: fifo | edf (values: non-negative ints)\n");
    }
    else if (error_type == 2)
        fprintf(stderr, "Error: initialization failed\n");
	else
        fprintf(stderr, "Error: could not start threads\n");
    return (1);
}

int main(int ac, char **av)
{
    t_table table;

    memset(&table, 0, sizeof(table));
    if (parse_input(ac, av, &table.arg) != 0)
        return print_error(1);
    if (initial(&table) != 0)
    {
        clean_all(&table);
        return print_error(2);
    }
    if (simulation(&table) != 0)
    {
        join_threads(&table);
        clean_all(&table);
        return (print_error(3));
    }
    join_threads(&table);
    clean_all(&table);
    return (0);
}