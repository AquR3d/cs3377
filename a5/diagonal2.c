#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define LINESIZE 16

// write word into file
void diagonal_word(int fd, char* word, int reverse) {

	// create white space
	char space = ' ';
	for(int line=0; line<LINESIZE; line++)
		for(int column=0; column<LINESIZE; column++)
			write(fd, &space, 1);



	//Each line of od outputs 16 characters 
	//So, to make the output diagonal, we will use 0, 17, 34, ....
	int n = strlen(word);
	for(int i=0; i<n; i++) {
		// if reverse, do different lseek, idk what lseek does but i assume it does something with the diagonal
		if (!reverse) { lseek(fd, -256 + (LINESIZE+1)*i, SEEK_END); } // from the end of the file, go to the beginning of the 256 spaces, and make a diagonal from there
		else { lseek(fd, -256 + (LINESIZE-1)*(i+1), SEEK_END); } 
		// from the end of the file, go the beginning of 256 spaces, and make anti diagonal
		write(fd, &word[i], 1);
	}

	// then go to end of file
	lseek(fd, 0, SEEK_END);
}

//use one command line argument
int main(int argc, char *argv[]) {
	if (argc <  2) {
		printf("Usage: diagonal <textstring>\n");
		return -1;
	}
	
	//create a file so that 16 rows of empty will appear with od -c command
	int fd = open("diagonal2.out", O_CREAT | O_WRONLY | O_TRUNC, S_IRUSR | S_IWUSR);
	// write word
	// for every argument...
	for (int i = 1; i < argc; i++) {
		// every other word is diagonal
		diagonal_word(fd, argv[i], (i-1) % 2);
	}

	// close file
	close(fd);
	puts("diagonal2.out has been created. Use od -c diagonal2.out to see the contents.");
}
