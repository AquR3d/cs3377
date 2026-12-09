#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

int coinValues[] = {25, 10, 5, 1};
int numCoins = 4;

int numCombinations = 0;

// buffer
const int MAXLEN = 10000;

//count all the coin combinations to reach remainingTotalCents
//using the coins at currentIndex and beyond...
// num quarters, num dimes, num nickels, num pennies will keep track of the coins used to print the combinations...
void change(int remainingTotalCents) {
	// get parent process in case of crash ig
	pid_t parent_pgid = getpgrp();

	// create variables for curent index and num coins stuff
	int currentIndex = 0, n_q = 0, n_d = 0, n_n = 0, n_p = 0;

	// man... looking at this code makes me feel so much like a noob at recursion, but after analyzing for like 20 mins this code is so fascinating to me for some reason
	// it's great for combinations... okay time to use fork what the mid
    do {
		
		// if past coin index, return
    	if (currentIndex == numCoins)
        	return;

		// if at 0 balance, print
		// do checks here
    	//if balance reaches 0, that is great!
    	if (remainingTotalCents == 0) {
        	numCombinations++;
			// print coins used...
			char buffer[MAXLEN] = {};
			for (int i = 0; i < n_q; i++) strcat(buffer, "25 ");
			for (int i = 0; i < n_d; i++) strcat(buffer, "10 ");
			for (int i = 0; i < n_n; i++) strcat(buffer, "5 ");
			for (int i = 0; i < n_p; i++) strcat(buffer, "1 ");

			// print the buffer
			printf("%s\n", buffer);
        	return;
    	}
		// create a child haha
		// if child, increase index
		int pid = fork();
		if (pid == 0) {
			currentIndex++;
			continue;
		} else if (pid < 0) {
			// uh oh. gotta kill everything
			killpg(parent_pgid, SIGKILL);
			fprintf(stderr, "uhm... you did something bad bro.");
			exit(1);
		}

		// past coin index, return
    	if (currentIndex == numCoins)
        	return;

		// continue subtracting
        remainingTotalCents -= coinValues[currentIndex];
		switch (currentIndex) {
			case 0: n_q++; break;
			case 1: n_d++; break;
			case 2: n_n++; break;
			case 3: n_p++; break;
		}
		
		// continue
    }
    while (remainingTotalCents >= 0);
}

int main(int argc, char *argv[]) {
    int totalCents = atoi(argv[1]);
    change(totalCents);
    //printf("%d\n", numCombinations);
}
