#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>

#include "mem.h"


// suivi : dernière taille demandée (n) 
static int64_t g_last_requested_n = -1;
static inline int64_t round_up8(int64_t x) { 
    return (x + 7) & ~7; 
}


void * heap_base = NULL;// first address of the heap
void * heap_end  = NULL;// first address beyond the heap

int mem_initialized = 0;

// initialize the memory manager
void mem_init(void)
{
        /* demande de mémoire au noyau */
    heap_base = mmap(NULL, 800, PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    assert(heap_base != MAP_FAILED);

    heap_end = heap_base + 800 ;

    /* création de quelques blocs libres : cinq de 80 octets et un de 400 octets */
    void *block_ptr;
    for(int i=0; i<5;i++)
    {
        block_ptr = heap_base + 80*i;
        *( (int64_t*)block_ptr ) = 80;
    }
    block_ptr = heap_base + 400;
    *( (int64_t*)block_ptr ) = 400;
    
    mem_initialized = 1;


    g_last_requested_n = -1;
}

void * mem_alloc(int64_t length)
{
    assert(mem_initialized == 1);
    g_last_requested_n = length;   // mémorise la valeur passée depuis le main

    
    /* calcul de la taille réelle du bloc */
    length = (length + 7)&~7 ; /* arrondir au multiple de 8 */
    length += 8;               /* ajouter l'espace pour l'entête */

    /* parcours du tas */
    void *  block_ptr ;
    int64_t header ;
    int64_t size;   
    char    flags;
    
    block_ptr = heap_base;
    while(block_ptr < heap_end)
    {
        header = *( (int64_t*)block_ptr );
        flags  = header & 7;  /* garder seulement les 3 bits de poids faible */
        size = header & ~7;   /* supprimer les 3 bits de poids faible pour obtenir la taille */

        if( (flags == 0 ) &&      /* si le bloc courant est libre, et */
            (size >= length))     /* est aussi assez grand, alors on a un gagnant */
            break;

        /* sinon on passe au bloc suivant */
        block_ptr += size;
    }

 /* si le parcours atteint cette ligne, aucun bloc adapté n'a été trouvé */
    if(block_ptr >= heap_end)
    {
        return NULL;
    }

    flags = 0b001; /* marquer le bloc comme pris */
    header = size | flags;
    *( (int64_t*)block_ptr ) = header ; /* écrire l'en-tête dans le bloc */

    return block_ptr + 8 ; /* retourner l'adresse après l'entête */
}

void mem_release(void *ptr)
{
    assert( mem_initialized == 1);
    assert( ((int64_t)ptr % 8) == 0 ); // sanity check

    // TODO: your deallocation algorithm goes here

    return;
}

void mem_show_heap(void)
{
    assert( mem_initialized == 1);
    
    void * block_ptr = heap_base;

    const int64_t header_size = 8;
    int64_t total_frag = 0;//somme totale de la fragmentation 
    double frag_pct = 0.0;

    printf("heap_base = %p\n",heap_base);
    while(block_ptr < heap_end)
    {
        int64_t header = *( (int64_t*)block_ptr );
        char    flags  = header & 0b111; /* garder seulement les 3 bits de poids faible */
        int64_t size   = header & ~0b111; /* supprimer les 3 bits pour obtenir la taille */
        if( (size < 8) ||
            (size%8 != 0) )
        {
            printf("error: block at %p has incorrect size %ld\n",block_ptr,size);
            exit(1);
        }
//ajouté jusqu'à
        printf("  block at %p: header=0x%08lx size=%4ld flags=%d (%s)\n",
               block_ptr,header,size,flags,
               (flags ? "taken" : "free")
               );

 /* si le bloc est pris et qu'une demande a été faite, calculer la fragmentation interne */
                if (flags && g_last_requested_n >= 0) {
                    int64_t n       = g_last_requested_n;     // valeur venue du main
                    int64_t rounded = round_up8(n);           // arrondi_8(n)
                    int64_t padding = rounded - n;            // alignement
                    int64_t reste   = (size - header_size) - rounded; // surplus (sans split)
                    if (reste < 0) reste = 0;
                    int64_t frag    = size - n;               // formule finale: size - n

                    //afficher le pourcentage
                        if (size > 0) {
                        frag_pct = ((double)frag * 100.0) / (double)size;
                     } else {
                         frag_pct = 0.0;               }




            printf(" | n=%ld, header=%ld, padding=%ld, reste=%ld → fragmentation=%ld octets (%.2f%%)",
                            n, header_size, padding, reste, frag, frag_pct);

             total_frag += frag;
        }

        printf("\n");

        block_ptr += size; /* passer au bloc suivant */

    }

    printf("heap_end = %p\n",heap_end);
    printf("Fragmentation interne totale (somme des tailles - n) = %ld octets soit (%.2f%%) \n", total_frag, frag_pct);

    
    assert( block_ptr == heap_end); 
}
