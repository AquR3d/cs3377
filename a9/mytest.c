#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

	char str[] = "smth = amongus";

	char* token = strtok(str, " =");

	puts(token);

	token = strtok(NULL, " =");
	puts(token);


	exit(0);

}
