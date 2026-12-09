// cowfinda2.c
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
	// this algorithm will first calculate all possible front legs...
	// and we save it to a scale variable
	// then, it will go through the grass again, and everytime it encounters a front leg,
	// we decrease the scale variable by 1.
	// at the same time, anytime we see a back leg pair, we increase count
	// by the scale variable.
	
	// grass count
	int n = strlen(input);
	// combination count of where bessie the cow is
	int count = 0;

	// front leg count
	int front_legs_count = 0;
	// calculate number of all possible front leg locations.
	for (int i = 0; i < n-1; i++) {
		// if the current grass blade pair looks like front legs...
		if (input[i] == ')' && input[i+1] == ')') {
			// increment front legs count
			front_legs_count++;
		}
	}

	// now calculate all possible pairs
	for (int i = 0; i < n-1; i++) {
		// if current pair is a back leg pair...
		if (input[i] == '(' && input[i+1] == '(') {
			// increment count by front_legs_count
			count += front_legs_count;
		}
		// if current pair is a front leg pair...
		// decrease the number of front legs count bc the possible number of pairs
		// decreases for the next back leg pair
		if (input[i] == ')' && input[i+1] == ')') {
			front_legs_count--;
		}
	}
	printf("%i\n", count);
}
