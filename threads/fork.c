#include <stdio.h>
#include <unistd.h>

int global = 10;

void funny() {
	int i=5;
	printf("Process %d: ", getpid());
	printf("Address of i 0x%x ", &i);
	printf("Address of global 0x%x\n", &global);
}

int main() {
	fork();
	fork();
	funny();
}
