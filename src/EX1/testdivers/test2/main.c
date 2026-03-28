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
    
    char * p392 = mem_alloc(392);
    printf("p392 = %p (allocation de 392 octets)\n", p392);
    mem_show_heap();
}