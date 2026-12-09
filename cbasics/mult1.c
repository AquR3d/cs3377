#include <stdio.h>

int main()
{
	int n = 0;
	printf("Enter number: ");
	scanf("%d", &n);

	for(int i=2; i<=10; i++)
		printf("%5d * %5d = %7d\n", i, n, i*n);
}
