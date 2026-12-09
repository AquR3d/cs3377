#include <stdio.h>

int main()
{
    //get age as input and say something different based on a limit
    int age = 0;
    printf("Enter age: ");
    scanf("%d", &age);
    if (age < 50)
        puts("You are fast & furious!\n");
    else 
        puts("You are old & wise!\n");
}
