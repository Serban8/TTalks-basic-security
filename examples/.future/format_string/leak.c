#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input>\n", argv[0]);
        return 1;
    }
    
    // These "secrets" are sitting on the stack
    long secret_pin = 0x1337BEEFDEADBEEF; 
    char secret_password[] = "SSssSSssSS";

    printf("You entered: \n");
    
    // VULNERABILITY: The user controls the format string entirely
    printf(argv[1]); 
    printf("\n");
    return 0;
}
// ./bin/leak "%p %p %p %p %p %p %p %p %p %p %p"