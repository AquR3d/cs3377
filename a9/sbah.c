#include <stdio.h>
#include <getopt.h>
#include <stdlib.h>
#include <stdbool.h> 

//Usage: sbah [-s startStr] [-n count] leftAdd [rightAdd]

int main(char argc, char *argv[]) {
	char ch;
	int repeatCount=1000;
	//bool startFlag = false;
	char *startStr = NULL;

	//arguments processing: s & n are options, n: means n brings an argument 
	while ((ch = getopt(argc, argv, "s:n:")) != -1) {
		//option character
		switch(ch) {
			case 's': startStr = optarg; //use next arg as the start string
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

	//next arg is prefix string
	char *leftAdd = argv[optind++]; 
	char *rightAdd = leftAdd; //initialize same string for postfix string too
	if (optind < argc) //user specified another string for postfix?
		rightAdd = argv[optind];

	//startFlag true? output "ba\n"
	if (startStr) {
		printf("%s\n", startStr);
		fflush(stdout);
		fprintf(stderr, "%s!\n", startStr);
	}
	//loop repeatCount times
	//read string, add b in front, a in end, output new string (error output too)
	//fprintf(stderr, "...", ...); printf("...", ...);
	char buffer[1000];
	for(int i=0; i<repeatCount; i++) {
		scanf("%s", buffer);
		printf("%s%s%s\n", leftAdd, buffer, rightAdd);
		fflush(stdout);
		fprintf(stderr, "%s%s%s!\n", leftAdd, buffer, rightAdd);
	}
}
