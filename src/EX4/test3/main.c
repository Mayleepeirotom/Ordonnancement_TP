#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#include "mem.h"

int main()
{
    // initialise l'allocateur
    mem_init();
    mem_show_heap();
    
    char *p200 = mem_alloc(200);
    printf("\nalloc 200 -> %p\n", p200);
    mem_show_heap();

    mem_release(p200);
    printf("\nrelease 200\n");
    mem_show_heap();

    char *p300 = mem_alloc(300);
    printf("\nalloc 300 -> %p  (attendu: NULL sans fusion)\n", p300);
    mem_show_heap();

    return 0;
}


