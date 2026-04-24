#include <stdio.h>
#include <stdlib.h>

void authenticate(char *user_input) {
    int is_admin = 0;
    
    // We place a pointer to is_admin on the stack. 
    // In a real exploit, the attacker places the address in their payload.
    int *admin_ptr = &is_admin; 

    printf("Before printf: is_admin = %d\n", is_admin);

    // VULNERABILITY: User controls the format string
    printf(user_input);
    printf("\n");

    printf("After printf: is_admin = %d\n", is_admin);

    if (is_admin > 0) {
        printf(">>> ACCESS GRANTED: Welcome, Admin! <<<\n");
    } else {
        printf("Access Denied: Regular User.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) return 1;
    authenticate(argv[1]);
    return 0;
}