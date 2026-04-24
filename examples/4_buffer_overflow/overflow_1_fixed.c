#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *SECRET = "smash";

int main() {
	long is_admin = 0;
	char password[8];
    
	// BEFORE:
	// scanf("%s", password);
	
	// FIX:
	// scanf("%7s", password);
	//

	// EVEN BETTER FIX:
	fgets(password, sizeof(password), stdin);
	char* newline_pos = strchr(password, '\n');

	if (newline_pos != NULL) {
		*newline_pos = '\0';
	}
	else {
		// More elements than sizeof(password) - 1 have been read. (fgets automatically inserts null at sizeof(password) in this case.
		printf("%s\n", password);
	}
	//
	
	printf("is_admin: %ld\n", is_admin); // should always be '0'
	if (strcmp(password, SECRET) == 0) {
		is_admin = 1;
		printf("Password is correct!\n");
	}
	
	if (is_admin != 0) {
		puts("Access granted!");
	} else {
		puts("Access denied!");
    }
}