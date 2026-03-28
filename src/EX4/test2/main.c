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
    

    enum {
         MAX_TRIES = 64 
        };
    int success = 0;

    for (int i = 0; i < MAX_TRIES; i++) {
        char* p = mem_alloc(42);
        printf("alloc[%2d] -> %p\n", i + 1, p);
        if (p == NULL) {
            printf("\n==> Première allocation qui échoue: essai #%d\n", i + 1);
            break;
        }
        success++;
    }

    printf("\nTotal d'allocations de 42 qui ont REUSSI: %d\n", success);
    mem_show_heap();
    return 0;
}
