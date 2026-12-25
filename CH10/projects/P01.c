#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#define STACK_SIZE 100

// External variables
char contents[STACK_SIZE];
int top = 0;

// prototypes
void make_empty(void);
bool is_empty(void);
bool is_full(void);
void push(char);
char pop(void);
void stack_overflow(void);
void stack_underflow(void);

int main(void){
    char ch;
    printf("Enter parentheses and/or braces: ");
    while((ch = getchar()) != '\n'){
        if (ch == '(' || ch == '[' || ch == '{'){
            push(ch);
        }
        else if ((ch == ')' && pop() != '(') ||
                 (ch == ']' && pop() != '[') ||
                 (ch == '}' && pop() != '{')){
            printf("Parentheses/braces are not nested properly.\n");
            exit(0);
        }
    }
    if (top == 0){
       printf("Parentheses/braces are nested properly.\n"); 
    }
    else{
        printf("Parentheses/braces are not nested properly.\n");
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

void push(char c){
	if (is_full()){
		stack_overflow();
	} 
	else{
		contents[top++] = c;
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
    printf("Parentheses/braces are not nested properly.\n");
    exit(0);
}

void stack_overflow(void){
    printf("Stack overflow.\n");
    exit(0);
}
