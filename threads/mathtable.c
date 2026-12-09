//Source: https://www.cs.cmu.edu/afs/cs/academic/class/15492-f07/www/pthreads.html

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h> //POSIX thread
#include <string.h>

int limit=0; //global variable - accessible to all threads!
const int MAX_LEN = 10000;
//return type and parameter type dictated by thread creation mechanism
//void * means pointer to memory, but we have no idea what data type it is pointing to.
void *print_mathtable( void *ptr )
{
     int *valuep;
     valuep = (int *) ptr; //assume that pointer is pointing to int 
	 int value = *valuep; //get that integer value
	 //use it to create multiplication table
     char* result = calloc(MAX_LEN, sizeof(char));
	 //char result[MAX_LEN] = {};
	 char buffer[MAX_LEN] = {};
	 for(int i=2; i<=limit; i++) {
	 	sprintf(buffer, "%d * %d = %d\n", i , value , i * value);
		strcat(result, buffer);
	}
	 return (void*) result;
}

int main(int argc, char *argv[])
{
     pthread_t thread1, thread2;

	limit = atoi(argv[1]); //math table upper limit

    /* Create independent threads each of which will execute function */

	//first thread: multiplier is argv[2]
	 int value1 = atoi(argv[2]);
     int iret1 = pthread_create(&thread1, NULL, print_mathtable, (void *) &value1);
     printf("Thread 1 create return value: %d\n",iret1);

	//second thread: multiplier is argv[3]
	 int value2 = atoi(argv[3]);
     int iret2 = pthread_create(&thread2, NULL, print_mathtable, (void *) &value2);
     printf("Thread 2 create return value: %d\n",iret2);

     /* Wait till threads are complete before main continues. Unless we  */
     /* wait we run the risk of executing an exit which will terminate   */
     /* the process and all threads before the threads have completed.   */

	 void* ptr;
     pthread_join(thread1, &ptr);
	// ptr has our return value
	puts((char*) ptr);
	free(ptr);
     pthread_join(thread2, &ptr); 
	puts((char*) ptr);
	free(ptr);
     exit(0);
}

