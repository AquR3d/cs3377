#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

//read all the quotes from quotes.txt
//when client asks for a motivational quote, select one randomly and send it out.

#define MAXQUOTES 10000
#define MAXLEN 1000

char *quotes[MAXQUOTES];
int numQuotes=0;
int numUsers=0;

int main() {
	char line[MAXLEN];

	FILE *fp = fopen("quotes.txt", "r");
	if (!fp) {
		puts("quotes.txt cannot be opened for reading.");
		exit(1);
	}
	int i=0;

	//read one line at a time, allocate memory, then copy the line into array
	while (fgets(line, MAXLEN, fp)) {
		quotes[i] = (char *) malloc (strlen(line)+1);
		strcpy(quotes[i], line);
		i++;
	}
	numQuotes = i;
	printf("%d quotes were read.\n", numQuotes);

	// puts(quotes[rand() % numQuotes]);
	
	//create a named pipes to read client's requests
	char filename[MAXLEN];
	sprintf(filename, "/tmp/%s-%d", getenv("USER"), getpid());
	mkfifo(filename, 0600);
	chmod(filename, 0622);
	printf("Send your requests to %s\n", filename);

	while (numUsers < 10) {
		FILE *fp = fopen(filename, "r");
		if (!fp) {
			printf("FIFO %s cannot be opened for reading.\n", filename);
			exit(2);
		}

		printf("Opened %s to read...\n", filename);
		while (fgets(line, MAXLEN, fp)) {
			char *cptr = strchr(line, '\n');
			if (cptr) 
				*cptr = '\0';
	
			// increment numUsers
			numUsers++;
			//create a child to send the response.
			if (fork() == 0) {
				srand(getpid() + time(NULL) + getuid());
				int quoteNumber = rand() % numQuotes;
				//FILE *clientfp = fopen(line, "w");
				int fd = open(line, O_WRONLY | O_TRUNC);
				FILE *clientfp = fdopen(fd, "w");
				printf("%s: ", line);
				if (clientfp) {
					printf("%s", quotes[quoteNumber]);
					fflush(stdout);
					fputs(quotes[quoteNumber], clientfp);
					fflush(clientfp);
					fprintf(clientfp, "\n");
					fflush(clientfp);
					// put caller number message
					if (numUsers != 5 && numUsers != 10) {
						// default
						printf("Sorry, you are caller #%i", numUsers);
						fprintf(clientfp, "Sorry, you are caller #%i", numUsers);
						fflush(clientfp);
					} else {
						// winner!
						puts("Congratulations, you won free tickets!");
						fputs("Congratulations, you won free tickets!", clientfp);
						fflush(clientfp);
					}
					fclose(clientfp);
				}
				putchar('\n');
				exit(0);
			}
		}
		fclose(fp);
	}
}
