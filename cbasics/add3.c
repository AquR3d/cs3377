#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
	char line[100];
	fgets(line, 100, stdin); //read the whole line! 
	int total = 0;
	// "10 20 30" --> "10" "20" "30" 
	char *tokenp = strtok(line, " "); //get first token
	while (tokenp) { // same as (tokenp != NULL)
		total += atoi(tokenp);
		tokenp = strtok(NULL, " "); //get next token
	}
	printf("Total: %d\n", total);
}
