// Any generic client like tclient.c will work!

// But you can make it custom & make UI cleaner using the following logic...

/* make up unique pipename for client
 * send it to the server (public pipe)
 * get another unique pipename from the server
 * repeat
 * 	read a line including starred word from the client pipe
 *  display that line to the user 
 *  check whether game is over?
 *  get the user's guess letter
 *  send to the server using server pipe
 */

// custom client for this specific server
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAXLEN 1000

int main(int argc, char *argv[]) {

	/////////////////////////
	// preconditions of having 1 argument
	if (argc != 2) {
		fprintf(stderr, "Usage: gclient.c <server-fifo-name>\n");
		exit(1);
	}

	////////////////////////////////
	// INITIAL CLIENT LOGIC
	// create client fifo for client to send to server
	char clientfifo[MAXLEN];
	sprintf(clientfifo, "/tmp/%s-%d", getenv("USER"), getpid());
	mkfifo(clientfifo, 0600);
	chmod(clientfifo, 0622);

	// open server fifo in argv[1] and send clientfifo name to serverfifo
	// open file descriptor with write only
	int fd = open(argv[1], O_WRONLY | O_TRUNC); // idk why this syntax is the way it is lol
	FILE *serverfp = fdopen(fd, "w");
	// send client name with '\n' to ensure double client things being sent,
	// and always separated by '\n'
	fprintf(serverfp, "%s\n", clientfifo);
	fflush(serverfp);
	fclose(serverfp); // close server because server will send another fifo for us through
	// clientfifo


	// read from our clientfifo
	FILE *clientfp = fopen(clientfifo, "r");
	char serverfifo[MAXLEN];
	fgets(serverfifo, MAXLEN, clientfp);
	char *cptr = strchr(serverfifo, '\n');
	if (cptr) *cptr = '\0';
	
	//fprintf(stderr, "Recieved %s as new server fifo.\n", serverfifo);


	///////////////////////
	// CLIENT-SERVER Communication.
	// open newly provided server pointer
	serverfp = fopen(serverfifo, "w");
	if (!serverfp) {
		fprintf(stderr, "FIFO %s cannot be opened for writing.\n", serverfifo);
		exit(2);
	}
	// now have conversation with server.
	while (1) {
		// read a line from our clientfifo, if read fails, break;
		char line[MAXLEN];
		if (!fgets(line, MAXLEN, clientfp)) break;
		
		//fprintf(stderr, "Received information from server.\n");
		// line read success if here.
		// format line
		char *cptr = strchr(line, '\n');
		if (cptr) *cptr = '\0';
		// if that line contains "Enter a" // strstr(line, "Enter a")
		if (strstr(line, "Enter a")) {
			// prine line server sent
			fprintf(stderr, "%s", line);
			// get input from user
			char response[100];
			scanf("%s", response); // get response
			
			//send one char to server
			//fprintf(stderr, "Sending \'%c\' as character to guess to server.\n", response[0]);
			fprintf(serverfp, "%c\n", response[0]);
			fflush(serverfp);

		// if the server sends the final message...
		} else if (strstr(line, "The word is ")) {
			fprintf(stderr, "%s\n", line);
			break; // no more game
		} else {
			fprintf(stderr, "%s\n", line);
		}
	}
	// unlink clientfifo
	unlink(clientfifo);
	//fprintf(stderr, "Client process ended.\n");
}
