#include <stdio.h>
#include<stdlib.h>
#include<unistd.h>

int main() {
	printf("Hello from child, with pid %d!\n", getpid());
}
