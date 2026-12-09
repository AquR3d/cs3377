#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


// fib(n) = fib(n-1) + fib(n-2) if n > 1, otherwise return n.
void* fib(void* ptr)
{
	// get n
	// ptr has address of n. dereference n
	int n = *((int*)ptr);
	int* result = malloc(sizeof(int));
	// if n is <= 1, return n.
	if (n < 0) {
		*result = 0;
		return (void*)result;
	}
	if (n <= 1) {
		*result = n;
		return result;
	}

	// create 2 new threads to compute fib(n-1), fib(n-2)
	pthread_t t1, t2;

	int iret1, iret2;
	n--;
	iret1 = pthread_create(&t1, NULL, fib, (void*)&n);
	int n2 = n-1;
	iret2 = pthread_create(&t2, NULL, fib, (void*)&n2);

	// get values back
	void* ptr1;
	void* ptr2;
	pthread_join(t1, &ptr1);
	*result = *(int*)ptr1;
	// free result
	free(ptr1);
	pthread_join(t2, &ptr2);
	*result += *(int*)ptr2;
	// free return of tmp ptr
	free(ptr2);
	
	return (void*) result; //20 like a memory address - not a recommended approach.
}

int main(int argc, char *argv[])
{
     pthread_t thread1;
	 int n = atoi(argv[1]);
     if (pthread_create(&thread1, NULL, fib, (void*) &n))
     	exit(1);

	 void *ptr;
     pthread_join(thread1, &ptr);
	 printf("Return value %d\n", *(int*)ptr);
	 // free ptr
	 free(ptr);
     exit(0);
}

