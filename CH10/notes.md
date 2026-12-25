# Program Organization

Several issues arise when a progrma contains more than one function. We will cover the difference between local and external variables, blocks, rules and some suggestions on how to organize functions and their associated components.

## Local Variables

a variable declared in the **body** of a function is local to that function. Local variables have the following propierties.

- **Automatic Storage Duration** the storage duration or extent of a variable is the portion of program execution during which storage for the variable exists. The variable and its storage are automatically allocated when the function is called, and deallocated when the function returns. **the variable only exists in memory for as long as the function is running**. 
- **Block Scope** the scope of a variable is the portion of the program text in which the variable can be referenced. Local variables cannot be reused outside of the function block they were defined in.

```C
return_type function_name(parameters){
	// Local variable definition
	type local_variable = value;
	...
}
```

### Parameters

There is no real difference between a local variable and a parameter of a function besdes the automatic initialization when the function is called.

## Static Local Variables

Putting the word static in the declaration of local variables causes them to have **static storage duration** instead of **automatic storage duration**. A variable with **static storage duration** ahs permanent storage location, so it retains its value during program execution.

**The variable will exist after the function returns, but retains block scope. The value stored in the variable can be reused by the same function but is still not visible to others.**

```C
return_type function_name(parameters){
	// Static local variable definition
	static type local_variable;
	...
}
```

## External Variables (Global Variables)

These variables are defined outside the body of any function. They possess the following properties

- **Static storage duration** they possess static storage duration, they stay in the same memory block during the whole execution of the program.
- **File scope** these variables are visible to any function defined after its declaration.

### EXAMPLE: implementing a stack

A stack, like an array, can store multiple data items of the same type. Operations on a stack are limited to **pushing** an item onto the stack and **popping** from the stack. 

One way to implement a stack in `C` is using an array. A sepparate variable will mark the position of the stack top. When empty, the variable holding the value of the top will be 0. We store a value on the array by assigning that value to the array index stored on top.

An incomplete fragment of this program is shown next:

```C
#include <stdbool.h>
#define STACK_SIZE 100

// these will be external variables
int contents[STACK_SIZE];
int top = 0;

void make_empty(void){
	top = 0;
}

bool is_empty(void){
	return (top == 0);
}

bool is_full(void){
	return (top == STACK_SIZE);
}

void push(int i){
	if (is_full()){
		stack_overflow();
	} 
	else{
		contents[top++] = i;
	}
}

int pop(void){
	if (is_empty()){
		stack_underflow();
	}
	else{
		return contents[--top];
	}
}
```

### Pros. and Cons. of Externa Variables

some reasons to be careful when using global variables:

- maintenance is difficult when you need to check every function in the file to see how changing its definition changes the behaviour of the functions
- its difficult to debug when multiple funcitons use it
- low reusability of code

### Example: guessing a number

```C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBER = 100;

// global variables
int secret_number;

// prototypes
void initialize_number_generator(void);
void choose_new_secret_number(void);
void read_guesses(void);

int main(void){
    char command;
    printf("Guess the secret number between 1 ad &d.\n\n", MAX_NUMBER);
    initialize_number_generator();
    do {
        choose_new_secret_number();
        printf("A new number has been chosen.\n");
        read_guesses();
        printf("Play again? (Y/N) ");
        scanf(" %c", &command);
        printf("\n");
    } while (command == 'y' || command == 'Y');

    return 0;
}

void initialize_number_generator(void){
    srand((unsigned) time(NULL));
}
void choose_new_secret_number(void){
    secret_number = rand() % MAX_NUMBER + 1;
}

void read_guesses(void){
    int guess, num_guesses = 0;
    for (;;){
        num_guesses++;
        printf("Enter guess: ");
        scanf("%d", &guess);
        if (guess == secret_number){
            
        }
    }
}
```

## Blocks

There is a difference between compound statements:

```C
{ statements }
```

and blocks:

```C
{ declarations statements }
```

