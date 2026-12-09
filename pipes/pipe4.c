#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define MAXLEN 1000

char func(char c) {
	return c+1;
}

int main() {
	int tochild[2] = {}, toparent[2] = {};
	pipe(tochild);
	pipe(toparent);
	printf("tochild - read: %d, write: %d\n", tochild[0], tochild[1]);
	printf("toparent - read: %d, write: %d\n", toparent[0], toparent[1]);

	// parent gets line, send to child pipe
	// child sends to parent pipe

	if (fork()) { //parent process
		//get a line from the user
		char buffer[MAXLEN];
		printf("Parent - Enter line: ");
		fgets(buffer, MAXLEN, stdin);
	
		//now, write to pipe, then try to read from pipe
		write(tochild[1], buffer, strlen(buffer)+1);

		// read from to parent
		puts("parent");
		if (read(toparent[0], buffer, MAXLEN) > 0) {
			// from child to parent
			printf("Parent read from toparent pipe: %s\n", buffer);
		}
	} else { //child process 
		char readBuffer[MAXLEN];
		puts("child");
		if (read(tochild[0], readBuffer, MAXLEN) > 0) {
			printf("Child read from tochild pipe: %s\n", readBuffer);
			// send back to parent a modified version
			// for every character in buffer add 1 for fun
			int n = strlen(readBuffer);
			for (int i = 0; i < n; i++) readBuffer[i] = func(readBuffer[i]);
			write(toparent[1], readBuffer, strlen(readBuffer)+1);
		} else {
			puts("Pipe read error!\n");
		}
	}
}
