#include <stdio.h>

// prototypes
void create_magic_square(int, int [*][*]);
void print_magic_square(int , int [*][*]);


int main(void){
    int size;

    printf("This program creates a magic square of a specified size\n");
    printf("The size must be an odd number between 1 and 99\n");
    printf("Enter size of magic square: ");
    scanf("%d", &size);

    int magic_square[size][size];

    create_magic_square(size, magic_square);

    print_magic_square(size, magic_square);

    return 0;
}

//definitions
void create_magic_square(int n, int magic_square[n][n]){
    int x = n * n, y = n / 2; 

    for (int i = 1; i <= n * n; i++){
        magic_square[x % n][y % n] = i;
        if (i%n == 0){
            x = x + 1;
        }
        else {
            y = y + 1;
            x = x - 1;
        }
    }
}


void print_magic_square(int n, int magic_square[n][n]){
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            printf("%3d ", magic_square[i][j]);
        }
        printf("\n");
    }
}

