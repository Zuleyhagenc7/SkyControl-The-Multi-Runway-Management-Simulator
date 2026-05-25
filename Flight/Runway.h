#ifndef RUNWAY_H  
#define RUNWAY_H              
#include "Queue.h"          
#include "Stack.h"           
#include "Tree.h"             

#define CONGESTION_LIMIT 3  
// Processes one simulation step
void processNextTimeStep(Queue *landingQueue, Queue *takeoffQueue, Stack *historyStack, TreeNode **archiveRoot); 
// Undoes the last runway assignment
void undoLastAssignment(Queue *landingQueue, Queue *takeoffQueue, Stack *historyStack, TreeNode **archiveRoot); 

#endif                        
