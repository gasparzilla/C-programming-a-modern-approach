#include <stdio.h>

// prototypes
double power(double, int);

int main(void){
    double x;
    int n;

    printf("Enter a base: ");
    scanf("%lf", &x);

    printf("\nEnter an exponent: ");
    scanf("%d", &n);

    printf("\n%.4g to the power of %d is equal to: %.4g", x, n, power(x,n));

    return 0;
}

double power(double x, int n){
    if (n == 1) return x;
    else if (n % 2 == 0) return power(x, n/2)*power(x, n/2);
    return x*power(x, n-1);
}
