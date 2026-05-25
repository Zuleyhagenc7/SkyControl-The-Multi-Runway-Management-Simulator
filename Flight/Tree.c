#include <stdio.h>        
#include <stdlib.h>           
#include "Tree.h"        
// Creates a new tree node
TreeNode* createTreeNode(Flight *flight) 
{
    TreeNode *newNode = (TreeNode*)malloc(sizeof(TreeNode)); // Allocates memory for a tree node

    if (newNode == NULL)// Checks memory allocation
    {
        printf("Memory allocation failed.\n"); 
        return NULL;    
    }

    newNode->flight = flight; // Stores the flight
    newNode->left = NULL; // Left child is initially NULL
    newNode->right = NULL; // Right child is initially NULL

    return newNode; 
}
// Inserts a completed flight into the BST
TreeNode* insertCompletedFlight(TreeNode *root, Flight *flight) 
{
    if (root == NULL) // If the tree is empty
    {
        return createTreeNode(flight); // Creates a new root node
    }

    if (flight->flightId < root->flight->flightId) // If flight ID is smaller
    {
        root->left = insertCompletedFlight(root->left, flight); // Insert into the left subtree
    }
    else if (flight->flightId > root->flight->flightId) // If flight ID is greater
    {
        root->right = insertCompletedFlight(root->right, flight); // Insert into the right subtree
    }
    else// If the same ID already exists
    {
        printf("This Flight ID already exists in archive.\n"); 
    }

    return root;
}
// Finds the smallest node in the BST
TreeNode* findMin(TreeNode *root) 
{
    while (root != NULL && root->left != NULL) // Moves to the leftmost node
    {
        root = root->left;
    }
    return root;
}
// Deletes a flight from the BST
TreeNode* deleteCompletedFlight(TreeNode *root, int flightId) 
{
    if (root == NULL)  // If the tree is empty
    {
    	return NULL; 
	}
    if (flightId < root->flight->flightId)// If searched ID is smaller
    {
        root->left = deleteCompletedFlight(root->left, flightId);// Delete from left subtree
    }
    else if (flightId > root->flight->flightId)// If searched ID is greater
    {
        root->right = deleteCompletedFlight(root->right, flightId);// Delete from right subtree
    }
    else // If the node is found
    {
        if (root->left == NULL && root->right == NULL)//no child
        {
            free(root);// Deletes the node
            return NULL;
        }
        else if (root->left == NULL)// only right child
        {
            TreeNode *temp = root->right;// Stores the right child
            free(root); // Deletes the current node
            return temp;
        }
        else if (root->right == NULL)//only left child
        {
            TreeNode *temp = root->left;// Stores the left child
            free(root); // Deletes the current node
            return temp;
        }
        else// two children
        {
            TreeNode *temp = findMin(root->right); // Finds the smallest node on the right
            root->flight = temp->flight; // Copies flight data
            root->right = deleteCompletedFlight(root->right, temp->flight->flightId); // Deletes duplicate node
        }
    }

    return root;  
}
// Searches a flight in the BST
Flight* searchFlight(TreeNode *root, int flightId) 
{
    if (root == NULL)  // If tree is empty or flight is not found
    {
    	    return NULL;  
	}
    if (flightId == root->flight->flightId)// Equal
    {
        return root->flight;
    }
    else if (flightId < root->flight->flightId)// Small
    {
        return searchFlight(root->left, flightId);
    }
    else // Grater
    {
        return searchFlight(root->right, flightId);
    }
}
// Displays completed flights in sorted order
void displayCompletedFlights(TreeNode *root) 
{
    if (root == NULL) // If tree is empty
    {
    	  return; 
	}
    displayCompletedFlights(root->left); // Visits the left subtree first

    printf("Flight ID: %d \t ", root->flight->flightId); 

    if (root->flight->type == LANDING) 
        printf("Type: Landing \t ");
    else
        printf("Type: Takeoff \t "); 

    printf("Fuel: %d \t ", root->flight->fuel);
    printf("Emergency: %d\t\n", root->flight->emergency); 

    displayCompletedFlights(root->right); 
}
