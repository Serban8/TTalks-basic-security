#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *SECRET = "smashed";

int main() {
	long is_admin = 0;
	char password[8];
	// These two variables are stored next to eachother on the stack
    
	scanf("%s", password); // DO NOT USE scanf
	// scanf reads the input and stores it into password !!no matter how long it is!!
	
	printf("is_admin: %ld\n", is_admin); // should always be '0'
	if (0 == strcmp(password, SECRET)) {
		is_admin = 1;
		printf("Password is correct!\n");
	}
	
	if (is_admin != 0) {
		puts("Access granted!");
	} else {
		puts("Access denied!");
    }
}