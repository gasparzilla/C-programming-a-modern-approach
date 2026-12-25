#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

// prototypes
int roll_dice(void);
bool play_game(void);

// global variables
int point = 0;
bool flag = true;

int main(void){
    srand((unsigned) time(NULL));

    char ch = 'y';
    int wins = 0, losses = 0;

    while (ch == 'y' || ch == 'Y'){
        if (play_game()) wins++;
        else losses++;

        flag = true;
        point = 0;

        printf("Play again? ");
        scanf(" %c", &ch);
    }

    printf("Wins: %d    Losses %d\n", wins, losses);

    return 0;
}

int roll_dice(void){
    int d1, d2;
    d1 = rand() % 6 + 1;
    d2 = rand() % 6 + 1; 
    return d1+d2;
}

bool play_game(void){
    int roll = roll_dice();
    printf("You rolled: %d\n", roll);
    if (roll == 7 || roll == 11 || roll == point){
        printf("You win!\n\n");
        return true;
    }
    if (roll == 2 || roll == 3 || roll == 12){
        printf("You lose!\n\n");
        return false;
    }
    if (flag){
        point = roll;
        flag = false;
        printf("Your point is %d\n", point);
    }
    play_game();
}
