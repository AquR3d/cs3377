#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

	if (argc < 2) return 1;
	
	//argv[1] has your name.. split and output 2 namess
	int len = strlen(argv[1]);

	//output the name for clone #1	
	// argv[1][i] <- --> input[i]
	for(int i=0; i<len; i+=2)
		putchar(argv[1][i]);
	putchar('\n');
	//output the name for clone #2
	putchar(toupper(argv[1][1])); //make first letter uppercase!
	for(int i=3; i<len; i+=2)
		putchar(argv[1][i]);
	putchar('\n');
}
