//Source: https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

int global = 10;
void *thread_function( void *ptr )
{
	int i = 5;
	printf("Process %d ", getpid());
	printf("Address of i 0x%x Address of global 0x%x\n", &i, &global);
}

int main(int argc, char *argv[])
{
     pthread_t thread1, thread2, thread3, thread4;

    /* Create independent threads each of which will execute function */

     pthread_create(&thread1, NULL, thread_function, NULL);
     pthread_create(&thread2, NULL, thread_function, NULL);
     pthread_create(&thread3, NULL, thread_function, NULL);
     pthread_create(&thread4, NULL, thread_function, NULL);

     pthread_join(thread1, NULL);
     pthread_join(thread2, NULL); 
     pthread_join(thread3, NULL); 
     pthread_join(thread4, NULL); 

     exit(0);
}

