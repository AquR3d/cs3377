#include <stdio.h>
#include <stdlib.h>

int coinValues[] = {25, 10, 5, 1};
int numCoins = 4;

int numCombinations = 0;

//count all the coin combinations to reach remainingTotalCents
//using the coins at currentIndex and beyond...
void change(int currentIndex, int remainingTotalCents) {
    //if balance reaches 0, that is great!
    if (remainingTotalCents == 0) {
        numCombinations++;
        return;
    }
    //ran out of coins? but balance > 0? not good!
    if (currentIndex == numCoins)
        return;

	// man... looking at this code makes me feel so much like a noob at recursion, but after analyzing for like 20 mins this code is so fascinating to me for some reason
	// it's great for combinations... okay time to use fork what the mid
    do {
        change(currentIndex+1, remainingTotalCents);
        remainingTotalCents -= coinValues[currentIndex];
    }
    while (remainingTotalCents >= 0);
}

int main(int argc, char *argv[]) {
    int totalCents = atoi(argv[1]);
    change(0, totalCents);
    printf("%d\n", numCombinations);
}
