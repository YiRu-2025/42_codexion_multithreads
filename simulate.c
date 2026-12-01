/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:36:31 by yru               #+#    #+#             */
/*   Updated: 2026/12/01 17:46:03 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
compiling routine
1. take dongles
2. compile: write compile, update last compile, update compile count*/


/*
wait all coders, synchronize the start*/

void	*simulation(void *data)
{
	t_coder	*coder;

	coder = (t_coder *)data;
	//spinlock
	wait_all_threads(coder->table);
	
	// set last compile time
	while (!simulation_finished(coder->table))
	{
		// am i full?
		if (coder->full) // todo: thread safe?
			break;
			
		// compile
		compiling(coder);
		
		// debug -> write_status & precise usleep
		write_status(DEBUGGING, coder, DEBUG_MODE);
		precise_usleep(coder->table->time_to_debug, coder->table);
		
		// refactor
		refactoring(coder);
	}
}

/*
actual simulation

- if no compiles required, return 
	- if only one coder -> ad hoc function
- create all threads, all coders
- create a monitor thread -> death or finish
- synchronize the begining of the simulation
		- pthread_create -> coder start running
		- every coder start simutaneously
- join everyone
*/
void	simulation_start(t_table	*table)
{
	int	i;

	i = 0;
	if (table->nbr_compile_required == 0)
		return ; // back to main, clean
	else if (table->coder_nbr == 1)
		; // todo
	else
		while (i++ < table->coder_nbr)
			safe_thread_handle(&table->coders[i].thread_id, simulation, &table->coders[i], CREATE);
	// start of simulation		
	table->start_simulation = gettime(MILISEC);
	
	// now all threads are ready
	set_bool(&table->log_mutex, &table->all_threads_ready, true);
	
	// wait for everyone
	i = 0;
	while (i++ < table->coder_nbr)
		safe_thread_handle(&table->coders[i].thread_id, NULL, NULL, JOIN);
	
	// if we manage to this line, all coders finished required compile
	
}