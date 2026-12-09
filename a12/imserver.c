#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <signal.h>
#include <pthread.h>

#define MAXWORDS 10000
#define MAXLEN 1000
#define MAXCLIENTS 100

char usernames[MAXCLIENTS][MAXLEN];
FILE *clientfps[MAXCLIENTS] = {}; //to write to each client
int numClients = 0;

void *server_child(void *ptr) {
	
	int clientIndex = (int) ptr;
	//printf("%s thread...\n", usernames[clientIndex]);
	//create dedicated server fifo - use pthread_self() instead of getpid() to create unique server fifo
	char filename[MAXLEN];
	sprintf(filename, "/tmp/%s-%d", getenv("USER"), pthread_self());
	mkfifo(filename, 0600);
	chmod(filename, 0622);
	//send it to the client - clientfps[clientIndex]
	FILE* clientfp = clientfps[clientIndex];
	fprintf(clientfp, "%s\n", filename);
	fflush(clientfp);
	// open our server filename for reading
	FILE* serverfp = fopen(filename, "r");
	//printf("waiting for %s...\n", usernames[clientIndex]);
	//wait to read from client in a loop
	char line[MAXLEN] = {};
	while (fgets(line, MAXLEN, serverfp)) {
		//process the command
		// tokenize
		char *token = strtok(line, " \n");

		// if command is to "list" users....
		if (strcmp(token, "list") == 0) {
			// list users
			for (int i = 0; i < numClients; i++) {
				fprintf(clientfp, "%s ", usernames[i]);
				fflush(clientfp);
			}
			fprintf(clientfp, "\n");
			fflush(clientfp);
		} else if (strcmp(token, "send") == 0) { // cmd for "send" msg?
			// get person to send to in next token
			char *sendee = strtok(NULL, " \n");
			// if sendee doesn't exist, state so
			int sendeeIndex = -1;
			for (int i = 0; i < numClients; i++) {
				// if the sendee exists unde
				if (strcmp(usernames[i], sendee) == 0) {
					sendeeIndex = i;
					break;
				}
			}
			// if we could not find this username, state so
			if (sendeeIndex < 0) {
				fprintf(clientfp, "Sorry, %s hasn't joined yet.\n", sendee);
				fflush(clientfp);
				continue; // receive next input
			}

			// otherwise, let's send those sweet words!
			int numWords = 0;
			// get sendee fp
			FILE* sendeefp = clientfps[sendeeIndex];
			fprintf(sendeefp, "%s says ", usernames[clientIndex]);
			fflush(sendeefp);
			while (numWords < MAXWORDS && (token = strtok(NULL, " \n"))) {
				fprintf(sendeefp, "%s ", token);
				fflush(sendeefp);
			}
			fprintf(sendeefp, "\n");
			fflush(sendeefp);

			// tell sender that message was sent
			fprintf(clientfp, "Message sent!\n");
		}
		// otherwise, ignore.
		fflush(clientfp);
	}

	return NULL;
}

int main() {
	char line[MAXLEN];

	srand(getpid() + time(NULL) + getuid());
	// puts(words[rand() % numWords]);
	
	//create a named pipes to read client's requests
	char filename[MAXLEN];
	sprintf(filename, "/tmp/%s", getenv("USER"));
	//sprintf(filename, "/tmp/%s-%d", getenv("USER"), getpid());
	mkfifo(filename, 0600);
	chmod(filename, 0622);
	printf("Send your requests to %s\n", filename);

	while (1) {
		FILE *fp = fopen(filename, "r");
		if (!fp) {
			printf("FIFO %s cannot be opened for reading.\n", filename);
			exit(2);
		}
		printf("Opened %s to read...\n", filename);

		//wait for clients' requests
		while (fgets(line, MAXLEN, fp)) {

			// if we have max clients... pretend to keep receiving client requests ig lol
			if (numClients >= MAXCLIENTS) continue;

			//use strtok() to get clientfifo and username
			char *clientfifo = strtok(line, " \n");
			char *userName = strtok(NULL, " \n");

			//create a server_child thread instead of fork(), move the following code there and continue...
			//use pthread_self() instead of getpid()
			// line should have client pipe
			// attempt to open
			FILE* clientfp = fopen(clientfifo, "w");
			// if failed... bad client <.< skip this rq
			if (!clientfp) continue;
			// otherwise, store and do thread
			clientfps[numClients] = clientfp;
			strcpy(usernames[numClients], userName);
			// thread
			//printf("creating thread...\n");
			pthread_t child;
			pthread_create(&child, NULL, server_child, (void*)numClients);
			printf("%s joined!\n", userName);
			numClients++;

			//printf("server thread...\n");
		}
		fclose(fp);
	}
}
