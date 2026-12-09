//Usage: quoteclient <server-fifo-filename>
//
//create own named pipe (fifo) and set permissions
//send this fifo name to server
//open own named pipe
//read the quote and display

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <signal.h>

#define MAXLEN 1000

//imclient <server-fifo> <unique-user-id>  -- make up a user-id!
int main(int argc, char *argv[]) {	

	if (argc != 3) {
		fputs("Usage: imclient <server-fifo> <user-id>\n", stderr);
		exit(1);
	}

    char clientfifo[MAXLEN];
	sprintf(clientfifo, "/tmp/%s-%d", getenv("USER"), getpid());
	mkfifo(clientfifo, 0600);
	chmod(clientfifo, 0622);
	
	//open argv[1] for writing, send clientfifo
	FILE *fp = fopen(argv[1], "w");

	//fputs(clientfifo, fp);
	//add \n after clientfifo to avoid potential race conditions in server
	//printf("sending to main server thread %s %s.\n", clientfifo, argv[2]);
	fprintf(fp, "%s %s\n", clientfifo, argv[2]);
	fclose(fp);

	//open clientfifo for reading and read the quote & print in the screen - improve your life! :-)
	FILE *clientfp = fopen(clientfifo, "r");
	//read the new server-fifo, then open it for writing! as serverfp
	char serverfifo[MAXLEN];
	//fgets(serverfifo, clientfp); -- fscanf() is better! No need to worry about \n
	fscanf(clientfp, "%s", serverfifo);
	char line[MAXLEN];
	fgets(line, MAXLEN, clientfp); //get rid of \n

	//printf("recieved fifo %s from server.\n", serverfifo);

	FILE *serverfp = fopen(serverfifo, "w");
	puts("Keep writing your inputs...");

	int childPid;
	if (!(childPid = fork()))
		//child - responsible for getting user input and sending to server
		while(1) {
			//get the user input - one line at a time and send it to server.
			if (!fgets(line, MAXLEN, stdin))
				break;
		
			//send that line to server
			//to avoid output getting stuck in the local buffer,
			//we need 2 things: \n and fflush(), but \n is already there in line
			fprintf(serverfp, "%s", line);
			fflush(serverfp);
		}
	else {
		//parent - responsible for getting responses from server and displaying
		while (1) {
			if (!fgets(line, MAXLEN, clientfp))
				break;
			printf(line);
		}
		kill(childPid, SIGKILL);
	}

	fclose(clientfp);

	unlink(clientfifo);
}
