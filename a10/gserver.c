/*
 * read dictionary file to array of words & get ready to play the hangman!
if you are using fgets() to read the word
	  cptr = strchr(line, '\n');
	  if (cptr)
	  	*cptr = '\0';
 However, since we are dealing with words, you can use fscanf(...,"%s", ...) instead!

 * wait for a request to come in (client specifies unique pipename)
 * select a random word using rand()
 * fork() to create a child to handle this client! (dedicated server process for that client)
 * fork() enables games to proceed in parallel. Parent returns to wait for new client requests
 * respond with another unique server-side pipename 
 

 * send a bunch of stars (indicating the word length)
 * for each guess the client sends in, respond with a message 
 * and send updated display word.
 *
 * Whenever you send strings through named pipes, 
 * terminate with '\n' and also do fflush() for that data to make it to other side without getting stuck
 * in buffers.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/types.h>

#define MAXWORDS 100000
#define MAXLEN 1000

char *words[MAXWORDS];
int num_words = 0; // number of words

void playGame(FILE *clientfp, FILE *serverfp, char* word) {

	// starred word to display to client
	int n = strlen(word); // initially the game will start witih all hidden letters
	char *starred_word = malloc(strlen(word)+1);
	for (int i = 0; i < n; i++) starred_word[i] = '*';
	starred_word[n] = '\0';

	// hidden_count will help the game keep track of if the client has won yet.
	int hidden_count = n;
	int wrong_count = 0; // keep track of how many letters that were guessed
						 // and not in the word.

	pid_t pid = getpid();
	// while the client still has letters to find out...
	while (hidden_count > 0) {
		// let the client guess.
		// send message to the client
		fprintf(stderr, "(%d) %s - Enter a letter in word %s > \n", pid, word, starred_word);
		fprintf(clientfp, "Enter a letter in word %s > \n", starred_word);
		fflush(clientfp);
		// wait for client response sent to serverfp
		// if getting input fails, uh oh client perished? exit.
		fprintf(stderr, "(%d) Waiting for client...\n", pid);
		char guess;
		char line[MAXLEN];
		if (!fgets(line, MAXLEN, serverfp)) {
			fprintf(stderr, "(%d) Client quit unexpectedly.\n", pid);
			exit(1);
		}
		guess = line[0];
		// otherwise we have client response.
		fprintf(stderr, "(%d) Obtained client guess \'%c\'.\n", pid, guess);
		// if guessed character is not in word, then state so and increment wrong_count
		if (!strchr(word, guess)) {
			wrong_count++;
			fprintf(stderr, "(%d) %c is not in the word.\n", pid, guess);
			fprintf(stderr, "(%d) Wrong count: %i.\n", pid, wrong_count);
			fprintf(clientfp, "%c is not in the word.\n", guess);
			fflush(clientfp);
			continue;
		}

		// if guess is in the word but already being displayed... bro why did u guess the same
		// character frl (but this is good i have to catch this)
		if (strchr(starred_word, guess)) {
			fprintf(stderr, "(%d) %c is already in the word.\n", pid, guess);
			fprintf(clientfp, "(%d) %c is already in the word.\n", pid, guess);
			fflush(clientfp);
			continue; // dont do unhide logic
		}

		// otherwise, guessed IS in the word. unhide in starred_word
		for (int i = 0; i < n; i++) {
			// if ith letter is guess...
			if (word[i] == guess) {
				// unhide ith letter in starred word to display
				starred_word[i] = guess;
				hidden_count--; // decrement hidden_count
			}
		}
		// reask.
	}
	// loop is over means client won! tell them the word and stats.
	fprintf(stderr, "(%d) Sending final game stats to client. %s - %i\n", pid, word, wrong_count);
	if (wrong_count != 1) 
		fprintf(clientfp, "The word is %s. You missed %i times.\n", word, wrong_count);
	else fprintf(clientfp, "The word is %s. You misses %i time.\n", word, wrong_count);
	fflush(clientfp);

	// free starred word
	free(starred_word);
}

int main(int argc, char *argv[]) {

	//////////////////////////////////////
	// getting resources for server... aka the words lol
	// get all the words from dictionary.txt
	// open file
	FILE *fp = fopen("dictionary.txt", "r");
	// if failed somehow, say fail
	if (!fp) exit(1);

	// read file words
	// line buffer
	char line[MAXLEN];
	while (num_words < MAXWORDS && fgets(line, MAXLEN, fp)) {
		// format line
		char *cptr = strchr(line, '\n');
		if (cptr) *cptr = '\0';
		// allocate memory for string of length line+'\0'
		words[num_words] = (char*) malloc(strlen(line)+1);
		// copy
		//fprintf(stderr, "%s\n", line);
		strcpy(words[num_words], line);
		num_words++;
	}
	// num words should now be the number of words collected from the file
	// and all the words should be stored in the array
	// close the file
	fclose(fp);

	// debug message ig
	fprintf(stderr, "%d words were read.\n", num_words);


	////////////////////////////////////////////////
	// server setup...

	// now pur server needs to lowk exist and make a fifo named pipe to receive
	// client requests
	// name of named pipe for server
	char serverfifo[MAXLEN];
	// make name of the server the '/tmp/dal653718', or whatever user
	sprintf(serverfifo, "/tmp/%s", getenv("USER"));
	// make pipe fifo with serverfifo
	mkfifo(serverfifo, 0600); // gives read write permissions to the user. ugo
	// should i give full perms chat? rwx
	// go past the umask and set permissions for other clients
	chmod(serverfifo, 0622);

	// now we have something for the server to read from, and clients to send requests
	// print server name
	fprintf(stderr, "Send your requests to %s\n", serverfifo);


	/////////////////////////////////////////////////////////
	// SERVER process itself.
	// now we do half loop for the server to wait for client requests...
	while (1) {
		// attempt to open the fifo we just made
		// read from server requests
		FILE *serverfp = fopen(serverfifo, "r");
		// if it cant be opened, ruh roh
		if (!serverfp) {
			fprintf(stderr, "FIFO %s cannot be opened for reading.\n", serverfifo);
			exit(2);
		}
		// opening serverfifo success!
		fprintf(stderr, "Opened %s to read...\n", serverfifo);

		/////////////////
		// SERVER-CLIENT logic
		// get/wait for client requests.
		while (fgets(line, MAXLEN, serverfp)) {
			
			// format line
			char *cptr = strchr(line, '\n');
			if (cptr) *cptr = '\0';

			fprintf(stderr, "Received request from client.\n");
			
			// create server child for this client.
			if (!fork()) {
				// open client file descriptor read from request in 'line'.
				int fd = open(line, O_WRONLY | O_TRUNC);
				FILE *clientfp = fdopen(fd, "w");
				// if somehow fails... bad client >:( make child exit
				if (!clientfp) { exit(1); } // bc bad file descriptor from client
				// otherwise success, setup child server fifo
				char child_serverfifo[MAXLEN];
				// use fifo with child process id
				sprintf(child_serverfifo, "/tmp/%s-%d", getenv("USER"), getpid());
				mkfifo(child_serverfifo, 0600);
				chmod(child_serverfifo, 0622);

				// send child server fifo to client
				fprintf(clientfp, "%s\n", child_serverfifo);
				fflush(clientfp);

				// open dedicated child server fifo to read client responses.
				FILE *child_serverfp = fopen(child_serverfifo, "r");

				// now play game with client
				// setup game by deciding word from dictionary
				srand(time(NULL) + getpid());
				// play game with random word
				fprintf(stderr, "(%d) Playing hangman...\n", getpid());
				playGame(clientfp, child_serverfp, words[rand() % num_words]);
				// server child gets to terminate.
				exit(0);
			}
			// parent waits for more requests...
		}
	}
	
	// server exits, but wont get here
}
