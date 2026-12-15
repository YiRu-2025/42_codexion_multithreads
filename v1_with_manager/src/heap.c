/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 13:50:50 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 15:53:34 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int heap_init(t_heap *hp, int cap)
{
    hp->size = 0;
    hp->cap = cap;
    hp->data = malloc(sizeof(t_node) * cap);
    if (!hp->data)
        return (-1);
    return (0);
}

void    heap_free(t_heap *hp)
{
    free(hp->data);
    hp->data = NULL;
    hp->size = 0;
}

static int  priority(t_node *a, t_node *b)
{
    if (a->key != b->key)
        return (a->key < b->key);
    return (a->seq < b->seq);
}

static void swap_nodes(t_node *a, t_node *b)
{
    t_node  t;

    t = *a;
    *a = *b;
    *b = t;
}

static void sift_up(t_heap *hp, int i)
{
    int parent;

    while (i > 0)
    {
        parent = (i - 1) / 2;
        if (!priority(&hp->data[i], &hp->data[parent]))
            break;
        swap_nodes(&hp->data[i], &hp->data[parent]);
        i = parent;
    }
}

static void    sift_down(t_heap *hp, int i)
{
    int mini;
    int l;
    int r;

    while (1)
    {
        mini = i;
        l = 2 * i + 1;
        r = l + 1;
        if (l < hp->size && priority(&hp->data[l], &hp->data[mini]))
            mini = l;
        if (r < hp->size && priority(&hp->data[r], &hp->data[mini]))
            mini = r;
        if (mini == i)
            break;
        swap_nodes(&hp->data[i], &hp->data[mini]);
        i = mini;
    }
}

int heap_push(t_heap *hp, t_node node)
{
    if (hp->size >= hp->cap)
        return (-1);
    hp->data[hp->size] = node;
    hp->size++;
    sift_up(hp, hp->size - 1);
    return (0);
}

t_node heap_remove(t_heap *hp, int index)
{
	t_node removed;

	removed = hp->data[index];
	hp->size--;
	if (index < hp->size)
	{
		hp->data[index] = hp->data[hp->size];
		if (index > 0 && priority(&hp->data[index],
			&hp->data[(index - 1) / 2]))
			sift_up(hp, index);
		else
			sift_down(hp, index);
	}
	return (removed);
}

t_node  heap_pop(t_heap *hp)
{
    t_node  top;

    top = hp->data[0];
    hp->size--;
    hp->data[0] = hp->data[hp->size];
    sift_down(hp, 0);
    return (top);
}