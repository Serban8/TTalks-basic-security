#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) return 1;

    char command[256];
    // Building a shell command via concatenation
    snprintf(command, sizeof(command), "ping -c 3 %s", argv[1]);
    
    printf("Executing: %s\n", command);
    
    // The shell interprets the string.
    system(command);
    
    return 0;
}





// ./bin/cmd_inj "8.8.8.8 && cat /etc/passwd"