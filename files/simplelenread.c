#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]) {
	char name[100];
	int age;
	double gpa;

	//read the data from simple.out
	int fd = open("simplelen.out", O_RDONLY);

	//read the length first, then read the char array
	//read one char at a time, until you see \0
	int n=0;
	read(fd, &n, sizeof(int));
	read(fd, name, n);

	//do {
		//read(fd, &name[i], 1);
	//} while (name[i++]);
	
	read(fd, &age, sizeof(int));
	read(fd, &gpa, sizeof(double));
	close(fd);
	printf("%s %d %lf\n", name, age, gpa);

}
