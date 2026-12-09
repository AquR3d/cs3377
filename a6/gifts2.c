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
	//code here!
	//following line makes sense only for writing to file
	//int fd = open("gifts2.dat", O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
	//if the command is not "new",
	//int fd = open("gifts2.dat", O_RDONLY);

	//how to write and read individual name?
	//simplest approach is to write the name length first, then the actual content
	//to make reading the name from file easier.
	//write(fd, balances, sizeof(double));
	//close(fd);

	//when reading text data, we may not know how many players
	//you can read the following in a loop
	*/

	// get arguments
	// if no arguments, return
	if (argc == 1) return 1;

	// file pointer
	int fd;

	// if first argument is new, then we make names and balances
	if (strcmp(argv[1], "new") == 0) {
		
		// open file
		fd = open("gifts2.dat", O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
		for (int i = 2; i < argc; i+=2) {
			// if name, make name, if balance, put balance.
			// write to file
			// write name length, name, then double
			int n = strlen(argv[i]);
			double balance = atof(argv[i+1]);
			write(fd, &n, sizeof(int)); // name length
			write(fd, argv[i], n); // name
			write(fd, &balance, sizeof(double)); // balance

			printf("%10s: %6.2lf\n", argv[i], balance);
		}

		// close the file
		close(fd);

		return 0;
	}

	// read the file 
	fd = open("gifts2.dat", O_RDONLY);

	// read data and store in array
	int i = 0;
	int n;
	// while reading the nunber is successful
	while (i < MAXPLAYERS && read(fd, &n, sizeof(int))) {
		// read in the name, and the balance
		read(fd, names[i], n); // read name
		read(fd, &balances[i], sizeof(double)); // read balance
		i++;
	}

	// close file
	close(fd);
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

	// write to file
	fd = open("gifts2.dat", O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);

	// print new balances while writing
	for (int j = 0; j < numPlayers; j++) {
		// write size of name
		n = strlen(names[j]);
		write(fd, &n, sizeof(int)); // length of name
		write(fd, names[j], n); // name
		write(fd, &balances[j], sizeof(double)); // balance

		// print to screen
		printf("%10s: %6.2lf\n", names[j], balances[j]);
	}

	// close again
	close(fd);
	return 0;
	//printf("sus");

}
