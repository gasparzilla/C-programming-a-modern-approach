#include <stdio.h>

float tax_due(float);

int main(void){
    float income;

    printf("Enter the amount of taxable income: $");
    scanf("%f", &income);   

    printf("Tax due: $%.2f\n", tax_due(income));

    return 0;
}

float tax_due(float income){
    if (income < 750.0f)
        return income * 0.01f;
    else if (income < 2250.0f)
        return 7.5f + (income - 750.0f) * 0.02f;
    else if (income < 3750)
        return 37.5f + (income - 2250.0f) * 0.03f;
    else if (income < 5250)
        return 82.5f + (income - 3750.0f) * 0.04f;
    else if (income < 7000)
        return 142.5f + (income - 5250.0f) * 0.05f;
    return 230.0f + (income - 7000.0f) * 0.06f;
}
