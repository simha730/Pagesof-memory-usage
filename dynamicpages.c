#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>  // for uintptr_t

#define NUM_INTS 500000
#define PAGE_SIZE 4096  // 4 KB

int main() {
    // 1️⃣ Dynamically allocate array of 500000 integers
    int *arr = malloc(NUM_INTS * sizeof(int));
    if (arr == NULL) {
        perror("malloc failed");
        return 1;
    }

    printf("Array allocated at address: %p\n\n", (void*)arr);

    // 2️⃣ Calculate number of integers per page
    size_t ints_per_page = PAGE_SIZE / sizeof(int);

    // 3️⃣ Print starting address of each page
    size_t num_pages = (NUM_INTS + ints_per_page - 1) / ints_per_page; // ceiling
    printf("Memory page starting addresses (4KB each):\n");

    for (size_t i = 0; i < num_pages; i++) {
        printf("Page %zu: %p\n", i, (void*)(arr + i * ints_per_page));
    }

    // 4️⃣ Free the allocated memory
    free(arr);

    return 0;
}
