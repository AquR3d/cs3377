#include <stdio.h>
#include <stdlib.h>

//Example Usage: add 10 20 30 40       <- argv array size (argc): 5
//        index:   0  1  2  3  4
int main(int argc, char *argv[]) {
	int total = 0;
	for(int i=1; i<argc; i++)
		total += atoi(argv[i]);        //atoi() converts string to int, atof() converts to float
	printf("Total: %d\n", total);
}
