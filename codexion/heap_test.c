#include "codexion.h"


int main(void)
{
    t_heap      heap;
    t_coder     coders[3];
    t_coder     *coder;

    heap_init(&heap, 3);

    coders[0].rqst_seq = 3;
    coders[1].rqst_seq = 1;
    coders[2].rqst_seq = 2;

    heap_push(&heap, &coders[0]);
    heap_push(&heap, &coders[1]);
    heap_push(&heap, &coders[2]);

    assert(heap.size == 3);

    coder = heap_pop(&heap);
    assert(coder == &coders[1]);

    coder = heap_pop(&heap);
    assert(coder == &coders[2]);

    coder = heap_pop(&heap);
    assert(coder == &coders[0]);

    assert(heap.size == 0);

    heap_destroy(&heap);
    assert(heap.array == NULL);
    assert(heap.size == 0);

    printf("Heap FIFO test passed\n");
    return (0);
}