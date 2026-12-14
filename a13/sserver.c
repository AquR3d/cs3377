#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <time.h> 

void pexit(char *errmsg) {
	fprintf(stderr, "%s\n", errmsg);
	exit(1);
}

int main(int argc, char *argv[])
{
    int listenfd = 0, connfd = 0;
    struct sockaddr_in serv_addr; 

    char buffer[1025];
    time_t ticks; 

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
		pexit("socket() error.");
		
    memset(&serv_addr, '0', sizeof(serv_addr));
    memset(buffer, '0', sizeof(buffer)); 

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

	int port = 4999;
	do {
		port++;
    	serv_addr.sin_port = htons(port); 
    } while (bind(listenfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0);
	printf("bind() succeeds for port #%d\n", port);

    if (listen(listenfd, 10) < 0)
		pexit("listen() error.");

	int counter=0;
    while(1)
    {
        connfd = accept(listenfd, (struct sockaddr*)NULL, NULL); 
		counter++;
		printf("connected to client %d.\n", counter);
		if (fork() > 0)
			continue;
	
		// CHILD!!

		// generate random number for client
		srand(time(NULL) + getpid());
		int answer = 1 + rand() % 100; // [1, 100]

		//hardcode to send "ls" command output 
        // snprintf(buffer, sizeof(buffer), "Client %d: %.24s\r\n", counter, ctime(&ticks));
		//FILE *fcommand = popen("ls -l", "r");
		
		int n;
		//get the output of that command and forward it to client
		// while ((n = fread(buffer, 1, sizeof(buffer), fcommand)) > 0)
        // 	write(connfd, buffer, n); 
		
		// tell client to guess a number 1 - 100
		sprintf(buffer, "Guess a number (1-100 inclusive): \0");
		write(connfd, buffer, strlen(buffer));

		// keep track of num guesses
		int numGuesses = 0;

		//read a line from the client and write server response to client
		while ((n = read(connfd, buffer, sizeof(buffer))) > 0) {
			
			numGuesses++;
			// convert line to number
			int guess = atoi(buffer);
			
			//printf("guessed %i. answer: %i", guess, answer);
			//fflush(stdout);
			if (guess == answer) {
				// client guessed correctly!
				// say so
				sprintf(buffer, "Correct! You took %i guesses.\n\0", numGuesses);
				write(connfd, buffer, strlen(buffer));
				break;
			} else if (guess < answer) {
				// client underestimated guess, print '<'
				sprintf(buffer, "My number is greater than that!\n\0");
				write(connfd, buffer, strlen(buffer));
			} else {
				// client overestimated guess, print '>'
				sprintf(buffer, "My number is less than that!\n\0");
				write(connfd, buffer, strlen(buffer));
			}

		}

		printf("served client %d.\n", counter);
		//pclose(fcommand);
        close(connfd);
        //sleep(1);
		exit(0); //this is child server process. It is done!
     }
}
