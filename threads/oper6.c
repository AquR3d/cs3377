#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>

// struct for states
typedef struct {
	int index;
	int result;
	char operators[20];
} state;

// global variables for threads
char** args;
int numOperators;
bool flag = false;

// thread function
void* evaluate(void* ptr) {

	// get current state.
	state *currentp = (state*) ptr;
	// currentp->index, currentp->result, currentp->operators[index]
	// thread for each operator.
	// get index
	int i = currentp->index;

	// check if state works
	if (i >= numOperators) {
		if (currentp->result == atoi(args[numOperators+2])) {
			flag = true;
		}
		return NULL;
	}

	int operand = atoi(args[i+2]);
	currentp->index++;
	// copy state for next thread
	state s1 = *currentp;
	s1.operators[i] = '+';
	s1.result += operand;
	// do this for all other states
	state s2 = *currentp;
	s2.operators[i] = '-';
	s2.result -= operand;
	// mult
	state s3 = *currentp;
	s3.operators[i] = '*';
	s3.result *= operand;
	// divide
	state s4 = *currentp;
	s4.operators[i] = '/';
	s4.result /= operand;

	currentp->index--;

	// thread with new states
	pthread_t t1, t2, t3, t4;
	pthread_create(&t1, NULL, evaluate, (void*)&s1);
	pthread_create(&t2, NULL, evaluate, (void*)&s2);
	pthread_create(&t3, NULL, evaluate, (void*)&s3);
	pthread_create(&t4, NULL, evaluate, (void*)&s4);

	// join everything
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_join(t3, NULL);
	pthread_join(t4, NULL);

	return NULL;
}

// main method
int main(int argc, char *argv[]) {
	args = argv;
	//start with the first value
	numOperators = argc-3;
	char operators[numOperators] = {};
	state init;
	init.result = atoi(argv[1]);
	init.index = 0;

	// create thread
	pthread_t thread1;
	if (pthread_create(&thread1, NULL, evaluate, (void*)&init)) exit(1);

	pthread_join(thread1, NULL);
	if (!flag) {
		puts("No solutions!");
	}


	/*
	for(int i=0; i<numOperators; i++) {
		//try each operator + - * /
		int operand = atoi(argv[i+2]);
		if (!fork()) { //create a child, ask to take + path
			operators[i] = '+';
			result += operand;
		} else if (!fork()) { //create 2nd child for - path
			operators[i] = '-';
			result -= operand;
		} else if (!fork()) { //create 3rd child for * path
			operators[i] = '*';
			result *= operand;
		} else {    //parent process continues with / path
			operators[i] = '/';
			result /= operand;
		}
	}
	//if there is a match, 
	//print corresponding operators
	if (result == atoi(argv[argc-1])) {
		//print the equation!
		//.. for +,-,*,/ ...   = ...
		printf("%s ", argv[1]);
		for(int i=0; i<numOperators; i++)
			printf("%c %s ", operators[i], argv[i+2]);
		printf("= %s\n", argv[argc-1]);
	}

	//wait for all the children to finish
	//It is OK to have too many wait() 
	for(int i=0; i<3*numOperators; i++)
		wait(NULL);
	*/
}
