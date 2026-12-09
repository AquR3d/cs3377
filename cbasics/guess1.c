#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
	int low=1, high=100;
	while (1) {
		int mid = (low + high)/2;
		printf("How about %d (<,=,>): ", mid);
		char buffer[100] = {}; // all chars initialized to \0
		//scanf("%s", buffer);
		fgets(buffer, 100, stdin); //read the whole line
		// *buffer or buffer[0] has the first char
		if (*buffer == '=')
			break;
		//if statement logic for < and > 
		if (*buffer == '<')
			high = mid-1;
		if (*buffer == '>')
			low = mid+1;
	}
	puts("It was a good game!");
}



