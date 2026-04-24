#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 64

void copy_data(const char *input, int len) {
    char local_buffer[MAX_BUFFER_SIZE];

    if (len > MAX_BUFFER_SIZE) {
        printf("Error: Payload too large!\n");
        return;
    }

    size_t actual_len = (size_t) len;
    printf("Check passed! Copying %zu bytes...\n", actual_len);

    // memcpy's third argument is a size_t (unsigned).
    // If 'len' is negative, it gets cast to a massive positive number.
    memcpy(local_buffer, input, len);

    printf("Data copied successfully.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <payload_length>\n", argv[0]);
        return 1;
    }

    int user_length = atoi(argv[1]);
    char dummy_payload[256] = "This is a dummy payload simulating user data.";
    
    copy_data(dummy_payload, user_length);
    return 0;
}