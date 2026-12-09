#include <stdio.h>
#include <getopt.h>
#include <stdlib.h>
#include <stdbool.h> 

//Usage: bah [-s] [-n count]
//bah
//bah -s
//bah -n 5
//bah -s -n5
//bah -n5 s

int main(char argc, char *argv[]) {
	char ch;
	int repeatCount=1000;
	bool startFlag = false;

	//arguments processing: s & n are options, n: means n brings an argument 
	while ((ch = getopt(argc, argv, "sn:")) != -1) {
		//option character
		switch(ch) {
			case 's': startFlag = true;
						break;
			case 'n': repeatCount = atoi(optarg);
						break;
			case '?':
				fprintf(stderr, "Unrecognized option: -%c\n", optopt);
				exit(1);

			default:
				fprintf(stderr, "bah [-s] [-n count]\n");
				exit(2);
		}
	}

	//startFlag true? output "ba\n"
	if (startFlag) {
		printf("ba\n");
		fflush(stdout);
		fprintf(stderr, "ba!\n");
	}
	//loop repeatCount times
	//read string, add b in front, a in end, output new string (error output too)
	//fprintf(stderr, "...", ...); printf("...", ...);
	char buffer[1000];
	for(int i=0; i<repeatCount; i++) {
		scanf("%s", buffer);
		printf("b%sa\n", buffer);
		fflush(stdout);
		fprintf(stderr, "b%sa!\n", buffer);
	}
}
