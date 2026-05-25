#include <stdio.h>            
#include <stdlib.h>           
#include "Queue.h"  

void initQueue(Queue *q)
{
    q->front = NULL; // front is empty
    q->rear = NULL; // rear is empty
    q->count = 0;   //the queue has zero flights
}

Flight* createFlight(int id, FlightType type, int fuel, int emergency) // Creates a new flight
{
    Flight *newFlight = (Flight*)malloc(sizeof(Flight)); // Allocates memory for a new flight

    if (newFlight == NULL)    // Checks memory allocation
    {
        printf("Memory allocation failed.\n"); // Prints error message
        return NULL;          // Returns NULL if allocation fails
    }

    newFlight->flightId = id; // Assigns flight ID
    newFlight->type = type;   // Assigns flight type
    newFlight->fuel = fuel;   // Assigns fuel level
    newFlight->emergency = emergency; // Assigns emergency status
    newFlight->waitTime = 0;  // Sets initial waiting time to zero
    newFlight->next = NULL;   // New flight does not point to another flight

    return newFlight; // Returns the created flight
}

int isQueueEmpty(Queue *q) // Checks whether the queue is empty
{
    if (q->front == NULL) // If front is NULL, the queue is empty
    {
    	 return 1;  // Queue is empty
	}
    else
    {
    	 return 0; // Queue is not empty
	}
}
       
// Adds a flight to the rear of the queue
void enqueue(Queue *q, Flight *newFlight) 
{
    if (newFlight == NULL) // If flight is NULL, do nothing
    {
    	return;
	}
    newFlight->next = NULL;   // New flight will be the last element
    if (isQueueEmpty(q)) // If the queue is empty
    {
        q->front = newFlight; // New flight becomes front
        q->rear = newFlight;  // New flight also becomes rear
    }
    else  // If the queue is not empty
    {
        q->rear->next = newFlight; // Current rear points to the new flight
        q->rear = newFlight;       // New flight becomes the rear
    }

    q->count++;   // Increases the number of flights
}
// Adds a flight to the front of the queue
void enqueueFront(Queue *q, Flight *flight) 
{
    if (flight == NULL)  // If flight is NULL
    {
		return;
	}
    flight->next = q->front;  // Flight points to the current front
    q->front = flight;        // Flight becomes the new front

    if (q->rear == NULL)   // If the queue was empty
    {
    	q->rear = flight; // Flight becomes rear
	}
    q->count++;  // Increases the number of flights
}
// Removes a flight from the front of the queue
Flight* dequeue(Queue *q)     
{
    if (isQueueEmpty(q))// If the queue is empty
    {
        printf("Queue is empty.\n"); 
        return NULL; 
    }

    Flight *temp = q->front;  // Stores the front flight

    q->front = q->front->next; // Moves front to the next flight

    if (q->front == NULL)// If the queue becomes empty
	{
        q->rear = NULL; // Rear becomes NULL
	}
    temp->next = NULL;  //removed flight
    q->count--;     // Decreases the number of flights

    return temp; 
}
// Displays the queue
void displayQueue(Queue *q)   
{
    if (isQueueEmpty(q))// If the queue is empty
    {
        printf("Queue is empty.\n");
        return;     
    }

    Flight *temp = q->front;  // Starts from the front

    while (temp != NULL) // Traverses the queue
    {
        printf("Flight ID: %d \t ", temp->flightId);// Prints flight ID

        if (temp->type == LANDING) // Checks flight type
            printf("Type: Landing \t ");
        else
            printf("Type: Takeoff \t ");

        printf("Fuel: %d \t ", temp->fuel); 
        printf("Emergency: %d\t\n", temp->emergency);

        temp = temp->next;
    }
}
