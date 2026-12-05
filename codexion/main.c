/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:31:33 by yru               #+#    #+#             */
/*   Updated: 2026/12/05 16:39:01 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
/*
* the main is a TL;DR of the program
* program    coder_nbr time_burnout time_compile time_debug time_refactor request_compile cooldown strategy
* 0          1         2            3            4          5             6               7        8
* ./a.out    5         700          100          100        300           6               100      edf
*/

int main(int ac, char** av){
    t_table table;

    if (ac == 9){
        // 1) parse
        parse_input(&table, av);

        // 2) create te actual thing
        data_init(&table);

        // // 3) start simulation
        // simulation_start(&table);

        // // 4) no leaks -> coders all finished | 1 coder burnout
        // clean(&table);
        return (0);
    }
    else
        error_exit("wrong number of inputs");
}