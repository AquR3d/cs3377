#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFSIZE 1000000
char buf[BUFFSIZE];

int main(int argc, char *argv[]) {
	int limit = atoi(argv[1]);
	int n;
	// fread & fwrite defiend in C stdlib. uses buffered reading!
	while ((n = fread(buf, 1, limit, stdin)) > 0)
		fwrite(buf, 1, n, stdout);
	// while ((n = read(STDIN_FILENO, buf, limit)) > 0 - uses unbuffered reading
	// 	write(STDOUT_FILENO, buf n);
}
