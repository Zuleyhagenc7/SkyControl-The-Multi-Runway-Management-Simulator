#ifndef QUEUE_H   
#define QUEUE_H              
#include "Flight.h"      

typedef struct Queue  
{
    Flight *front;  // Points to the first flight in the queue
    Flight *rear; // Points to the last flight in the queue
    int count;      // Stores the number of flights in the queue
} Queue;     
// Initializes the queue
void initQueue(Queue *q);     
 // Creates a new flight
Flight* createFlight(int id, FlightType type, int fuel, int emergency);
// Checks whether the queue is empty
int isQueueEmpty(Queue *q);   
// Adds a flight to the rear of the queue
void enqueue(Queue *q, Flight *newFlight); 
// Adds a flight to the front of the queue for undo
void enqueueFront(Queue *q, Flight *flight); 
// Removes a flight from the front of the queue
Flight* dequeue(Queue *q);    
// Displays all flights in the queue
void displayQueue(Queue *q);  

#endif
