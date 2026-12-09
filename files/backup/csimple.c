#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

// get full name, age, gpa (double), and store in binary file
#define BUFFSIZE 1000000
char buf[BUFFSIZE];

int main(int argc, char *argv[]) {
	int age;
	double gpa;
	char* name;
	// read name age and gpa
	name = argv[1];
	age = atoi(argv[2]);
	gpa = atof(argv[3]);
	// open() is a system call, fopen() is Cstdlib, ofstream C++ open file
	int fd = open("simple.out", O_WRONLY | O_CREAT, S_IRWXU | S_IRGRP);
	
	// write age, gpa, then name
	write(fd, &age, sizeof(int));
	write(fd, &gpa, sizeof(double));
	write(fd, name, strlen(name));
	close(fd);
	//write(STDOUT_FILENO, buf, n);
}
