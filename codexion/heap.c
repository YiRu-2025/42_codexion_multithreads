/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:08:55 by yru               #+#    #+#             */
/*   Updated: 2026/12/05 18:00:29 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void    heap_init(t_heap *heap, long capacity)
{
    if (!heap || capacity == 0)
        error_exit("invalid heap capacity");
    heap->array = safe_malloc(sizeof(t_coder *) * capacity);
    heap->size = 0;
    heap->capacity = capacity;
}

void    heap_destroy(t_heap *heap)
{
    if (!heap)
        return ;
    free(heap->array);
    heap->array = NULL;
    heap->size = 0;
    heap->capacity = 0;
}

static void swap(t_coder a, t_coder b)
{
    t_coder temp = a;
    a = b;
    b = temp;
}

void    heap_push(t_heap *heap, t_coder *coder)
{
    int i;
    
    if (!heap || !coder || heap->size >= heap->capacity)
        return  ;
    heap->size++;
    i = heap->size - 1;
    heap->array[i] = coder;
    while (i != 0 && heap->array[(i - 1) / 2] < heap->array[i])
    {
        swap(&heap->array[i], &heap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

t_coder *heap_pop(t_heap *heap)
{
    if (heap->size <= 0)
        return NULL;
    heap->size--;
    return heap->array[heap->size];
}