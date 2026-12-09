#include <stdio.h>     
#include <stdlib.h>   
#include <stdint.h>  
#include <inttypes.h>  
#include <errno.h>     // for EINTR
#include <fcntl.h>     
#include <unistd.h>    
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/stat.h>
#include <string.h>
#include <pthread.h>

#define MAXLEN 100

// global file buffer
char *buffer;
int numThreads = 0;
uint64_t chunkSize;

// chunk struct to store parameter for thread, has data as the same parameters as jenkins.
typedef struct {
  const uint8_t* key;
  uint64_t length;
  uint32_t i; // thread index
  uint32_t hash; // put return value here, unconvential but to avoid using memory allocation idk
  bool returned; // to see if the thread returned or could not return
} chunk;

// thread function i made
void *child(void *ptr);
// Print out the usage of the program and exit.
void usage(char*);
uint32_t jenkins_one_at_a_time_hash(const uint8_t* , uint64_t );

int main(int argc, char *argv[]) 
{
  int32_t fd;

  // input checking 
  if (argc != 3)
    usage(argv[0]);


  // open input file
  fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    perror("open failed");
    exit(EXIT_FAILURE);
  }

  // use fstat to get file size
  struct stat fileInfo;
  if (fstat(fd, &fileInfo)) {
		perror("file not found.");
		exit(EXIT_FAILURE);
	}
  uint64_t fileSize = fileInfo.st_size;

  buffer = (char *) malloc (fileSize);
  if (buffer == NULL) {
		perror("Memory allocation failure.");
		exit(EXIT_FAILURE);
  }
  uint64_t nread = 0;
  ssize_t n = 0;
  //as long as there is more data to read, keep reading! We may need to use multiple read() to read huge files.
  while ((nread < fileSize) && ((n = read(fd, &buffer[nread], fileSize-nread)) > 0)) {
  	nread += n;
	//n = read(fd, &buffer[nread], fileSize-nread);
  }
  	
  if (n < 0) {
		perror("File read error.");
		exit(EXIT_FAILURE);
  	}
  // clock() gets more with more threads? so using different time calculation instead
  //clock_t start, end;
  //start = clock();

  // get num threads
  numThreads = atoi(argv[2]);
  // compute chunk size
  chunkSize = fileSize / numThreads;

  // upside down tree hash
  pthread_t t1;
  // create chunk parameters
  chunk c = {};
  c.key = buffer;
  c.length = chunkSize;
  c.i = 0;
  c.returned = false;
  // create thread
  pthread_create(&t1, NULL, child, (void*)&c);
  // join thread and get return value
  void *ptr;
  pthread_join(t1, &ptr);
  // get final hash
  uint32_t hash = *(uint32_t*)ptr;
  free(ptr);
  free(buffer);

  // again, using something other than clock() bc clock is based on cpu and not actual elapsed time
  // end = clock();
  printf("hash value = %u \n", hash);
  // printf("time taken = %f \n", (end - start) * 1.0 / CLOCKS_PER_SEC);
  close(fd);
  return EXIT_SUCCESS;
}

