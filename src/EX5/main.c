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
    
    //char *p = mem_alloc( 42 ); 
    //assert( p != NULL ); // check whether the allocation was successful
    //printf("allocated 42 bytes at %p\n", p);
    //mem_show_heap();

    char* p1 = mem_alloc(100);   
    printf("\nalloc(100) -> %p\n", p1);
    assert(p1 != NULL);
    mem_show_heap();

    char* p2 = mem_alloc(200);   
    printf("\nalloc(200) -> %p\n", p2);
    assert(p2 != NULL);
    mem_show_heap();

    mem_release(p1);
    printf("\nfree(100)\n");
    mem_show_heap();

    mem_release(p2);
    printf("\nfree(200)\n");
    mem_show_heap();

    return 0;


}
