#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

char rand_special() {
	int x = rand() % 11;
	// these 11
	// !@#$%^&*+:;
	
	switch (x) {
		case 0: return '!';
		case 1: return '@';
		case 2: return '#';
		case 3: return '$';
		case 4: return '%';
		case 5: return '^';
		case 6: return '&';
		case 7: return '*';
		case 8: return '+';
		case 9: return ':';
		case 10: return ';';
	}
	printf("Something went wrong.");
	return '\0';
}

int main(int argc, char* argv[]) {
	// get args
	int min_len, max_len, min_lower, min_upper, min_digits, min_special;
	
	min_len = atoi(argv[1]);
	max_len = atoi(argv[2]);
	min_lower = atoi(argv[3]);
	min_upper = atoi(argv[4]);
	min_digits = atoi(argv[5]);
	min_special = atoi(argv[6]);

	// set random seed.
	srand(time(NULL) + getpid());

	// generate required characters and then shuffle
	// get length of string
	int n = (rand() % (max_len - min_len + 1)) + min_len;
	
	// create pwd string
	char* pwdp = (char*) malloc(sizeof(char) * (n+1));

	// create index
	int i = 0;

	// add minimum lower...
	while (min_lower > 0) {
		min_lower--;

		// set character at i to random lowercase letter
		char l = rand() % 26 + 'a';
		pwdp[i] = l;

		// increment i
		i++;
	}

	// same for min upper, min digits, and min special
	while (min_upper > 0) {
		min_upper--;

		char l = rand() % 26 + 'A';
		pwdp[i] = l;

		i++;
	}

	while (min_digits > 0) {
		min_digits--;

		char l = rand() % 10 + '0';
		pwdp[i] = l;

		i++;
	}

	// special for min special because ascii characters aren't aligned
	while (min_special > 0) {
		min_special--;
		
		pwdp[i] = rand_special();

		i++;
	}

	// genersate the next few
	for (int j = i; j < n; j++) {
		// generate random character out of 26+26+10+11 = 73 different characters
		int r = rand() % 73;

		// lower < 26
		if (r < 26) {
			pwdp[j] = 'a' + r;
		} else if (r < 52) {
			pwdp[j] = 'A' + (r-26);
		} else if (r < 62) {
			pwdp[j] = '0' + (r-36);
		} else {
			pwdp[j] = rand_special();
		}
	}
	// shuffle
	for (int j = 0; j < n; j++) {
		// rand index to swap
		int r = rand() % n;

		// swap this index with random index
		char tmp = pwdp[j];
		pwdp[j] = pwdp[r];
		pwdp[r] = tmp;
	}

	pwdp[n] = '\0';

	printf("%s\n", pwdp);

	// free
	free(pwdp);
}