// thread function
// similar to child function in tree2.c but has different parameters and has
// hash key and length
void *child(void *ptr) {

	// get parameters
	chunk *params = (chunk*) ptr;
	params->returned = false;
	// create left and right children threads
	pthread_t t1, t2;
	chunk p1, p2;
	int n = params->i;
	bool left = false, right = false;
	// complete binary tree structure
	if (2*n+1 < numThreads) { // numThreads global variable for threads
		// edit left child parameters
		p1 = *params;
		p1.i = 2*n+1;
		// create thread
		pthread_create(&t1, NULL, child, (void*)&p1);
		left = true;

		if (2*n+2 < numThreads) {
			// edit right hcild parameters
			p2 = *params;
			p2.i = 2*n+2;
			pthread_create(&t2, NULL, child, (void*)&p2);
			right = true;
		}
	}

	// hash current block, buffer and chunkSize global variables
	uint64_t offset = (uint64_t)n*chunkSize;
	// check integer overflow
	if (n != 0 && offset < chunkSize) {
		fprintf(stderr, "line 145: Integer overflow for offset. got %u * %u = %u\n", n, chunkSize, offset);
		exit(1);
	}
	if (buffer + offset < buffer) {
		// another integer overflow
		fprintf(stderr, "line 151: Integer overflow for buffer + offset.\n");
		exit(1);
	}
	uint32_t hash = jenkins_one_at_a_time_hash(buffer + offset, chunkSize);
	// concatenate left
	
	// join children
	void *ptr1 = NULL, *ptr2 = NULL;
	// if we have left child, join
	if (left) {
		pthread_join(t1, &ptr1);
		if (!ptr1) { // if p1 didn't return anything even though we expected a return...
			fprintf(stderr, "line 150 error msg: ptr1 is null when expected to not be null.\nthread index %i\n", n);
			exit(1);
		}

		// i'm doing this very unconventionally, but we're going to open a pipe and write to it, and allocate reads
		//int fds[2];
		//pipe(fds);
		
		// open file pointer
		//FILE *fp = fdopen(fds[1], "w");

		/*if (!fp) {
			fprintf(stderr, "line 162: could not open a file pointer for hashes.");
			exit(2);
		}*/

		char to_hash[MAXLEN] = {};

		// concatenate
		// if right exists too, concatenate that too
		if (right) {
			pthread_join(t2, &ptr2);
			if (!ptr2) {
				fprintf(stderr, "line 171 error msg: ptr2 is null when expected to not be null.\nthread index %i\n", n);
				exit(3);
			}

			// we're gonna use fprintf and write the 3 hashes
			sprintf(to_hash, "%u%u%u", hash, *(uint32_t*)ptr1, *(uint32_t*)ptr2);
			// free ptr2
			free(ptr2);
		} else {
			// otherwise only left child and hahs block
			sprintf(to_hash, "%u%u", hash, *(uint32_t*)ptr1);
			// free ptr1
			free(ptr1);
		}

		// no more writing so close
		//fclose(fp);
		// but now we read lol
		//fp = fdopen(fds[0], "r");

		// now we're going to create a char* and allocate reads
		/*char *to_hash = NULL;
		// create buffer for reading
		char buffer_read[MAXLEN] = {};
		int nread = 0; // bytes read
		// open new file pointer to write
		while (fgets(buffer_read, MAXLEN, fp)) {
			// get size of characters read
			nread = strlen(buffer_read);
			// allocate n chars plus chars already in temp
			// if to_hash is already empty, allocate n+1
			if (!to_hash) {
				to_hash = calloc(nread+1, sizeof(char));
				// copy the buffer_read into to_hash
				strcpy(to_hash, buffer_read);
			} else {
				// if not null, we need to reallocate more memory...
				// store current string in a temporary string
				char *temp = (char*) calloc(strlen(to_hash)+strlen(buffer_read)+1, sizeof(char));
				// copy into temp
				strcpy(temp, to_hash);
				// free to_hash
				free(to_hash);
				// put memory in to_hash
				to_hash = temp;
				// concatenate buffer_read on to_hash
				strcat(to_hash, buffer_read);
			}
		}

		// close reading
		fclose(fp);*/
		
		// hash to_hash
		hash = jenkins_one_at_a_time_hash(to_hash, strlen(to_hash));

	}

	// return hash in params
	//params->hash = hash;
	params->returned = true;

	//return NULL;

	// return hash
	// allocate memory
	uint32_t *return_hash = calloc(1, sizeof(uint32_t));
	if (!return_hash) {
		fprintf(stderr, "line 170: calloc of 32 bits failed.\n");
		exit(1);
	}
	*return_hash = hash;

	// return
	return (void*) return_hash;
}

uint32_t jenkins_one_at_a_time_hash(const uint8_t* key, uint64_t length) 
{
  uint64_t i = 0;
  uint32_t hash = 0;

  while (i != length) {
    hash += key[i++];
    hash += hash << 10;
    hash ^= hash >> 6;
  }
  hash += hash << 3;
  hash ^= hash >> 11;
  hash += hash << 15;
  return hash;
}


void usage(char* s) 
{
  fprintf(stderr, "Usage: %s filename num_threads\n", s);
  exit(EXIT_FAILURE);
}
