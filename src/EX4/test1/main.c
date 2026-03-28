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
    
    char *p = mem_alloc( 42 ); 
    assert( p != NULL ); // regarde si l'allocation a fonctionné
    printf("allocated 42 bytes at %p\n", p);
    //mem_show_heap();

        char *p2 = mem_alloc( 42 ); 
    assert( p2 != NULL ); 
    printf("allocated 42 bytes at %p\n", p2);
    //mem_show_heap();

        char *p3 = mem_alloc( 42 ); 
    assert( p3 != NULL ); 
    printf("allocated 42 bytes at %p\n", p3);
    //mem_show_heap();


        char *p4 = mem_alloc( 42 ); 
    assert( p4 != NULL ); 
    printf("allocated 42 bytes at %p\n", p4);
    //mem_show_heap();


        char *p5 = mem_alloc( 42 ); 
    assert( p5 != NULL ); 
    printf("allocated 42 bytes at %p\n", p5);
    //mem_show_heap();


        char *p6 = mem_alloc( 42 ); 
    assert( p6 != NULL ); 
    printf("allocated 42 bytes at %p\n", p6);
    //mem_show_heap();

        char *p7 = mem_alloc( 42 ); 
    assert( p7 != NULL ); 
    printf("allocated 42 bytes at %p\n", p7);
    //mem_show_heap();

    char* tiny = mem_alloc(9);  // 9 arrondi 16 (multiple de 8 juste au dessus), +8 header = 24
    mem_show_heap();
printf("tiny = %p (doit réussir grâce à un bloc de 24 libre)\n", tiny);



}