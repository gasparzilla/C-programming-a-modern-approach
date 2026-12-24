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

```C
int f(int a[]){
    int len = sizeof(a) / sizeof(a[0]);
	...
}
```

`sizeof()` will not give the right anwser due to array arguments being treated as pointers.

The following example sums the elements of an array, since we need to know the length of the array beforehand, it is passed as a parameter of the function.

```C
// prototype
int sum_array(int [], int);

// definition
int sum_array(int a[], int n){
    int sum = 0;

    for (int i = 0; i < n; i++){
        sum += a[i];
    }

    return sum;
}
```

Functions with array parameters are allowed to change elements of said array. The change is refleced on the array since this is not copied, but used by reference.

For multidimensional arrays, only the first dimension can be omitted. All other dimensions must be specified.

```C
#define DY 100

// prototype

// definition
int sum_2d_array(int a[][DY], int n){
    sum = 0;

    for (int i = 0; i < n; i++){
        for (int j = 0; j < DY; j++){
            sum += a[i][j];
        }
    }

    return sum;
}
```

## Variable-Length Array Parameters

`C99` adds a way for functions to directly know the length of an array.

```C
// prototype
int sum_array(int, int [*]);

// definition
int sum_array(int n, int a[n]){
    ...
}
```

By having the parameter n defined before the array, we can use it to define its length exactly.

The length of a variable length array can be any axpression:

```C
int conctenate(int m, int n, int a[m], int b[m], int c[n+m]);
```

And multidimensional arrays can also be ov variable length.

```C
int sum_2d_array(int n, int m, int a[n][m]);
```

## Compound Literals

Not too interesting I guess. Will revisit proably.

You can define arrays on the fly by specifying what elements it contains.

```C
total = sum_array((int []){1,2,3,4,5}, 5);
total = sum_array((int []){i, j+1, k-1, i*j*k}, 4);
```

## The `return` Statement

Any non-void function must terminate using the `return` statement to return a specific value of the type defined for the function.

```C
return expression ;
```

The expression is often constant or a variable, but it can be a more complex expression.

Returns can also be used in `void` functions to stop the process at a certain point, as long as no expression is being returned.

## Program Termination

The return of the `main()` function is a status code: 0 if program terminated normally and 1 if there is a failure.

### the `exit()` function

The exit function is another way to terminate a C program, being included in the `<stdlib.h>`.

```C
exit(0);
exit(EXIT_SUCCESS);
exit(1);
exit(EXIT_FAILURE);
```

This function can be called enywhere in the program to terminate it.

## Recursion

A function is recursive if it calls or returns itself.

```C
int factorial(int n){
    if (n <= 1){
        return 1;
    }
    else{
        return n * factorial(n-1);
    }
}
```

C allows recursion but is not too encouraged or used.

All recursive functions require a termination condition to avoid infinite recursion.


## Example: the quicksort algorithm

Quicksort uses recursion to implement a divide and conquer strategy in order so sort an arary.

Its basic structure is:

+ Choose an array element _e_ and rearange the array so that the elements 1,...,i-1 are less or equal than _e_ and the elements i+1,...,n are greater or equal than _e_.
+ sort elements 1,...,i-1 recursively
+ sort elements i+1,...,n recusively

```C
#include <stdio.h>

#define N 10

void quicksort(int a[], int low, int high);
int split(int a[], int low, int high);

int main(void){
    int a[N], i;
}

void quicksort(int a[], int low, int high){
    int middle;

    if (low >= high) return;
    
    middle = split(a, low, high);
    quicksort(a, low, middle-1);
    quicksort(a, middle+1, high);
}

int split(int a[], int low, int high){
    int part_element = a[low];

    for(;;){
        while(low < high && part_element <= a[high]){
            high--
        }
        if (low >= high) break;
        a[low++] = a[high];

        while(low < high && a[low] <= part_element){
            low++;
        }
        if (low >= high) break;
        a[high--] = a[low];
    }

    a[high] = part_element;
    return high;
}
```
