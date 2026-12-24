# Functions!!!!!

Each function in `C` is essentially a small program, with its own declarations and statements. These small programms allows us to avoid duplicating code that's used more than once.

## Defining and calling functions

Let's see a couple of examples before learning the definitions.

### Example: computing averages

`C` does not have an "average" function, but we can define our own:

```C
double average(double a, double b){
    return (a + b) / 2;
}
```

The basic structure here is:

```C
return_type function_name(parameters){
    declarations;
    statements;
}
```

We can then use the defined function in another program.

```C
#include <stdio.h>

// definition of functions should be before main()
double average(double a, double b){
    return (a + b) / 2;
}

int main(void){
    double x, y, z;

    printf("Enter three numbers: ");
    scanf("%lf%lf%lf", &x, &y, &z);
    printf("Average of %g and %g: %g\n", x, y, average(x, y));
    printf("Average of %g and %g: %g\n", x, z, average(x, z));
    printf("Average of %g and %g: %g\n", y, z, average(y, z));

    return 0;
}
```

### Program: printing a countdown

Not every function has to return a value, to indicate this we use the return type `void`

```C
void print_countdown(int n){
    printf("T minus %d and counting.\n", n);
}
```

### Function definitions

```C
return_type function_name( parameters ){
    declarations;
    statements;
}
```

The return type of funtions can be anything but arrays. `void` specifies the function will not return anything.

After the function name come the parameters, each parameter must have its type specified.

### Function calls

Functions are **called** by stating their name with a list of arguments encsased in parentheses.

functions that return non-void values are generally assigned to a variable, but they can be discarded ommiting the assignation portion of the statement. void functions are called without assigning their value to a variable.

### Program: testing if a number is prime

```C
#include <stdbool.h>
#include <stdio.h>

bool is_prime(int n){
    int divisor;

    if (n <= 1){
        return false;
    }

    for (divisor = 2; divisor * divisor <= n; divisor++){
        if (n % divisor == 0){
            return false
        }
    }

    return true
}

int main(void){
    int n;

    printf("Enter a number: ");
    scanf("%d", &n);
    if (is_prime(n)){
        printf("Number is prime.\n");
    }
    else{
        printf("Number is not prime.\n");
    }

    return 0;
}
```

## Function declarations

declaration of programs are a way to help the compiler understand the function before it is defined, when it is impossible to define a function above its use. Function declaration provides a glimplse at a function's structure whose full definition will appear later. A function declaration is simmilar to the firs line of a function definition, followed by a semi-colon.

```C
return-type function-name ( parameters )
```

the declaration of the funciton must be consistent with its definition ahead. function parameter names can be ommited but this is discouraged as a documentation practice.

## Arguments

**Parameters** appear in function definitions, **Arguments** are expressions that appear in function calls. They can be used as synonyms where this distinction is irrelevant.

in `C` arguments are passed by value: when a function is called, each argment is evaluated and assigned to the corresponding parameter as a copy.

this can be an advantage in reducing the number of genuine variables needed:

```C
int power(int x, int n){
	int i, result = 1;

	for (i = 1; i <= n; i++){
		result = result * x;
	}
	
	return result
}
```

in this function, since `n` is a copy of the original exponent, we can modify it inside of the function removing the need for `ì`.

```C
int power(int x, int n){
	int result = 1;

	while (n-- > 0){
		result = result * x;
	}
	
	return result
}
```

This behaviour also complicates certain types of functions, like one that decomposes a `double` value into an integer part and a fractional part, since a function can't return two numbers, we might want to try passing variables and have the function modify them. This can probably be solved with pointers.

## Array arguments

When a function parameter is a one dimensional array, the length of the array is left unspecified:

```C
int f(int a[]){
	...
}
```

The length of the array must be specified as a parameter if needed, since the use of `sizeof` is not valid for an array parameter.
## Compound Literals

## Example: the quicksort algorithm

