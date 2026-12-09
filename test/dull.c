#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[]) {
    
    
    // get input
    int n; // # of DuLLs
    int p; // # of programs
    int s; // # of state transitions
    
    char buffer[100] = {};
    // read parameters
    fgets(buffer, 100, stdin);
    sscanf(buffer, "%i %i %i", &n, &p, &s);
    //printf("%i %i %i read\n", n, p, s);
    // N spaced integers
    // create array of N integers
    int dull_sizes[20] = {};
	// array of N bools to keep track of number of programs using ith dull
	int dulls_used[20] = {};
    
    // read line
    fgets(buffer, 100, stdin);
    char *token = strtok(buffer, " \n");
    dull_sizes[0] = atoi(token);
    //printf("%i read\n", dull_sizes[0]);
    // read n ints
    for (int i = 1; i < n; i++) {
        // tokenize
        token = strtok(NULL, " \n");
        dull_sizes[i] = atoi(token);
        //printf("%i read\n", dull_sizes[i]);
    }
    
    // create memory for program sizes
    int p_sizes[9] = {};
    // memory for DuLLs used by ith program
    char *p_dulls[9] = {};
    // read p lines
    for (int i = 0; i < p; i++) {
        // read the line
        fgets(buffer, 100, stdin);
		// tokenize
		token = strtok(buffer, " \n");
		// first token has int
		p_sizes[i] = atoi(token);
		// second token has dulls
		token = strtok(NULL, " \n");
		// allocate memory
		p_dulls[i] = (char*) calloc(strlen(token)+1, sizeof(char));
		// copy
		strcpy(p_dulls[i], token);
		
		//printf("%i %s read\n", p_sizes[i], p_dulls[i]);
    }

	// input basically done, but now we're going to compute max memory
	int max = 0;
    int memory = 0; // keep track of memory being used

    // create memory for state transitions
    // read line
    fgets(buffer, 100, stdin);
    token = strtok(buffer, " \n");
    // read s integers
    for (int i = 0; i < s; i++) {	

		// curr transition
		int curr_t = atoi(token);
		
		// if curr_t is negative, a program quit
		if (curr_t < 0) {
			// correct index
			curr_t = -1 -curr_t;
			// try to reduce memory
			// subtract program size from curr memory
			memory -= p_sizes[curr_t];
			// get dulls
			char *dulls = p_dulls[curr_t];
			// for each dull, subtract 1 use from dulls_used where dulls_used array represents the number of programs is using the ith dull
			// where the ith dull is the dull index - 'A'.
			int num_dulls = strlen(dulls); // go through every dull
			for (int j = 0; j < num_dulls; j++) {
				int idx = dulls[j] - 'A'; // index here is will is the converted dull index to be in the array
				dulls_used[idx]--; // subtract 1 because 1 less program using the idxth dull
				// if idxth dull has reached 0, we reduce memory use
				if (dulls_used[idx] == 0) {
					memory -= dull_sizes[idx]; // reduce memory by the amount of memory this dull uses	
				}
			}
		}

		// otherwise, add memory
		else if (curr_t > 0) {
			// do correct index
			curr_t--;
			// add program size
			memory += p_sizes[curr_t];
			// add dulls sizes if not used alreaedy
			char *dulls = p_dulls[curr_t];
			// each dull
			int num_dulls = strlen(dulls);
			for (int j = 0; j < num_dulls; j++) {
				int idx = dulls[j] - 'A';
				// if currently 0, we are about to add memory
				if (dulls_used[idx] == 0) {
					memory += dull_sizes[idx]; // add dull memory
				}
				dulls_used[idx]++;
			}
		}

		// now we compare current memory and max
		if (max < memory) max = memory;

		// tokenize for next
        token = strtok(NULL, " \n");
    }

	// print max
	printf("%i\n", max);

    exit(0);
}


