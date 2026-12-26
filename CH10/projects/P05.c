// #include directives
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// #define directives
#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 5
#define NUM_DIM 2

// No type definitions

// External variables
bool royal, straight, flush, four, three;
int pairs;

// prototypes
void read_cards(int [NUM_CARDS][NUM_DIM]);
void analyze_hand(int [NUM_CARDS][NUM_DIM]);
void print_result(void);
void print_hand(int [NUM_CARDS][NUM_DIM]);

// main
int main(void){
    int hand[NUM_CARDS][NUM_DIM];
    for(;;){
        read_cards(hand);
        analyze_hand(hand);
        print_result();
    }
}

// definitions
void read_cards(int hand[NUM_CARDS][NUM_DIM]){
    char ch, rank_ch, suit_ch;
    int rank, suit;
    bool bad_card, duplicate;
    int cards_read = 0;
    
    for (int card = 0; card < NUM_CARDS; card++){
        for (int dim = 0; dim < NUM_DIM; dim++){
            hand[card][dim] = 0;
        }
    }
    
    while (cards_read < NUM_CARDS){
        bad_card = false;
        duplicate = false;

        printf("Enter a card: ");

        rank_ch = getchar();
        switch (rank_ch){
            case '0': exit(EXIT_SUCCESS);
            case '2': rank = 1; break;
            case '3': rank = 2; break;
            case '4': rank = 3; break;
            case '5': rank = 4; break;
            case '6': rank = 5; break;
            case '7': rank = 6; break;
            case '8': rank = 7; break;
            case '9': rank = 8; break;
            case 'T': case 't': rank = 9; break;
            case 'J': case 'j': rank = 10; break;
            case 'Q': case 'q': rank = 11; break;
            case 'K': case 'k': rank = 12; break;
            case 'A': case 'a': rank = 13; break;
            default: bad_card = true;
        }

        suit_ch = getchar();
        switch (suit_ch) {
            case 'c': case 'C': suit = 1; break;
            case 'd': case 'D': suit = 2; break;
            case 'h': case 'H': suit = 3; break;
            case 's': case 'S': suit = 4; break;
            default: bad_card = true;
        }

        while ((ch = getchar()) != '\n'){
            if (ch != ' ') bad_card = true;
        }

        for (int card = 0; card < NUM_CARDS; card++){
            if (hand[card][0] == rank && hand[card][1] == suit){
                duplicate = true;
                break;
            }
        }

        if (bad_card){
            printf("Bad card; ignored.\n");
        }
        else if (duplicate){
            printf("Duplicate card; ignored.\n");
        }
        else{
            hand[cards_read][0] = rank;
            hand[cards_read][1] = suit;
            cards_read++;
        }
    }
}

void analyze_hand(int hand[NUM_CARDS][NUM_DIM]){
    int rank, suit;
    
    royal = false;
    four = false;
    three = false;
    pairs = 0;

    // check flush
    flush = true;
    suit = hand[0][1];
    for (int card = 1; card < NUM_CARDS; card++){
        if (hand[card][1] != suit){
            flush = false;
            break;
        }
    }

    // print_hand(hand);

    // check for straight, I think I need to sort
    for (int start = 0; start < NUM_CARDS-1; start++){
        int min = start;
        for (int card = start; card < NUM_CARDS; card++){
            if (hand[min][0] > hand[card][0]) min = card;
        }
        int temp_rank = hand[start][0], temp_suit = hand[start][1];
        hand[start][0] = hand[min][0]; hand[start][1] = hand[min][1];
        hand[min][0] = temp_rank; hand[min][1] = temp_suit;
        // print_hand(hand);
    }

    straight = true;
    for (int card = 0; card < NUM_CARDS-1; card++){
        int dif = hand[card+1][0]-hand[card][0];
        if (card == NUM_CARDS-2){
            if (hand[card][0] == 4 && hand[card+1][0] == 13){
                break;
            }
        }
        else if ( dif > 1 || dif == 0){
            straight = false;
        }
    }

    if (straight && hand[0][0] == 9) royal = true;

    // 4, 3 OAK and pairs
    for (int card = 0; card < NUM_CARDS-1; card++){
        if (card < NUM_CARDS-3){
            if (hand[card][0] == hand[card+1][0] &&
                hand[card][0] == hand[card+2][0] &&
                hand[card][0] == hand[card+3][0]) {
                four = true;
                break;
            }
        }
        if (card < NUM_CARDS-2){
            if (hand[card][0] == hand[card+1][0] && 
                hand[card][0] == hand[card+2][0]) {
                three = true;
                card++;
                continue;
            }
        }
        if (hand[card][0] == hand[card+1][0]) {
            pairs++;
        }
    }
}

void print_result(void){
    if (royal && straight && flush) printf("Royal Flush");
    else if (straight && flush) printf("Straight Flush");
    else if (four) printf("Four of a Kind");
    else if (three && pairs == 1) printf("Full House");
    else if (flush) printf("Flush");
    else if (straight) printf("Straight");
    else if (three) printf("Three of a Kind");
    else if (pairs == 2) printf("Two Pairs");
    else if (pairs == 1) printf("Pair");
    else printf("High Card");

    printf("\n\n");
}

void print_hand(int hand[NUM_CARDS][NUM_DIM]){
    printf("[");
    for (int i = 0; i < NUM_CARDS-1; i++){
        printf("%d, ", hand[i][0]);
    }
    printf("%d]\n", hand[NUM_CARDS-1][0]);
}
