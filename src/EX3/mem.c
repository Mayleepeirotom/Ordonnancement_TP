#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>

#include "mem.h"

void * heap_base = NULL;// première adresse du tas
void * heap_end  = NULL;// premiere adresse apres le tas

int mem_initialized = 0;

// initialise l'allocateur
void mem_init(void)
{
    // demande de la memoire au noyau
    heap_base = mmap(NULL, 800, PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    assert(heap_base != MAP_FAILED);

    heap_end = heap_base + 800 ;

    // cree des blocs libres, 5 de 80 et un de 400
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
    
    // calcule la vraie taille du bloc
    length = (length + 7)&~7 ; // arrondit au multiple de 8 juste au dessus
    length += 8;              // ajoute de la place pour le header

    // traverse le tas
    void *  block_ptr ;
    int64_t header ;
    int64_t size;   
    char    flags;
    
    block_ptr = heap_base;
    while(block_ptr < heap_end)
    {
        header = *( (int64_t*)block_ptr );
        flags  = header & 7;  // ne garde que les trois bits significatifs
        size = header & ~7;   // enleve les trois bits significatifs

        if( (flags == 0 ) &&      // si le bloc est libre
            (size >= length))     // et il est assez grand
            break;

        // sinon, bloc suivant
        block_ptr += size;
    }

    
    if(block_ptr >= heap_end)
    {
        return NULL;
    }

    flags = 0b001; // marquer le bloc comme pris
    header = size | flags;
    *( (int64_t*)block_ptr ) = header ; // met le header dans le bloc

    return block_ptr + 8 ; // passer le header
}

void mem_release(void *ptr)
{
    assert( mem_initialized == 1);
       assert(ptr != NULL);
    assert( ((int64_t)ptr % 8) == 0 ); 

    void *block_ptr = (uint8_t*)ptr - 8;

    // le bloc doit être dans le tas
    assert(block_ptr >= heap_base && block_ptr < heap_end);

    int64_t header = *(int64_t*)block_ptr;
    int64_t size   = header & ~0b111;  // taille du bloc (multiple de 8)
    char    flags  = header & 0b111;   // 3 bits de statut

    // le bloc doit être "pris" (bit 0 = 1)
    assert(flags & 0b001);

    // marquer libre : flags = 0, taille inchangée
    *(int64_t*)block_ptr = size; // écrire uniquement la taille flags=0 (free)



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
        char    flags  = header & 0b111;  //   ne garde que les trois bits significatifs
        int64_t size   = header & ~0b111; // enleve les trois bits significatifs
        if( (size < 8) ||
            (size%8 != 0) )
        {
            printf("erreur : bloc a %p a une taille incorrecte %ld\n",block_ptr,size);
            exit(1);
        }

        printf("  bloc a %p: header=0x%08lx size=%4ld flags=%d (%s)\n",
               block_ptr,header,size,flags,
               (flags ? "taken" : "free")
               );

        block_ptr += size; // bloc suivant
    }

    printf("heap_end = %p\n",heap_end);

    assert( block_ptr == heap_end); 
}
