#include <stdio.h>
#include <math.h>

// prototypes
double polynomial(double);

int main(){
    double x;

    printf("Enter a value for x: ");
    scanf("%lf", &x);

    printf("\nThe evaluation of the polynomial is: %.3f\n", polynomial(x));
    return 0;
}

// definitions
double polynomial(double x){
    return 3*pow(x,5) + 2*pow(x,4) - 5*pow(x,3) - pow(x,2) + 7*x - 6;
}
