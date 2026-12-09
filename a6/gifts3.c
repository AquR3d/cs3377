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

struct Player {
	char name[MAXLEN];
	double balance;
};

//struct is like class - we can use an array of struct (we can use like an array of objects).
struct Player players[MAXPLAYERS];
int numPlayers = 0; //set when actual player data is loaded

//search the player names array and return the index if specified name is found
//return -1 otherwise.
int findIndex(char *name) {
        for(int i=0; i<numPlayers; i++)
            if(strcmp(name, players[i].name) == 0)
               return i;

        return -1;
}

// use binary data file gifts3.dat to read and store the results.

int main(int argc, char *argv[]) {
	/*//code here!
	int numPlayers = 0;

	//reading data - array of Struct - just one fread()
	FILE *filep = fopen("gifts3.dat", "rb"); //for reading
	numPlayers = fread(players, sizeof(struct Player), MAXPLAYERS, filep);
	fclose(filep);
	//...
	//writing data - array of Struct - just one fwrite()
	filep = fopen("gifts3.dat", "wb"); //for writing
	fwrite(players, sizeof(struct Player), numPlayers, filep);
	fclose(filep);
	*/

	if (argc == 1) return 1;

	FILE* fp = NULL;
	// ifnew, create new player balances
	if (strcmp(argv[1], "new") == 0) {
		// printf("sus");
		// fileopen, binary file
		fp = fopen("gifts3.dat", "wb");
		// for arguments...
		for (int i = 2; i < argc; i+=2) {
			// create player
			struct Player ps;
			strcpy(ps.name, argv[i]);
			ps.balance = atof(argv[i+1]);

			// binarywrite player struct
			fwrite(&ps, sizeof(struct Player), 1, fp);

			// print
			printf("%10s: %6.2lf\n", ps.name, ps.balance);
		}

		fclose(fp);
		// return
		return 0;
	}

	// if not new, read file
	fp = fopen("gifts3.dat", "rb");

	// set numPlayers and read players
	numPlayers = fread(players, sizeof(struct Player), MAXPLAYERS, fp);

	fclose(fp);

	// now read arguments
	char* giver = argv[1];

	// get giver index
	int giver_index = findIndex(giver);
	if (giver_index == -1) return 1;

	// we have giver index, get the amount to give
	double to_give = atof(argv[2]);

	// subtract this amount from giver balance
	players[giver_index].balance -= to_give;

	// set to_give and divide it among argc-3 people
	to_give /= (argc-3);

	// for argc-3 times, give the money to those many
	for (int j = 3; j < argc; j++) {
		// get index of name to give
		int recipient = findIndex(argv[j]);
		// if reciipient does not exist, quit the program
		if (recipient == -1) return 1;
		// otherwise, add to their balance to_give / argc-3
		players[recipient].balance += to_give;
	}

	// now Rite back the new data
	fp = fopen("gifts3.dat", "wb");
	fwrite(players, sizeof(struct Player), numPlayers, fp);

	// for each player, print
	for (int i = 0; i < numPlayers; i++) {
		printf("%10s: %6.2lf\n", players[i].name, players[i].balance);
	}
	fclose(fp);
}
