#include <stdio.h>
#include <stdlib.h>

int coinValues[] = {25, 10, 5, 1};
int numCoins = 4;

int numCombinations = 0;

//count all the coin combinations to reach remainingTotalCents
//using the coins at currentIndex and beyond...
// num quarters, num dimes, num nickels, num pennies will keep track of the coins used to print the combinations...
void change(int currentIndex, int remainingTotalCents, int n_q, int n_d, int n_n, int n_p) {
    //if balance reaches 0, that is great!
    if (remainingTotalCents == 0) {
        numCombinations++;
		// print coins used...
		for (int i = 0; i < n_q; i++) printf("25 ");
		for (int i = 0; i < n_d; i++) printf("10 ");
		for (int i = 0; i < n_n; i++) printf("5 ");
		for (int i = 0; i < n_p; i++) printf("1 ");
		printf("\n");
        return;
    }
    //ran out of coins? but balance > 0? not good!
    if (currentIndex == numCoins)
        return;

	// man... looking at this code makes me feel so much like a noob at recursion, but after analyzing for like 20 mins this code is so fascinating to me for some reason
	// it's great for combinations... okay time to use fork what the mid
    do {
		// if thus combination works in the long run, print
        change(currentIndex+1, remainingTotalCents, n_q, n_d, n_n, n_p);
        remainingTotalCents -= coinValues[currentIndex];
		switch (currentIndex) {
			case 0: n_q++; break;
			case 1: n_d++; break;
			case 2: n_n++; break;
			case 3: n_p++; break;
		}
    }
    while (remainingTotalCents >= 0);
}

int main(int argc, char *argv[]) {
    int totalCents = atoi(argv[1]);
    change(0, totalCents, 0, 0, 0, 0);
    printf("%d\n", numCombinations);
}
