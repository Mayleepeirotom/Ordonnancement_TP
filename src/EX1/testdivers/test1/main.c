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
    
    char * p400 = mem_alloc(400);
    printf("p400 = %p (allocation de 400 octets)\n", p400);
    mem_show_heap();
}