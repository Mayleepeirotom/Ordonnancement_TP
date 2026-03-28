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
    
    char *p = mem_alloc( 42 ); 
     assert( p != NULL ); // Vérifier que l'allocation s'est effectuée avec succès.
     printf("allocated 42 bytes at %p\n", p);
     mem_show_heap();


    char *p2 = mem_alloc(42);
    assert(p2 != NULL);
    printf("allocated another 42 bytes at %p\n", p2);
    mem_show_heap();

    char *p3 = mem_alloc(42); 
    assert(p3 != NULL);
    printf("allocated 42 bytes at %p\n", p3); 
    mem_show_heap();

    char *p4 = mem_alloc(42); 
    assert(p4 != NULL);       
    printf("allocated 42 bytes at %p\n", p4);
    mem_show_heap();

    char *p5 = mem_alloc(42); 
    assert(p5 != NULL);
    printf("allocated 42 bytes at %p\n", p5);
    mem_show_heap();

    char *p6 = mem_alloc(42); 
    assert(p6 != NULL);
    printf("allocated 42 bytes at %p\n", p6);
    mem_show_heap();
    

// VERSION AVEC BOUCLE PLUS COURTE : 

/*
for (int i = 0; i < 6; i++) {
    char *p = mem_alloc(42);
    printf("Bloc %d : %p\n", i, p);
}
mem_show_heap();
*/


}
