
#include <stdio.h>

#define MAX_SEATS 20

struct Seat
{
    int seatNo;
    int booked;
};

struct Seat seats[MAX_SEATS];

// Function to initialize all seats
void initializeSeats()
{
    int i;

    for(i = 0; i < MAX_SEATS; i++)
    {
        seats[i].seatNo = i + 1;
        seats[i].booked = 0;
    }

    printf("All seats are initialized successfully!\n");
}

// Function to display seat details
void displaySeats()
{
    int i;

    printf("\n------ SEAT DETAILS ------\n");

    for(i = 0; i < MAX_SEATS; i++)
    {
        printf("Seat %d : ", seats[i].seatNo);

        if(seats[i].booked == 0)
        {
            printf("Available\n");
        }
        else
        {
            printf("Booked\n");
        }
    }
}

// Function to check seat availability
int checkAvailability(int seatNo)
{
    if(seatNo < 1 || seatNo > MAX_SEATS)
    {
        return 0;
    }

    if(seats[seatNo - 1].booked == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

// Main function
int main()
{
    int choice, seatNo;

    initializeSeats();

    do
    {
        printf("\n===== SEAT MANAGEMENT SYSTEM =====\n");
        printf("1. Display Seats\n");
        printf("2. Check Seat Availability\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                displaySeats();
                break;

            case 2:
                printf("Enter seat number (1-20): ");
                scanf("%d", &seatNo);

                if(checkAvailability(seatNo) == 1)
                {
                    printf("Seat %d is Available.\n", seatNo);
                }
                else
                {
                    printf("Invalid or already booked seat.\n");
                }
                break;

            case 3:
                printf("Exiting Seat Management System.\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 3);

    return 0;
}

