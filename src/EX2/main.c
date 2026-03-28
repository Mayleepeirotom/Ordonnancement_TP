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
    
   /*  char *p = mem_alloc( 42 ); 
     assert( p != NULL ); // check whether the allocation was successful
     printf("allocated 42 bytes at %p\n", p);
     mem_show_heap();
    */
   

char *p = mem_alloc(50);
printf("allocated 42 bytes at %p\n", p);
mem_show_heap();  // -> calcule/affiche avec n=42


char *p2 = mem_alloc(12);
printf("allocated 42 bytes at %p\n", p2);
mem_show_heap();

char *p3 = mem_alloc(1);
printf("allocated 42 bytes at %p\n", p3);
mem_show_heap();
/*char *q = mem_alloc(200);
printf("allocated 42 bytes at %p\n", q);
mem_show_heap();  // -> calcule/affiche avec n=200*/

}
