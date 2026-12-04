/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:31:33 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 17:31:34 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
/*
* the main is a TL;DR of the program
* ./codexion 5 20 10 3 3 6 2 edf
*/

void main(int ac, char** av){
    t_table table;

    if (ac == 9){
        // 1) parse
        parse_input(&table, av);

        // 2) create te actual thing
        data_init(&table);

        // 3) start simulation
        simulation_start(&table);

        // 4) no leaks -> coders all finished | 1 coder burnout
        clean(&table);
    }
    else
        error_exit("wrong number of inputs");
}