#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 100

// --- Stack Data Structure ---
double stack[MAX_STACK_SIZE];
int top = -1;

// Function to push a value onto the top of the stack
void push(double value) {
    if (top >= MAX_STACK_SIZE - 1) {
        printf("Error: Stack Overflow!\n");
        return;
    }
    stack[++top] = value;
}

// Function to pop (remove and return) a value from the top of the stack
double pop() {
    if (top < 0) {
        printf("Error: Stack Underflow!\n");
        return 0.0;
    }
    return stack[top--];
}

// Function to peek (view) the top value of the stack without removing it
double peek() {
    if (top < 0) {
        printf("Error: Stack is empty!\n");
        return 0.0;
    }
    return stack[top];
}

// --- Main Program ---
int main() {
    char token[50];
    double operand1, operand2, inputValue;

    printf("--- Reverse Polish Calculator ---\n");
    printf("Instructions:\n");
    printf(" '?' followed by a number : Push number to stack (e.g., '? 3.14')\n");
    printf(" '+', '-', '*', '/'       : Perform arithmetic operation\n");
    printf(" '='                      : Print the top of the stack\n");
    printf(" 'q'                      : Quit the program\n");
    printf("---------------------------------\n\n");
    printf("Enter expression: ");

    // Loop to continuously read tokens separated by spaces
    while (scanf("%s", token) == 1) {

        // Quit command
        if (strcmp(token, "q") == 0) {
            break;
        }

        // '?' means read the next input as a number and push it
        if (token[0] == '?') {
            if (scanf("%lf", &inputValue) == 1) {
                push(inputValue);
            } else {
                printf("Error: Invalid number format after '?'.\n");
            }
        }
        // Arithmetic operator: Addition
        else if (token[0] == '+') {
            operand2 = pop();
            operand1 = pop();
            push(operand1 + operand2);
        }
        // Arithmetic operator: Subtraction
        else if (token[0] == '-') {
            operand2 = pop();
            operand1 = pop();
            push(operand1 - operand2);
        }
        // Arithmetic operator: Multiplication
        else if (token[0] == '*') {
            operand2 = pop();
            operand1 = pop();
            push(operand1 * operand2);
        }
        // Arithmetic operator: Division
        else if (token[0] == '/') {
            operand2 = pop();
            operand1 = pop();
            if (operand2 != 0.0) {
                push(operand1 / operand2);
            } else {
                printf("Error: Division by zero!\n");
                push(0.0); // Fallback
            }
        }
        // '=' means print the top of the stack (without popping)
        else if (token[0] == '=') {
            printf("Result: %.2lf\n", peek());
        }
        // Handle invalid input
        else {
            printf("Error: Unknown instruction '%s'\n", token);
        }
    }

    printf("Calculator terminated.\n");
    return 0;
}