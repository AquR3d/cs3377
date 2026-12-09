#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int lotto[6];

//OPTIONALLY CODE HERE, if you want to write & use a function

int arr[50];

const int RANGE = 50;

int n = RANGE;

int rand_ranged_num() {

    // get a random index of the random array

    int r = rand() % n;

    int num = arr[r];

    // change array to not include r

    // subtract n by 1

    n--;

    int j = 0;

    for (int i = 0; i < n; i++) {

        // if j is r, repeat i and continue j

        if (j == r) {

             j++;

             i--;

            continue;

        }

        // if i is not r, assign variable at i to be variable at j

        arr[i] = arr[j];

        // increment j

        j++;

    }

    // return original number at r

    return num;

}

int main() {

    //CODE HERE

    srand(time(NULL) + getpid()); // include library to get pid

    // make array of 50 numbers...

    // int arr[50]; defined earlier

    for (int i = 0; i < 50; i++) {

        arr[i] = i+1;

    }

    // for 6 times, print 6 unique random numbers

    for (int i = 0; i < 6; i++) {

        printf("%i ", rand_ranged_num());

    }

    printf("\n");

    return 0;

}
