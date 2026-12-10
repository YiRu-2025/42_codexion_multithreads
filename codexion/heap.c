
#include "codexion.h"

/*
 * Return true if a has higher priority than b.
 * FIFO: smaller request sequence first.
 * EDF: smaller deadline first; request sequence breaks ties.
 */
static bool higher_priority(t_coder *a, t_coder *b)
{
    if (a->table->strategy == FIFO)
        return (a->rqst_seq < b->rqst_seq);
    if (a->ddl != b->ddl)
        return (a->ddl < b->ddl);
    return (a->rqst_seq < b->rqst_seq);
}

/*
 * Swap two pointers stored in the heap array.
 */
static void swap(t_coder **a, t_coder **b)
{
    t_coder *temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * Move a node upward while it has higher priority than its parent.
 */
static void heapify_up(t_heap *heap, long i)
{
    long parent;

    while (i > 0)
    {
        parent = (i - 1) / 2;
        if (!higher_priority(heap->array[i], heap->array[parent]))
            break;
        swap(&heap->array[i], &heap->array[parent]);
        i = parent;
    }
}

/*
 * Move a node downward while one of its children has higher priority.
 */
static void heapify_down(t_heap *heap, long i)
{
    long left;
    long right;
    long best;

    while (1)
    {
        left = 2 * i + 1;
        right = 2 * i + 2;
        best = i;
        if (left < heap->size
            && higher_priority(heap->array[left], heap->array[best]))
            best = left;
        if (right < heap->size
            && higher_priority(heap->array[right], heap->array[best]))
            best = right;
        if (best == i)
            break;
        swap(&heap->array[i], &heap->array[best]);
        i = best;
    }
}

void heap_init(t_heap *heap, long capacity)
{
    if (!heap || capacity <= 0)
        error_exit("Invalid heap capacity");
    heap->array = safe_malloc(sizeof(t_coder *) * (size_t)capacity);
    heap->size = 0;
    heap->capacity = capacity;
}

void heap_destroy(t_heap *heap)
{
    if (!heap)
        return;
    free(heap->array);
    heap->array = NULL;
    heap->size = 0;
    heap->capacity = 0;
}

bool heap_push(t_heap *heap, t_coder *coder)
{
    long i;

    if (!heap || !coder || heap->size >= heap->capacity)
        return (false);
    heap->array[heap->size] = coder;
    i = heap->size;
    heap->size++;
    heapify_up(heap, i);
    return (true);
}

t_coder *heap_peek(t_heap *heap)
{
    if (!heap || heap->size == 0)
        return (NULL);
    return (heap->array[0]);
}

t_coder *heap_pop(t_heap *heap)
{
    t_coder *top;

    if (!heap || heap->size == 0)
        return (NULL);
    top = heap->array[0];
    heap->size--;
    if (heap->size > 0)
    {
        heap->array[0] = heap->array[heap->size];
        heapify_down(heap, 0);
    }
    heap->array[heap->size] = NULL;
    return (top);
}

bool heap_remove(t_heap *heap, t_coder *coder)
{
    long i;

    if (!heap || !coder)
        return (false);
    i = 0;
    while (i < heap->size && heap->array[i] != coder)
        i++;
    if (i == heap->size)
        return (false);
    heap->size--;
    if (i != heap->size)
    {
        heap->array[i] = heap->array[heap->size];
        if (i > 0
            && higher_priority(heap->array[i],
                heap->array[(i - 1) / 2]))
            heapify_up(heap, i);
        else
            heapify_down(heap, i);
    }
    heap->array[heap->size] = NULL;
    return (true);
}
