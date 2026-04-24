#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <number_of_items> (try 1073741825)\n", argv[0]);
        return 1;
    }

    uint32_t count = strtoul(argv[1], NULL, 10);
    
    // VULNERABILITY: Multiplication can wrap around 32-bit limit
    uint32_t total_size = count * sizeof(uint32_t); 

    printf("Requested items: %u\n", count);
    printf("Allocating %u bytes of memory...\n", total_size);

    uint32_t *buffer = (uint32_t *)malloc(total_size);
    if (buffer == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // If total_size overflowed to a small number, 
    // this loop will write way past the allocated heap chunk.
    printf("Writing data to buffer...\n");
    for (uint32_t i = 0; i < count; i++) {
        buffer[i] = 0xDEADBEEF;
    }

    printf("Done!\n");
    free(buffer);
    return 0;
}