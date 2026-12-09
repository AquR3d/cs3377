#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void shortName(char *startp, char *endp, int count) {
	putchar(toupper(*startp)); //make first letter uppercase!
	for(char *cp = startp+count; cp < endp; cp += count)
		putchar(*cp);
	putchar('\n');
}

int main(int argc, char *argv[]) {
	//argv[1] has your name.. split and output 2 names!
	char *input = argv[1];
	int len = strlen(input);
	char *endp = input + len; //end pointer

	// get number of names
	int n = atoi(argv[2]);

	for (int i = 0; i < n; i++) {
		shortName(input+i, endp, n);
	}
}
