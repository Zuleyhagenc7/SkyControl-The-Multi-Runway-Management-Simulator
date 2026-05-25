#ifndef STACK_H  
#define STACK_H               
#include "Flight.h"           

typedef struct StackNode 
{
    Flight *flight;  // Stores the assigned flight
    int runwayNumber;  // Stores the runway number
    struct StackNode *next; // Points to the next stack node
} StackNode;       

typedef struct Stack  
{
    StackNode *top; // Points to the top of the stack
} Stack;               
// Initializes the stack
void initStack(Stack *s);     
// Checks whether the stack is empty
int isStackEmpty(Stack *s);   
// Adds an assignment to the stack
void push(Stack *s, Flight *flight, int runwayNumber); 
// Removes the last assignment from the stack
Flight* pop(Stack *s, int *runwayNumber); 
// Displays the stack
void displayStack(Stack *s);  

#endif              
