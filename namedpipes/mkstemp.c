#include <stdio.h>
#include <stdlib.h>

int main() {
	char buffer[100] = "/tmp/veerasamXXXXXX";
	mkstemp(buffer);
	puts(buffer);
}
