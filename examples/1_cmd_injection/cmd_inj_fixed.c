#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    printf("Executing ping for: %s\n", argv[1]);

    // Create a new process
    pid_t pid = fork();
    // Since exec-like commands replace the current process with the program specified in the aguments
    // we have to use fork. If we just run exec without fork, the current program will BECOME ping and will exit after it finishes.

    if (pid == -1) {
        // Forking failed
        perror("fork failed");
        return 1;
    } else if (pid == 0) {
        // --- CHILD PROCESS ---
        execlp("ping", "ping", "-c", "3", argv[1], NULL);
        
        // If execlp is successful, it never returns - If we reach this line, the execution failed.
        perror("Execution failed");
        exit(1);
    } else {
        // --- PARENT PROCESS ---
        // Wait for the child process (ping) to finish
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status)) { // Check if status was returned from child process
            printf("Ping finished with exit code %d\n", WEXITSTATUS(status)); // print the status
        }
    }

    return 0;
}