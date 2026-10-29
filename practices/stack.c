// create a stack
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Stack{
    int capacity;
    int top_ptr;
    int* array;
} Stack;

Stack* createStack(int capacity){
    Stack* stack = malloc(sizeof(Stack));
    stack->capacity = capacity;
    stack->top_ptr = -1;
    stack->array = malloc(capacity * sizeof(int));
    return stack;
}

int isFull(Stack* stack){
    return stack->top_ptr == capacity-1;
}

int isEmpty(Stack* stack){
    return stack->top_ptr == -1;
}

void push(Stack* stack, int item){
    if(isFull(stack)) return;
    stack->top_ptr++;
    stack->array[stack->top_ptr] = item;
}

int pop(Stack* stack){
    if(isEmpty(stack)) return -1;
    int item = stack->array[stack->top_ptr];
    stack->top_ptr--;
    return item;
}

int top(Stack* stack){
    return stack->array[stack->top_ptr];
}

// helpers
int isPair(char a, char b){
    if(a=='{' && b=='}' || a=='[' && b==']' || a=='(' && b==')') return 1;
    else return 0;
}


int isMatch(char* exp){
    int length = strlen(exp);
    Stack* stack = createStack(length);
    for(int i = 0; i < length; i++){
        if(exp[i] == '{' || exp[i] == '[' || exp[i] == '{'){
            push(stack, exp[i]);
        }
        else if(exp[i] == '}' || exp[i] == ']' || exp[i] == ')'){
            if(isEmpty(stack)) return false;
            char c = pop(stack);
            if(!isPair(c, exp[i])) return false;
        }
    }

    return isEmpty(stack);
}

//implement a bracket match
int main(){
    char* exp = "{[(a+b)*c+d-e]/(f+g)-(h+j)*k-l)}/(m-n)";
    if(isMatch(exp)) printf("Matched.\n");
    else prinf("Unmatched.\n");
}