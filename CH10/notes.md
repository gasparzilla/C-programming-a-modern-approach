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
- **File scope** these variables are visible to any function defined after its declaration
