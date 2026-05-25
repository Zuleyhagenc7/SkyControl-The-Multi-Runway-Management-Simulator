#ifndef TREE_H              
#define TREE_H      
#include "Flight.h"   
// Defines a BST node
typedef struct TreeNode       
{
    Flight *flight; // Stores a completed flight
    struct TreeNode *left;// Points to the left child(less than root)
    struct TreeNode *right; // Points to the right child(grater than root)
} TreeNode;     
// Inserts a flight into the BST
TreeNode* insertCompletedFlight(TreeNode *root, Flight *flight); 
// Deletes a flight from the BST
TreeNode* deleteCompletedFlight(TreeNode *root, int flightId); 
// Searches a flight by ID
Flight* searchFlight(TreeNode *root, int flightId); 
// Displays flights in sorted order
void displayCompletedFlights(TreeNode *root); 

#endif         
