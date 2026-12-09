#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>

//mult table with current process id
int main(int argc, char *argv[])
{
    int x = getpid();
    for(int i=1; i<=10; i++)
    	printf("%4d * %2d = %5d\n", x, i, x*i); 
    return 0;
}

