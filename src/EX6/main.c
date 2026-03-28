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

// SCÉNARIO 1
char *a1 = mem_alloc(100);   // P pris
char *b1 = mem_alloc(100);   // B
char *c1 = mem_alloc(200);   // S pris

mem_release(b1);             // voisins pris donc pas de fusion
printf("Scénario 1 : free(B) avec deux voisins PRIS (pas de fusion)\n");
mem_show_heap(); 
printf("\n");

// On réinitialise pour l'autre scénario
mem_release(a1);
mem_release(c1);


// SCÉNARIO 2
char *a2 = mem_alloc(100);   // P pris
char *b2 = mem_alloc(100);   // B
char *c2 = mem_alloc(200);   // S pris

mem_release(c2);             // rendre S libre
mem_release(b2);             // fusion B + S (à droite )
printf("Scénario 2 : S LIBRE, P PRIS -> fusion B+S (droite)\n");
mem_show_heap(); 
printf("\n");

// reset
mem_release(a2);


// SCÉNARIO 3
char *a3 = mem_alloc(100);   // P pris
char *b3 = mem_alloc(100);   // B
char *c3 = mem_alloc(200);   // S pris

mem_release(a3);             // rendre P libre
mem_release(b3);             // fusion P + B (gauche)
printf("Scénario 3 : P LIBRE, S PRIS -> fusion P+B (gauche)\n");
mem_show_heap(); 
printf("\n");

// reset
mem_release(c3);


// SCÉNARIO 4
char *a4 = mem_alloc(100);   // P
char *b4 = mem_alloc(100);   // B
char *c4 = mem_alloc(100);   // S

mem_release(a4);             // P libre
mem_release(c4);             // S libre
mem_release(b4);             // fusion P + B + S
printf("Scénario 4 : P et S LIBRES -> fusion P+B+S (gros bloc)\n");
mem_show_heap(); 
printf("\n");

}



