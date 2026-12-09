#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
	fork();
	fork();

		while (1) {
			int x;
			scanf("%d", &x);
			printf("%d: %d\n", getpid(), x);
		}
}
