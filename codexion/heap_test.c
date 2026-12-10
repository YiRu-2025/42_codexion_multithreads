
#include "codexion.h"
#include <assert.h>

int main(void)
{
    t_table table;
    t_heap heap;
    t_coder coders[3];

    // table.strategy = FIFO;

    coders[0].table = &table;
    coders[1].table = &table;
    coders[2].table = &table;

    table.strategy = EDF;

    coders[0].ddl = 300;
    coders[1].ddl = 100;
    coders[2].ddl = 200;

    coders[0].rqst_seq = 3;
    coders[1].rqst_seq = 1;
    coders[2].rqst_seq = 2;

    heap_init(&heap, 3);

    assert(heap_push(&heap, &coders[0]));
    assert(heap_push(&heap, &coders[1]));
    assert(heap_push(&heap, &coders[2]));

    assert(heap.size == 3);
    assert(heap_peek(&heap) == &coders[1]);

    assert(heap_pop(&heap) == &coders[1]);
    assert(heap_pop(&heap) == &coders[2]);
    assert(heap_pop(&heap) == &coders[0]);

    assert(heap.size == 0);
    assert(heap_pop(&heap) == NULL);

    heap_destroy(&heap);

    // printf("FIFO heap test passed\n");
    printf("EDF heap test passed\n");
    return (0);
}
