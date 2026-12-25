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


