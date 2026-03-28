#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#include "mem.h"

int main()
{
    // initialize the allocator
    mem_init();
    mem_show_heap();

    char *p200 = mem_alloc(200);
    assert(p200 != NULL);
    printf("alloc 200: %p\n", p200);
    mem_show_heap();

    char *p300_fail = mem_alloc(300);
    printf("alloc 300 (sans free): %p (attendu: NULL)\n", p300_fail);
    assert(p300_fail == NULL);
    mem_show_heap();

    mem_release(p200);
    printf("free 200\n");
    mem_show_heap();

    char *p300 = mem_alloc(300);
    assert(p300 != NULL);
    printf("alloc 300 (apres free 200): %p\n", p300);
    mem_show_heap();

}