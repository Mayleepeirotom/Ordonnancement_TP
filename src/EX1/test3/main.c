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
    
    char * p200 = mem_alloc(200);
    printf("p200 = %p (allocation de 200 octets)\n", p200);
    mem_show_heap();
}
