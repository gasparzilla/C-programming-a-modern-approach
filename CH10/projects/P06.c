#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#define STACK_SIZE 100

// External variables
int contents[STACK_SIZE];
int top = 0;
int temp = 0;

// prototypes
void make_empty(void);
bool is_empty(void);
bool is_full(void);
void push(int);
char pop(void);
void stack_overflow(void);
void stack_underflow(void);

int main(void){
    char ch;
    while (true){
        printf("Enter parentheses and/or braces: ");
        scanf(" %c", &ch);
        while(ch != '='){
            if isdigit(ch){
                push((int)ch-(int)'0');
            }
            else{
                switch (ch){
                case '+': temp = pop(); push(pop()+temp); break;
                case '-': temp = pop(); push(pop()-temp); break;
                case '/': temp = pop(); push(pop()/temp); break;
                case '*': temp = pop(); push(pop()*temp); break;
                default: exit(0);
                }
            }
            scanf(" %c", &ch);
        }

        printf("Value of expression: %d\n", pop());

        }
    return 0;
}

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

char pop(void){
	if (is_empty()){
		stack_underflow();
	}
	else{
		return contents[--top];
	}
}

void stack_underflow(void){
    printf("Not enough operands in expression.\n");
    exit(0);
}

void stack_overflow(void){
    printf("Expression is too complex.\n");
    exit(0);
}
