#include <stdio.h>

int main()
{
    //get 2 numbers, add them and output 
    int x = 0, y = 0;
    printf("Enter first number: ");
    scanf("%d", &x);  //scanf("%d%d", &x, &y);  reads 2 numbers
    printf("Enter second number: ");
    scanf("%d", &y);  
    printf("Total: %d\nProduct: %d\n", x+y, x*y); // printf("%d", x+y);
    return 0;
}
