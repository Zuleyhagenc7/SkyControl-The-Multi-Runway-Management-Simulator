#include <stdio.h>      
#include <stdlib.h>          
#include "Stack.h" 
   
// Initializes the stack
void initStack(Stack *s)      
{
    s->top = NULL; // Initially, the stack is empty
}
// Checks whether the stack is empty
int isStackEmpty(Stack *s)    
{
    if (s->top == NULL) // If top is NULL, stack is empty
    {
    	return 1;  // Stack is empty
	}
    else
    {
    	return 0; // Stack is not empty      
	}
}
// Adds a new item to the stack
void push(Stack *s, Flight *flight, int runwayNumber) 
{
    StackNode *newNode = (StackNode*)malloc(sizeof(StackNode)); // Allocates memory for stack node

    if (newNode == NULL)// Checks memory allocation
    {
        printf("Memory allocation failed.\n"); 
        return;               
    }

    newNode->flight = flight; // Stores the flight
    newNode->runwayNumber = runwayNumber; // Stores the runway number
    newNode->next = s->top; // New node points to the current top

    s->top = newNode;// New node becomes the top
}
// Removes the top item from the stack
Flight* pop(Stack *s, int *runwayNumber) 
{
    if (isStackEmpty(s))// If stack is empty
    {
        printf("Stack is empty.\n"); 
        return NULL;    
    }

    StackNode *temp = s->top; // Stores the top node
    Flight *flight = temp->flight; // Stores the flight

    *runwayNumber = temp->runwayNumber; // Sends runway number outside the function

    s->top = s->top->next;  // Moves top to the next node

    free(temp); // Frees the removed stack node

    return flight;  // Returns the flight
}
// Displays stack content
void displayStack(Stack *s)   
{
    if (isStackEmpty(s))// If stack is empty
    {
        printf("Stack is empty.\n"); 
        return;              
    }

    StackNode *temp = s->top; // Starts from the top

    printf("\n Command History Stack \n");

    while (temp != NULL) // Traverses the stack
    {
        printf("Flight ID: %d \t Runway: %d\n", temp->flight->flightId, temp->runwayNumber); // Prints flight ID and runway number
        temp = temp->next;  // Moves to the next node
    }
}
