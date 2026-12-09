#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Example Usage: add 10 20 30 40       <- argv array size (argc): 5
//        index:   0  1  2  3  4
int main(int argc, char *argv[]) {
	
	// for every argument...
	for (int i = argc-1; i >= 1; i--) {
		// from the last word...
		// reverse it in characters
		int len = strlen(argv[i]);
		// for every character in the word in backwards order...
		for (int j = len-1; j >= 0; j--) {
			putchar(argv[i][j]);
		}
		// then put space
		putchar(' ');
	}
	putchar('\n');
}
