#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>

#define MIN_BLK 8

#include "mem.h"

void * heap_base = NULL;// première adresse du tas
void * heap_end  = NULL;// première adresse après le tas

int mem_initialized = 0;

// initialise l'allocateur
void mem_init(void)
{
    // demande de la mémoire au noyau
    heap_base = mmap(NULL, 800, PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    assert(heap_base != MAP_FAILED);

    heap_end = heap_base + 800 ;

    // cree des blocs libres , 5 de 80 et un de 400
    void *block_ptr;
    for(int i=0; i<5;i++)
    {
        block_ptr = heap_base + 80*i;
        *( (int64_t*)block_ptr ) = 80;
    }
    block_ptr = heap_base + 400;
    *( (int64_t*)block_ptr ) = 400;
    
    mem_initialized = 1;
}

void * mem_alloc(int64_t length)
{
    assert(mem_initialized == 1);
    
    // calcule la taille du bloc
    length = (length + 7)&~7 ; // arrondit au multiple de 8 juste au dessus
    length += 8;              // ajoute de l'espace pour le header

    // traverse le tas
    void *  block_ptr ;
    int64_t header ;
    int64_t size;   
    char    flags;
    
    block_ptr = heap_base;
    while(block_ptr < heap_end)
    {
        header = *( (int64_t*)block_ptr );
        flags  = header & 7;  // garde que les trois derniers bits (flag)
        size = header & ~7;   // enleve les trois derniers bits

        if( (flags == 0 ) &&      // si le bloc est libre
            (size >= length))     // et assez grand
            break;

        // sinon bloc suivant
        block_ptr += size;
    }

    if(block_ptr >= heap_end)
    {
        return NULL;
    }

        // split
    int64_t need = length;            // taille nécessaire entête incluse
    int64_t rem  = size - need;       // reste potentiel après découpe

    if (rem >= MIN_BLK)               // reste assez grand pour former un bloc valide
    {
        // on alloue la première partie (need) et on la marque "prise"
        int64_t taken_header = need | 0b001;     // flags=1
        *( (int64_t*)block_ptr ) = taken_header;

        // on crée un nouveau bloc libre juste après (rem)
        void* new_block = (uint8_t*)block_ptr + need; 
        *( (int64_t*)new_block ) = rem;               //flags=0, libre

        // retourne l'adresse utilisateur (après l'entête)
        return (uint8_t*)block_ptr + 8;      
    }
    else
    {

    flags = 0b001; // marquer le bloc pris
    header = size | flags;
    *( (int64_t*)block_ptr ) = header ; // remettre le header dans le bloc

    return block_ptr + 8 ; // passer le header
    }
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

    printf("heap_base = %p\n",heap_base);
    while(block_ptr < heap_end)
    {
        int64_t header = *( (int64_t*)block_ptr );
        char    flags  = header & 0b111;  // ne garde que les trois bits significatifs
        int64_t size   = header & ~0b111; // enleve les trois bits significatifs
        if( (size < 8) ||
            (size%8 != 0) )
        {
            printf("erreur : bloc à %p a une taille incorrecte %ld\n",block_ptr,size);
            exit(1);
        }

        printf("  bloc a %p: header=0x%08lx size=%4ld flags=%d (%s)\n",
               block_ptr,header,size,flags,
               (flags ? "taken" : "free")
               );

        block_ptr += size; // bloc à
    }

    printf("heap_end = %p\n",heap_end);

    //sanity check: a full heap traversal should reach *exactly* the end
    assert( block_ptr == heap_end); 
}
