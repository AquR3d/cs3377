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

// global file buffer
char *buffer;

// chunk struct to store parameter for thread, has data as the same parameters as jenkins.
typedef struct {
  const uint8_t* key;
  uint64_t length;
} chunk;

// thread function i made
void *hash_chunk(void *ptr);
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
  clock_t start, end;
  start = clock();

  // get num threads
  int numThreads = atoi(argv[2]);
  // compute chunk size
  uint64_t chunkSize = fileSize / numThreads;

  // upside down tree hash

  // we are going store the ith hash in the array for the initial numThreads hashes
  // this initial hashes will give us the setup to hash every 2

  // make numThreads threads
  pthread_t *threads = (pthread_t*) malloc(sizeof(pthread_t) * numThreads);
  // make numThreads chunk parameter structs
  chunk *chunks = (chunk*) malloc(sizeof(chunk) * numThreads);

  for (int i = 0; i < numThreads; i++) {
  	 // create chunk for parameter
	 chunks[i].key = buffer + i*chunkSize;
	 chunks[i].length = chunkSize;
	 // call thread with chunk parameter struct
	 // create ith thread with ith chunk parameter
	 pthread_create(threads+i, NULL, hash_chunk, (void*)(chunks+i));
  }

  // now we are going to iteratively hash in the array the 2j and 2j+1th hash up to j = i, where i divides by 2 every iteration, and store it in the jth index of the array
  // until there is only 1 hash left in hashes[0]. 
  // make temporary buffer for combining hashes

  for (int i = numThreads / 2; i >= 1; i /= 2) {

     // for i times...
     for (int j = 0; j < i; j++) {
		 // take the 2j and 2j+1th hash and hash the concatentated hash of both
         // we get these hashes by joining the 2j and 2j+1th threads
		 // and get their return values
		 void *ptr1, *ptr2;
		 pthread_join(threads[2*j], &ptr1);
		 pthread_join(threads[2*j+1], &ptr2);
		 // combine hash values into temp buffer
		 char temp[100] = {};
         sprintf(temp, "%u%u", *(uint32_t*)ptr1, *(uint32_t*)ptr2);
		 // free return values
		 free(ptr1);
		 free(ptr2);
         // now do thread for hashing temp
		 // create chunk parameter
		 // if chunk key was not the file buffer, free
		 if (i != numThreads / 2) { // this if statement is so ugly bro
		 	free(chunks[2*j].key);
			free(chunks[2*j+1].key);
		 }
		 // allocate memory for thread parameter so thread still has string
		 int n = strlen(temp);
		 chunks[j].key = malloc(n+1);
		 strcpy(chunks[j].key, temp); // copy the string over
		 chunks[j].length = n;
		 // create thread
		 pthread_create(threads+j, NULL, hash_chunk, (void*)(chunks+j));
     }

  } 
  
  // join last thread
  void *ptr;
  pthread_join(threads[0], &ptr);
  // store the result
  uint32_t hash = *(uint32_t*)ptr;
  free(ptr);
  free(chunks[0].key);
  // free arrays and buffer
  free(chunks);
  free(threads);
  free(buffer);

  // again, using something other than clock() bc clock is based on cpu and not actual elapsed time
  end = clock();
  printf("hash value = %u \n", hash);
  printf("time taken = %f \n", (end - start) * 1.0 / CLOCKS_PER_SEC);
  close(fd);
  return EXIT_SUCCESS;
}

// thread function
// ptr will have const uint8_t* that points to the chunk, and uint64_t length of chunk
// basically same parameter as jenkins, and just does jenkins.
// information put in hash struct
void *hash_chunk(void *ptr) {
	// convert ptr to chunk ptr
	chunk *to_hash = (chunk*) ptr;

	// get chunk information
	const uint8_t* chunk_buffer = to_hash->key;
	uint64_t length = to_hash->length;

	// peform jenkins hash on chunk buffer
	uint32_t hash = jenkins_one_at_a_time_hash(chunk_buffer, length);

	// allocate memory for hash for safe pointer return
	uint32_t *hash_ptr = (uint32_t*) malloc(sizeof(uint32_t)); // sizeof... 32 bits
	*hash_ptr = hash;

	// return hash ptr, this also means caller has to free hash_ptr...
	return (void*) hash_ptr;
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
