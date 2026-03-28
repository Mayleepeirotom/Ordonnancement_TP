#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>

#include "mem.h"



static int64_t g_last_requested_n = -1;
static inline int64_t round_up8(int64_t x) { 
    return (x + 7) & ~7;
     }


void * heap_base = NULL;
void * heap_end  = NULL;

int mem_initialized = 0;


void mem_init(void)
{
    
    heap_base = mmap(NULL, 800, PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    assert(heap_base != MAP_FAILED);

    heap_end = heap_base + 800 ;

    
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
    g_last_requested_n = length;  

    
   
    length = (length + 7)&~7 ; 
    length += 8;              

   
    void *  block_ptr ;
    int64_t header ;
    int64_t size;   
    char    flags;
    
    block_ptr = heap_base;
    while(block_ptr < heap_end)
    {
        header = *( (int64_t*)block_ptr );
        flags  = header & 7; 
        size = header & ~7;   

        if( (flags == 0 ) &&     
            (size >= length))     
            break;

        
        block_ptr += size;
    }

    
    if(block_ptr >= heap_end)
    {
        return NULL;
    }

    flags = 0b001; 
    header = size | flags;
    *( (int64_t*)block_ptr ) = header ; 

    return block_ptr + 8 ; 
}

void mem_release(void *ptr)
{
    assert( mem_initialized == 1);
    assert( ((int64_t)ptr % 8) == 0 ); 

    // TODO: your deallocation algorithm goes here

    return;
}

void mem_show_heap(void)
{
    assert( mem_initialized == 1);
    
    void * block_ptr = heap_base;
    int64_t total_frag = 0;
    int64_t total_allocated_payload = 0;

    printf("heap_base = %p\n",heap_base);
    while(block_ptr < heap_end)
    {
        int64_t header = *( (int64_t*)block_ptr );
        char    flags  = header & 0b111;  
        int64_t size   = header & ~0b111; 
        if( (size < 8) ||
            (size%8 != 0) )
        {
            printf("error: block at %p has incorrect size %ld\n",block_ptr,size);
            exit(1);
        }

        printf("  bloc à %p: header=0x%08lx size=%4ld flags=%d (%s)\n",
               block_ptr,header,size,flags,
               (flags ? "taken" : "free")
               );

                if (flags && g_last_requested_n >= 0) {
                    const int64_t HEADER_SIZE = 8;      
                    int64_t n       = g_last_requested_n; 
                    int64_t rounded = (n + 7) & ~7;       
                    int64_t tail    = (size - HEADER_SIZE) - rounded;
                        if (tail < 0) tail = 0;               
                             int64_t padding = rounded - n;       
                             int64_t frag_payload = padding + tail;

    printf("    fragmentation (payload) = %ld  (pad=%ld, tail=%ld)\n",
           frag_payload, padding, tail);

           total_frag += frag_payload;
           total_allocated_payload += (size - HEADER_SIZE); 
        }

        printf("\n");

        block_ptr += size; 

    }

    printf("heap_end = %p\n",heap_end);
    printf("Fragmentation interne (que le payload) = %ld octets\n", total_frag);

    if(total_allocated_payload > 0) {
        double percent = 100.0 * total_frag / total_allocated_payload; 
        printf("Fragmentation interne = %.2f%% du payload total alloué\n", percent); 
    }

    assert( block_ptr == heap_end); 
}
