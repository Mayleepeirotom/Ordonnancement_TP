#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>

#include "mem.h"

#define MIN_BLK 16


void * heap_base = NULL;// première adresse du tas
void * heap_end  = NULL;// adresse juste après la fin du tas

int mem_initialized = 0;

// initialise l'allocateur
void mem_init(void)
{
    // demander la mémoire au noyau
    heap_base = mmap(NULL, 800, PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    assert(heap_base != MAP_FAILED);

   heap_end = (char*)heap_base + 800; 


   int64_t size = 800;

    // créer un seul gros bloc libre au début
    int64_t header = size | 0b000;  // libre
    *((int64_t*)heap_base) = header; 

    // footer à la fin du bloc // ajouté
    void *footer_ptr = (char*)heap_base + size - 8; 
    *((int64_t*)footer_ptr) = header;               

    mem_initialized = 1;

}

void * mem_alloc(int64_t length)
{
    assert(mem_initialized == 1);
    
    // calcule la taille réelle du bloc
    length = (length + 7)&~7 ; // arrondit à un multiple de 8
    length += MIN_BLK;  // 16 pour avoir la place pour le header (8 octets) et le footer (8 octets)

    // parcourir le tas
    void *  block_ptr ;
    int64_t header ;
    int64_t size;   
    char    flags;
    
    block_ptr = heap_base;
    while(block_ptr < heap_end)
    {
        header = *( (int64_t*)block_ptr );
        size   = header & ~0b111;  // taille totale du bloc 
        flags     = header & 0b111;   // dire occupé ou non

        if( (flags == 0 ) &&      // si le bloc est libre
            (size >= length))     // et assez grand
        {
            int64_t need = length;        // taille nécessaire pour l'allocation 
            int64_t rem  = size - need;   // reste potentiel après le split

            if (rem >= MIN_BLK) // taille minimale pour un nouveau bloc libre 
            {
                // allouer la première partie et marquer "pris"
                int64_t taken_header = need | 0b001;           // header du bloc alloué
                *((int64_t*)block_ptr) = taken_header;         // écrit header

                void* taken_footer = (char*)block_ptr + need - 8; // position fu footer
                *((int64_t*)taken_footer) = taken_header;        // écrit footer      

                // créer le nouveau bloc libre juste après
                void* new_block = (char*)block_ptr + need;      
                int64_t new_header = rem | 0b000;              // libre
                *((int64_t*)new_block) = new_header;          // header du nouveau bloc
                void* new_footer = (char*)new_block + rem - 8; // footer du nouveau bloc 
                *((int64_t*)new_footer) = new_header;        

                // retourner l'adresse utilisateur
                return (char*)block_ptr + 8;                  
            }
            else
            {
                // bloc juste assez grand on l'alloue en entier
                int64_t new_header = size | 0b001;             // header 
                *((int64_t*)block_ptr) = new_header;           // écrit header

                void* footer_ptr = (char*)block_ptr + size - 8; // footer 
                *((int64_t*)footer_ptr) = new_header;           // écrit footer 

                return (char*)block_ptr + 8;                   
            }
        }

        // passer au bloc suivant
        block_ptr = (char*)block_ptr + size;
    }

    // si aucun bloc libre disponible
    return NULL;
}


void mem_release(void *ptr) {
    assert( mem_initialized == 1);
    assert(ptr != NULL);
    assert( ((int64_t)ptr % 8) == 0 ); 

    // TODO: your deallocation algorithm goes here

    // retrouver le debut du bloc (l'entête est 8 octets avant l'adresse utilisateur)
    void *block_ptr = (uint8_t*)ptr - 8;

    // le bloc doit etre dans le tas
    assert(block_ptr >= heap_base && block_ptr < heap_end);

    int64_t header = *(int64_t*)block_ptr;
    int64_t size = header & ~0b111; // taille du bloc (multiple de 8)
    char flags = header & 0b111;    // 3 bits de statut

    // le bloc doit etre "pris" (bit 0 = 1)
    assert(flags & 0b001);

    
    // Marquer le bloc libre (header + footer)
    int64_t new_header = size | 0b000;  // flags = 0
    *((int64_t*)block_ptr) = new_header;  
    void *footer_ptr = (char*)block_ptr + size - 8;
    *((int64_t*)footer_ptr) = new_header;

    // fusion avec le bloc suivant si libre
   void *next_block = (char*)block_ptr + size;
    if (next_block < heap_end) {
        int64_t next_header = *((int64_t*)next_block);
        int64_t next_size = next_header & ~0b111;
        char next_flags = next_header & 0b111;

        if (next_flags == 0) { // bloc suivant libre
            size += next_size; // fusion
            new_header = size | 0b000;
            *((int64_t*)block_ptr) = new_header;
            footer_ptr = (char*)block_ptr + size - 8;
            *((int64_t*)footer_ptr) = new_header;
        }
    }

    //  Fusion avec le bloc précédent si il est libre
    if (block_ptr > heap_base) {
        void *prev_footer_ptr = (char*)block_ptr - 8;
        int64_t prev_footer = *((int64_t*)prev_footer_ptr);
        int64_t prev_size = prev_footer & ~0b111;
        char prev_flags = prev_footer & 0b111;

        if (prev_flags == 0) { // bloc précédent libre
            void *prev_block = (char*)block_ptr - prev_size;
            size += prev_size;
            new_header = size | 0b000;

            // mettre a jour header/footer du bloc fusionné
            *((int64_t*)prev_block) = new_header;
            footer_ptr = (char*)prev_block + size - 8;
            *((int64_t*)footer_ptr) = new_header;

            block_ptr = prev_block; // pointer sur le bloc fusionné
        }
    }
    
}

void mem_show_heap(void)
{
    assert( mem_initialized == 1);
    
    void * block_ptr = heap_base;

    printf("heap_base = %p\n",heap_base);
    while(block_ptr < heap_end)
    {
        int64_t header = *( (int64_t*)block_ptr );
        char    flags  = header & 0b111;  //   garde les 3 bits significatifs
        int64_t size   = header & ~0b111; // enlève les trois bits significatifs
        if((size < 16) || (size % 8 != 0))    // taille minimale = 16 pour header+footer 
        {
            printf("erreur: le bloc à %p a une taille incorrecte %ld\n", block_ptr, size);
            exit(1);
        }

        // lire le footer
        void* footer_ptr = (char*)block_ptr + size - 8; 
        int64_t footer = *((int64_t*)footer_ptr);       

        // afficher header + footer
        printf("  bloc à %p: header=0x%08lx footer=0x%08lx size=%4ld flags=%d (%s)\n",
               block_ptr, header, footer, size, flags,
               (flags ? "taken" : "free"));        // ajouté

        block_ptr = (char*)block_ptr + size;          // passer au bloc suivant //ajouté
    }

    printf("heap_end = %p\n",heap_end);

    //sanity check: a full heap traversal should reach *exactly* the end
    assert( block_ptr == heap_end); 
}