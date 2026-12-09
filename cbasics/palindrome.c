#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// C string format: "abc\0"
bool isPalindrome(char *s) {
    int n = strlen(s);
    //for loop... if (s[i] != s[n-1-i])
    for(int i=0; i<n/2; i++)
        if  (s[i] != s[n-1-i])
            return false;
    return true;
}

int main()
{
    //get string input and check whether it is a palindrome 
    char input[100];
    printf("Enter input string: ");
    scanf("%s", input);
    //fgets(input, 100, stdin); //safer way to get input
    puts(input);
    if (isPalindrome(input))
        puts("It is a palindrome!");
    else
        puts("It is NOT a palindrome!");
}
