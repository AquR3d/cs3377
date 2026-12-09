#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void shortName(char *startp, char *endp) {
	putchar(toupper(*startp)); //make first letter uppercase!
	for(char *cp = startp+2; cp < endp; cp += 2)
		putchar(*cp);
	putchar('\n');
}

int main(int argc, char *argv[]) {
	//argv[1] has your name.. split and output 2 names!
	char *input = argv[1];
	int len = strlen(input);
	char *endp = input + len; //end pointer

	shortName(input, endp);
	shortName(input+1, endp);
}
