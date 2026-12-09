#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
 	char c;
	while (read(0, &c, 1) > 0)
		if (isprint(c) || isspace(c))
			putchar(c);
}
