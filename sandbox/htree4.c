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

  char *buffer = (char *) malloc (fileSize);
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

  //clock_t start = clock();

  // calculate hash value of the whole input file as one big block!
  //uint32_t hash = jenkins_one_at_a_time_hash(buffer, fileSize);

  int numChunks = atoi(argv[2]);
  uint64_t chunkSize = fileSize / numChunks;

  // upside down tree hashing
  char temp[100] = {};
  // allocate numChunks hashes
  uint32_t* hashes = malloc(sizeof(uint32_t) * numChunks);
  // hash numChunks times and store in array to get initial hashes, or the leaves
  for (int i = 0; i < numChunks; i++) {
	hashes[i] = jenkins_one_at_a_time_hash(buffer + i*chunkSize, chunkSize);
  }

  // now we have the first numChunks hashes, then every 2j and 2j+1 hash gets stored as a hash in the jth location.
  // this repeats with the new hashes until there is only 1 hash left.
  // this will make the final hash in hashes[0]
  
  // iteratively decrease by half
  for (int i = numChunks / 2; i >= 1; i /= 2) {
	// for i times...
	for (int j = 0; j < i; j++) {
		// hash together hashes at 2j and 2j+1
		sprintf(temp, "%u%u", hashes[2*j], hashes[(2*j)+1]);
		// hash and store at index j
		hashes[j] = jenkins_one_at_a_time_hash(temp, strlen(temp));
	}
  }
  // store result
  uint32_t hash = hashes[0];
  // free array
  free(hashes);
  // free buffer
  free(buffer);

  //clock_t end = clock();
  printf("hash value = %u \n", hash);
  //printf("time taken = %f \n", (end - start) * 1.0 / CLOCKS_PER_SEC);
  close(fd);
  return EXIT_SUCCESS;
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
