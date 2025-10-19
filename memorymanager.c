#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEMORY_SIZE 65536   // 64 KB total memory
#define PAGE_SIZE 4096      // 4 KB per page
#define NUM_PAGES (MEMORY_SIZE / PAGE_SIZE)

typedef struct {
    void *addr;       // Starting address of allocated block
    size_t size;      // Size of allocated block
} Block;

unsigned char memory[MEMORY_SIZE];       // Simulated memory
int page_used[NUM_PAGES];                // 0 = free, 1 = used

Block allocations[100];                  // Keep track of allocated blocks
int alloc_count = 0;

// Utility: find free space to allocate
void *my_malloc(size_t size) {
    // Simple first-fit algorithm
    for (int i = 0; i < MEMORY_SIZE - size; i++) {
        int free_block = 1;
        for (int j = i; j < i + size; j++) {
            if (memory[j] != 0) {
                free_block = 0;
                i = j; // skip checked part
                break;
            }
        }
        if (free_block) {
            memset(&memory[i], 1, size);  // mark as used
            // Mark pages as used
            int start_page = i / PAGE_SIZE;
            int end_page = (i + size - 1) / PAGE_SIZE;
            for (int p = start_page; p <= end_page; p++)
                page_used[p] = 1;

            allocations[alloc_count].addr = &memory[i];
            allocations[alloc_count].size = size;
            alloc_count++;

            return &memory[i];
        }
    }
    return NULL; // not enough space
}

// Utility: free a block
void my_free(void *ptr) {
    for (int i = 0; i < alloc_count; i++) {
        if (allocations[i].addr == ptr) {
            size_t size = allocations[i].size;
            memset(ptr, 0, size);  // mark memory as free

            // Recalculate page usage
            for (int p = 0; p < NUM_PAGES; p++) {
                page_used[p] = 0; // reset
            }
            for (int k = 0; k < alloc_count; k++) {
                if (allocations[k].addr != ptr) {
                    int start_page = ((unsigned char*)allocations[k].addr - memory) / PAGE_SIZE;
                    int end_page = (start_page + (allocations[k].size - 1) / PAGE_SIZE);
                    for (int p = start_page; p <= end_page; p++)
                        page_used[p] = 1;
                }
            }

            // Remove allocation from list
            allocations[i] = allocations[alloc_count - 1];
            alloc_count--;
            return;
        }
    }
    printf("Pointer not found!\n");
}

// Print memory page usage table
void print_memory_table() {
    printf("Memory Page Usage:\n");
    for (int i = 0; i < NUM_PAGES; i++) {
        printf("Page %2d: %s\n", i, page_used[i] ? "USED" : "FREE");
    }
    printf("\n");
}

int main() {
    printf("Simple Memory Manager Simulation\n\n");

    void *a = my_malloc(5000);  // allocate 5000 bytes
    printf("Allocated 5000 bytes at %p\n", a);
    print_memory_table();

    void *b = my_malloc(7000);  // allocate 7000 bytes
    printf("Allocated 7000 bytes at %p\n", b);
    print_memory_table();

    my_free(a);  // free first block
    printf("Freed first block\n");
    print_memory_table();

    void *c = my_malloc(10000);  // allocate 10000 bytes
    printf("Allocated 10000 bytes at %p\n", c);
    print_memory_table();

    my_free(b);  // free second block
    printf("Freed second block\n");
    print_memory_table();

    return 0;
}

