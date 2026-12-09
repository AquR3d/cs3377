#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// 0	1 2 3  4 5
// oper 5 2 10 7 6
// argc=6, numOp = 3 = argc-3
int main(int argc, char *argv[]) {

	// in result
	int result = atoi(argv[1]);

	// operators
	int num_op = argc-3;

	for (int i = 0; i < num_op; i++) {
		// try each operator + - * /
		int operand = atoi(argv[i+2]);
		// take child fork plus path
		if (!fork()) {
			result += operand;
		} else if (!fork()) {
			result -= operand;
		} else if (!fork()) {
			result *= operand;
		} else {
			result /= operand;
		}
	}

	if (result == atoi(argv[argc-1])) {
		puts("AMONGUS!!!!!!!!!!!!!!!!!!!!!!");
	} else {
		puts("no.");
	}
	
}

