#include <stdio.h>          
#include "Runway.h" 

// Checks if there is an emergency landing
int hasEmergencyLanding(Queue *landingQueue) 
{
    Flight *temp = landingQueue->front; // Starts from the front of landing queue
    while (temp != NULL)// Traverses the landing queue
    {
        if (temp->emergency == 1) // If an emergency flight is found
        {
        	return 1;
		}
        temp = temp->next; // Moves to the next flight     
    }
    return 0;                 
}
// Checks congestion status
int isCongestion(Queue *landingQueue, Queue *takeoffQueue) 
{
    int total = landingQueue->count + takeoffQueue->count; // Calculates total waiting flights
    if (total >= CONGESTION_LIMIT) // If total reaches the limit
    {
    	return 1;      
	}
    else
    {
        return 0;
	}
}

// Decreases fuel and increases waiting time
void decreaseFuelAndWaitTime(Queue *landingQueue)
{
    Flight *temp = landingQueue->front; // Starts from the front of landing queue

    while (temp != NULL) // Traverses all landing flights
    {
        temp->fuel = temp->fuel - 5; // Fuel decreases in each time step
        temp->waitTime = temp->waitTime + 1; // Waiting time increases

        if (temp->fuel <= 10) // If fuel is low
        {
            temp->emergency = 1; // Flight becomes emergency
        }

        temp = temp->next; // Moves to the next flight
    }
}

// Removes the highest priority landing flight
Flight* removePriorityLanding(Queue *landingQueue) 
{
    if (isQueueEmpty(landingQueue)) // If landing queue is empty
    {
    	return NULL;
	}
    Flight *temp = landingQueue->front; // Used to traverse the queue
    Flight *best = landingQueue->front; // Stores the best priority flight
    Flight *prev = NULL;// Stores previous node of temp
    Flight *bestPrev = NULL;// Stores previous node of best

    while (temp != NULL)// Traverses all landing flights
    {
        if (temp->emergency > best->emergency) // Emergency flight has higher priority
        {
            best = temp;// Updates best flight
            bestPrev = prev;// Updates previous node of best
        }
        else if (temp->emergency == best->emergency && temp->fuel < best->fuel) // Lower fuel has higher priority
        {
            best = temp;// Updates best flight
            bestPrev = prev;// Updates previous node of best
        }
        prev = temp;// Updates previous node
        temp = temp->next;// Moves to the next flight
    }

    if (bestPrev == NULL) // If best flight is at the front
    {
        landingQueue->front = best->next; // Moves front to the next flight
    }
    else// If best flight is in the middle or at the end
    {
        bestPrev->next = best->next; // Removes best flight from the queue
    }

    if (best == landingQueue->rear)// If best flight is the rear
    {
        landingQueue->rear = bestPrev; // Updates rear
    }
    best->next = NULL;  // Disconnects the selected flight
    landingQueue->count--;// Decreases flight count

    return best;
}
// Completes runway assignment
void completeRunwayProcess(Flight *flight, int runwayNumber, Stack *historyStack,TreeNode **archiveRoot) 
{
    if (flight == NULL) // If there is no flight
    {
		return; 
	}
    printf("\nRunway %d assigned to Flight ID: %d\n", runwayNumber, flight->flightId);  // Prints runway assignment
    if (flight->type == LANDING) // If the flight is landing
    {
    	printf("Operation: Landing completed.\n");
	}
    else
    {
    	printf("Operation: Takeoff completed.\n");
	}
    push(historyStack, flight, runwayNumber); // Saves assignment into stack

    *archiveRoot = insertCompletedFlight(*archiveRoot, flight); // Adds completed flight to BST
}
// Selects a flight in congestion mode
Flight* getFlexibleFlight(Queue *landingQueue, Queue *takeoffQueue) 
{
    if (landingQueue->count >= takeoffQueue->count && !isQueueEmpty(landingQueue)) // If landing queue is longer
    {
        return removePriorityLanding(landingQueue);
    }
    else if (!isQueueEmpty(takeoffQueue)) // If takeoff queue is not empty
    {
        return dequeue(takeoffQueue);
    }
    else // If takeoff queue is empty
    {
        return removePriorityLanding(landingQueue); // Selects landing flight
    }
}
// Processes one time step
void processNextTimeStep(Queue *landingQueue, Queue *takeoffQueue,Stack *historyStack, TreeNode **archiveRoot) 
{
    Flight *flight1 = NULL;  // Runway 1
    Flight *flight2 = NULL;  // Runway 2

    printf("\n\t NEXT TIME STEP\n");
    
    decreaseFuelAndWaitTime(landingQueue); // Bonus: decreases fuel before assignment


    if (hasEmergencyLanding(landingQueue)) // If emergency landing exists
    {
        printf("EMERGENCY MODE\n");

        flight1 = removePriorityLanding(landingQueue); // Runway 1 handles emergency or priority landing
        flight2 = dequeue(takeoffQueue); // Runway 2 handles takeoff
    }
    else if (isCongestion(landingQueue, takeoffQueue)) // If congestion exists
    {
        printf("CONGESTION MODE\n");

        flight1 = getFlexibleFlight(landingQueue, takeoffQueue); // Runway 1 flexible operation
        flight2 = getFlexibleFlight(landingQueue, takeoffQueue); // Runway 2 flexible operation
    }
    else // Normal operation mode
    {
        printf("STANDARD MODE\n");

        flight1 = removePriorityLanding(landingQueue); // Runway 1 -> landing
        flight2 = dequeue(takeoffQueue); // Runway 2 -> takeoff
    }

    completeRunwayProcess(flight1, 1, historyStack, archiveRoot); // Completes Runway 1 operation
    completeRunwayProcess(flight2, 2, historyStack, archiveRoot); // Completes Runway 2 operation
}
// Undoes the last assignment
void undoLastAssignment(Queue *landingQueue, Queue *takeoffQueue, Stack *historyStack, TreeNode **archiveRoot) 
{
    int runwayNumber;// Stores previous runway number
    Flight *flight = pop(historyStack, &runwayNumber); // Removes last assignment from stack

    if (flight == NULL)// If there is nothing to undo
    {
    	return; 
	}
    *archiveRoot = deleteCompletedFlight(*archiveRoot, flight->flightId); // Removes flight from BST

    if (flight->type == LANDING) // If flight is landing
    {
        enqueueFront(landingQueue, flight); // Returns flight to landing queue
        printf("\nUndo completed.\n"); 
        printf("Flight ID %d returned to Landing Queue.\n", flight->flightId); 
    }
    else// If flight is takeoff
    {
        enqueueFront(takeoffQueue, flight); // Returns flight to takeoff queue
        printf("\nUndo completed.\n");
        printf("Flight ID %d returned to Takeoff Queue.\n", flight->flightId);
    }

    printf("Previous assignment was Runway %d.\n", runwayNumber);
}
