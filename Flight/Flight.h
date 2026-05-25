#ifndef FLIGHT_H              
#define FLIGHT_H 
           
// Defines the flight type
typedef enum 
{
    LANDING = 1, // Landing flight
    TAKEOFF = 2  // Takeoff flight
} FlightType;    // Enum name

// Defines the Flight structure
typedef struct Flight
{
    int flightId;     // flight ID
    FlightType type;  // Flight type landing or takeoff
    int fuel;         // Fuel level of the flight
    int emergency;   // Emergency status: 1 for yes, 0 for no
    int waitTime;    // Waiting time of the flight

    struct Flight *next; // Pointer to the next flight in the queue
} Flight;

#endif 