I don't get this part, the only difference is that you can declare functions inside blocks, C99 has no requirements on position of declaration either on blocks or functions.

## Scope

**When a declaration inside a bloc names an identifier that is already visible, the new declaration hides the old one and the identifier takes on a new meaning. at the end of the block this is reversed**

## Organizing a C program

One possible ordering:

+ #include directives
+ #define directives
+ Type definitions
+ Declarations of external variables
+ Prototypes
+ Definition of main
+ Definition of other functions

### Program: classifying a poker hand

```C
// #include directives
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// #define directives
#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 5

// No type definitions

// External variables
int num_in_rank[NUM_RANKS];
int num_in_suit[NUM_SUITS];
bool straigt, flush, four, three;
int pairs;

// prototypes
int read_cards(void);
int analyze_hand(void);
int print_result(void);

// main
int main(void){
    for(;;){
        read_cards();
        analyze_cards();
        print_result();
    }
}

// definitions
int read_cards(void){
    bool card exists[NUM_RANKS][NUM_SUITS];
    char ch, rank_ch, suit_ch;
    int rank, suit;
    bool bad_card;
    int cards_read = 0;

    for (rank = 0; rank < NUM_RANKS; rank++){
        num_in_rank[rank] = 0;
        for (suit = 0; suit < NUM_SUITS; suit++){
            card_exists[rank][suit] = false;
        }
    }
    
    for (suit = 0; suit < NUM_SUITS; suit++){
        num_in_suit[suit] = 0;
    }
    
    while (cards_read < NUM_CARDS){
        bad_card = false;

        printf("Enter a card: ");

        rank_ch = getchar();
        switch (rank_ch){
            case '0': exit(EXIT_SUCCESS);
            case '2': rank = 0; break;
            case '3': rank = 1; break;
            case '4': rank = 2; break;
            case '5': rank = 3; break;
            case '6': rank = 4; break;
            case '7': rank = 5; break;
            case '8': rank = 6; break;
            case '9': rank = 7; break;
            case 'T': case 't': rank = 8; break;
            case 'J': case 'j': rank = 9; break;
            case 'Q': case 'q': rank = 10; break;
            case 'K': case 'k': rank = 11; break;
            case 'A': case 'a': rank = 12; break;
            default: bad_card = true;
        }

        suit_ch = getchar();
        switch (suit_ch) {
            case 'c': case 'C': suit = 0; break;
            case 'd': case 'D': suit = 1; break;
            case 'h': case 'H': suit = 2; break;
            case 's': case 'S': suit = 3; break;
            default: bad_card = true;
        }

        while ((ch = getchar()) != '\n'){
            if (ch != ' ') bad_card == true;
        }

        if (bad_card){
            printf("Bad card; ignored.\n");
        }
        else if (card_exists[rank][suit]){
            printf("Duplicate card; ignored.\n");
        }
        else{
            num_in_rank[rank]++;
            num_in_suit[suit]++;
            card_exists[rank][suit] = true;
            cards_read++;
        }
    }
}

void analyze_hand(void){
    int num_consec = 0;
    int rank, suit;
    
    straight = false;
    flush = false;
    four = false;
    three = false;
    pairs = 0;

    // check flush
    for (suit = 0; suit < NUM_SUITS; suit++){
        if (num_in_suit[suit] == NUM_CARDS){
            flush = true;
        }
    }

    // check for straight
    rank = 0
    while (num_in_rank[rank] == 0) rank==;
    for (; rank < NUM_RANKS && num_in_rank[rank] > 0; rank++){
        num_consec++;
    }
    if (num_consec == NUM_CARDS){
        straight = true;
        return;
    }

    // 4-3 OAK and pairs
    for(rank = 0; rank < NUM_RANKS; rank++){
        if (num_in_rank[rank] == 4) four = true;
        if (num_in_rank[rank] == 3) three = true;
        if (num_in_rank[rank] == 2) pairs++;
    }
}

void print_result(void){
    if (straight && flush) printf("Straight Flush");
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
```
