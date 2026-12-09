#include <stdio.h>

int main() {
    // always a good practice to initialize variables!
    double weightBananas = 0, weightApples = 0, weightOranges = 0,
           weightCucumbers = 0, weightCherries = 0;

    printf("Enter the weight for Bananas: ");
    scanf("%lf", &weightBananas);

    printf("Enter the weight for Apples: ");
    scanf("%lf", &weightApples);

    printf("Enter the weight for Oranges: ");
    scanf("%lf", &weightOranges);

    printf("Enter the weight for Cucumbers: ");
    scanf("%lf", &weightCucumbers);

    printf("Enter the weight for Cherries: ");
    scanf("%lf", &weightCherries);

    double total = weightBananas * 0.69 + weightApples * 1.19
                 + weightOranges * 0.99 + weightCucumbers * 0.89
                 + weightCherries * 7.99;

    printf("Your total : $%.2f\n", total);
    return 0;
}
