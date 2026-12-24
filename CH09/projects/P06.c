#include <stdio.h>
#include <math.h>

// prototypes
int polynomial(int);

int main(){
    int x;

    printf("Enter a value for x: ");
    scanf("%d", &x);

    printf("\nThe evaluation of the polynomial is: %d\n", polynomial(x));
    return 0;
}

// definitions
int polynomial(int x){
    return 3*pow(x,5) + 2*pow(x,4) - 5*pow(x,3) - pow(x,2) + 7*x - 6;
}
