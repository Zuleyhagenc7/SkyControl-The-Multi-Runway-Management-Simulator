#include <stdio.h> 
#include "Runway.h"
#include "Time.h"

int main()
{
	
    Queue landingQueue; // Creates landing queue
    Queue takeoffQueue; // Creates takeoff queue
    Stack historyStack; // Creates stack for undo operations
    TreeNode *archiveRoot = NULL; // Creates BST root for completed flights

    int choice = -1;// Stores menu choice
    int id, type, fuel, emergency; // Stores flight information
    int searchId;// Stores flight ID for searching
    int rondomId = 1000;

    initQueue(&landingQueue);// Initializes landing queue
    initQueue(&takeoffQueue);// Initializes takeoff queue
    initStack(&historyStack);// Initializes stack

    while (choice != 0)// Menu continues until user enters 0        
    {
        printf("\n\tSKYCONTROL\n");
        printf("1. Add New Flight\n"); 
        printf("2. Display Queues\n");
        printf("3. Process Next Time Step\n"); // Processes runway assignment
        printf("4. Undo Last Assignment\n"); // Undoes last assignment
        printf("5. Search Completed Flight\n"); 
        printf("6. Display Completed Flights\n");
        printf("7. Display Command History\n"); // Displays stack history
        printf("8. Random Add Flight\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("\nEnter Flight ID: ");
            scanf("%d", &id);

            printf("Enter Flight Type Landing(1) - Takeoff(2): ");
            scanf("%d", &type);

            if (type != LANDING && type != TAKEOFF)
            {
                printf("Invalid flight type.\n");
            }
            else 
            {
                printf("Enter Fuel Level: ");
                scanf("%d", &fuel);

                printf("Emergency? Yes(1), No(0): ");
                scanf("%d", &emergency);

                Flight *newFlight = createFlight(id, type, fuel, emergency);

                if (newFlight != NULL)
                {
                    if (type == LANDING)
                    {
                        enqueue(&landingQueue, newFlight);
                        printf("Flight added to Landing Queue.\n");
                    }
                    else
                    {
                        enqueue(&takeoffQueue, newFlight); 
                        printf("Flight added to Takeoff Queue.\n");
                    }
                }
            }
        }
        else if (choice == 2) 
        {
            printf("\n\tLanding Queue\n");
            displayQueue(&landingQueue);

            printf("\n\tTakeoff Queue\n");
            displayQueue(&takeoffQueue);
        }
        else if (choice == 3)
        {
            processNextTimeStep(&landingQueue, &takeoffQueue, &historyStack, &archiveRoot);
        }
        else if (choice == 4)
        {
            undoLastAssignment(&landingQueue, &takeoffQueue, &historyStack, &archiveRoot);
        }
        else if (choice == 5)
        {
            printf("\nEnter FlightID to search: "); 
            scanf("%d", &searchId);

            Flight *found = searchFlight(archiveRoot, searchId);

            if (found == NULL)
            {
                printf("Flight not found in completed archive.\n");
            }
            else
            {
                printf("\nFlight found!\n");
                printf("Flight ID: %d\n", found->flightId);

                if (found->type == LANDING) 
                {
                	printf("Type: Landing\n"); 
				}
                else
                {
                	printf("Type: Takeoff\n"); 
				}
                printf("Fuel: %d\n", found->fuel); 
                printf("Emergency: %d\n", found->emergency); 
            }
        }
        else if (choice == 6) 
        {
            printf("\n\tCompleted Flights Archive \n");

            if (archiveRoot == NULL) 
            {
            	printf("No completed flights yet.\n");
			}
            else
            {
            	displayCompletedFlights(archiveRoot);
			}
        }
        else if (choice == 7)
        {
            displayStack(&historyStack);
        }
        
        else if (choice == 8)
        {
        	id = rondomId;
        	rondomId++; 
			type = (rand()%2)+1;
        	fuel = (rand() % 100) +1;
        	emergency = 0;
        	if(type == LANDING)
        	{
        		emergency = rand() % 2;
			}
			Flight *newFlight = createFlight(id, type, fuel, emergency);
			if(newFlight != NULL )
			{
				if(type == LANDING)
				{
					enqueue(&landingQueue, newFlight);
					printf("Random flight added to landing queue.\t");
				}
				else
				{
					enqueue(&takeoffQueue, newFlight);
					printf("Random flight added to landing queue.\t");
				}
				printf("Flight ID: %d\t",id);
				if(type == LANDING)
				{
					printf("Type: Landing\t");
				}
				else
				{
					printf("Type: Takeoff\t");
				}
				printf("Fuel:%d\t, Emergency:%d\n", fuel, emergency);
			}
			
        	}
		else if (choice == 0)
        {
            printf("Exit\n");
        }
        else
        {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
        	
        	
		
