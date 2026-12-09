// cowfind1.c
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAXLEN 1000000
char input[MAXLEN];

int main() {
	scanf("%s", input);

	//strlen(input) returns the length of the string
	//access individual char: input[i]
	//CODE HERE!
	
	// brute force...
	// do for every back leg, find a front leg
	
	// grass count
	int n = strlen(input);
	// possible combinations
	int count = 0;

	// for every pair of grass blades...
	for (int i = 0; i < n-1; i++) {
		
		// if the current pair is a possible 2 back legs...
		if (input[i] == '(' && input[i+1] == '(') {
			// find every possible front leg thereafter...
			for (int j = i+2; j < n-1; j++) {
				// if a possible front leg, increment count...
				if (input[j] == ')' && input[j+1] == ')') {
					count++;
				}
			}
		}
	}
	printf("%i\n", count);
}
