#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VALUES 100

#define NUM_OPERATIONS 5
char operations[] = {'+', '-', '*', '/', '%'};

int compute(int value1, char oper, int value2) {
    switch (oper) {
        case '+': return value1 + value2;
        case '-': return value1 - value2;
        case '*': return value1 * value2;
        case '/': return value1 / value2; 
        case '%': return value1 % value2;  
    }
    return 0;
}

int numValues = 0;
int values[MAX_VALUES];
//CODE HERE!
//recursive function!
//
void print_expression(char*);
//
// recurs starts idx at 1, assuming expression contains the first value already. we do the ordering for operands by an offset of -1, so the first operand happens at 0 = idx-1;
bool recurs(int idx, int expression, char* operands) {

	// precondition, curr_value_idx can't exceed numvalues
	if (idx >= numValues) return false;

	// base case, if curr_value_idx is numValues-1, we reached the last value, time to check expression equality
	if (idx == numValues-1) {
		// check equality
		if (expression == values[idx]) {
			// pritn since the expression worked
			print_expression(operands);
			return true;
		}

		// return false otherwise
		return false;
	}
	
	bool worked = false;
	// otherwise.... compute with curr value and expression for all operations...
	for (int i = 0; i < NUM_OPERATIONS; i++) {
		// save current operator
		operands[idx-1] = operations[i];
		int tmp = compute(expression, operations[i], values[idx]);
		// if in the long run this works, print
		if (recurs(idx+1, tmp, operands))
			// now we know there is at least 1 solution
			worked = true;
	}

	return worked;
}

// print expression with operands
void print_expression(char* operands) {
	

	// for numValues-2...
	int n = numValues-2;
	for (int i = 0; i < n; i++) {
		// print value and operand
		printf("%i %c ", values[i], operands[i]);
	}
	// print last 2 values and equal sign
	printf("%i = %i\n", values[n], values[n+1]);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <num1> <num2> ... <result>\n", argv[0]);
        return 1;
    }
    
    numValues = argc - 1;
    for (int i = 0; i < numValues; i++) {
        values[i] = atoi(argv[i + 1]);
    }
    
    //CODE HERE! 
 	//invoke recursive function!   
	// if no solutions are found,
	// puts("No solutions!");
	char* buffer = malloc(numValues-2);
	if (!recurs(1, values[0], buffer))
		puts("No solutions!");
    
	free(buffer);

    return 0;
}
