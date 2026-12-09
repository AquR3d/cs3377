#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

//let us assume that there will not be more than 100 players
#define MAXPLAYERS 100
//let us assume that max length for any name is 100 characters
#define MAXLEN 100


//arrays to store the player names and balances
char names[MAXPLAYERS][MAXLEN];
double balances[MAXPLAYERS];
int numPlayers = 0; //set when actual player data is loaded

//search the player names array and return the index if specified name is found
//return -1 otherwise.
int findIndex(char *name) {
        for(int i=0; i<numPlayers; i++)
            if(strcmp(name, names[i]) == 0)
               return i;

        return -1;
}

int main(int argc, char *argv[]) {
	//code here! use the following code just as reference 
	/*
	FILE *filep = fopen("gifts1.txt", "w");
	int n = 5; //let us assume players
	fprintf(filep, "%s %lf\n", names[0], balances[0]);
	fclose(filep);

	//when reading text data, we may not know how many players
	//you can read the following in a loop
	if (fscanf("%s%lf", names[i], &balances[i]) < 2)
		break;
	*/

	// get arguments
	// if no arguments, return
	if (argc == 1) return 1;

	// file pointer
	FILE* fp;

	// if first argument is new, then we make names and balances
	if (strcmp(argv[1], "new") == 0) {
		
		// fopen file
		fp = fopen("gifts1.txt", "w");
		for (int i = 2; i < argc; i+=2) {
			// if name, make name, if balance, put balance.
			// fprintf to file
			fprintf(fp, "%s %lf\n", argv[i], atof(argv[i+1]));

			printf("%10s: %6.2lf\n", argv[i], atof(argv[i+1]));
		}

		// fclose the file
		fclose(fp);

		return 0;
	}

	// fread the file
	fp = fopen("gifts1.txt", "r");

	// if fp is null, return 1
	if (fp == NULL) return 1;

	// read data and store in array
	int i = 0;
	while (i < MAXPLAYERS && fscanf(fp, "%s %lf", names[i], &balances[i]) == 2) {
		i++;
	}

	// fclose file
	fclose(fp);
	// set numPlayers
	numPlayers = i;

	// now read arguments
	char* giver = argv[1];

	int giver_index = findIndex(giver);

	if (giver_index == -1) return 1;
	// we have giver index, get the amount to give
	double to_give = atof(argv[2]);

	// subtract this amount from giver balance
	balances[giver_index] -= to_give;

	// set to_give and divide it among argc-3 people
	to_give /= (argc-3);

	// for argc-3 times, give the money to those many
	for (int j = 3; j < argc; j++) {
		// get index of name to give
		int recipient = findIndex(argv[j]);
		// if reciipient does not exist, quit the program
		if (recipient == -1) return 1;
		// otherwise, add to their balance to_give / argc-3
		balances[recipient] += to_give;
	}

	// fprintf to file
	fp = fopen("gifts1.txt", "w");

	// print new balances while writing
	for (int j = 0; j < numPlayers; j++) {
		fprintf(fp, "%s %lf\n", names[j], balances[j]);

		// print to screen
		printf("%10s: %6.2lf\n", names[j], balances[j]);
	}

	// close again
	fclose(fp);
	return 0;
	//printf("sus");

}
