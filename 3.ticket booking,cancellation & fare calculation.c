#include <stdio.h>
#include <string.h>

#define MAX_SEATS 20
#define MAX_BOOKINGS 100

// Stores the details of each ticket
struct Ticket
{
    int ticketNumber;
    int passengerId;
    char transport[10];
    char from[40];
    char to[40];
    int seatNumber;
    float distance;
    float fare;
    int status;
};

struct Ticket tickets[MAX_BOOKINGS];

int totalBookings = 0;
int passengerCount = 1;
int seatStatus[MAX_SEATS] = {0};

// Function to calculate ticket fare
float calculateFare(char transport[], float distance)
{
    if (strcmp(transport, "Bus") == 0 ||
        strcmp(transport, "bus") == 0)
    {
        return distance * 2.0;
    }
    else if (strcmp(transport, "Rail") == 0 ||
             strcmp(transport, "rail") == 0)
    {
        return distance * 1.5;
    }
    else
    {
        return -1;
    }
}

// Function to book a ticket
void bookTicket()
{
    int passengerId, seatNumber;
    char transport[10];
    char source[40], destination[40];
    float distance, fare;
    FILE *file;

    if (totalBookings >= MAX_BOOKINGS)
    {
        printf("Booking limit reached!\n");
        return;
    }

    printf("Enter passenger ID: ");
    if (scanf("%d", &passengerId) != 1 ||
        passengerId < 1 || passengerId > passengerCount)
    {
        printf("Invalid passenger ID!\n");
        return;
    }

    printf("Enter transport (Bus/Rail): ");
    scanf("%9s", transport);

    printf("Enter starting place: ");
    scanf("%39s", source);

    printf("Enter destination: ");
    scanf("%39s", destination);

    printf("Enter distance in km: ");
    if (scanf("%f", &distance) != 1 || distance <= 0)
    {
        printf("Invalid distance!\n");
        return;
    }

    printf("Enter seat number (1-20): ");
    if (scanf("%d", &seatNumber) != 1 ||
        seatNumber < 1 || seatNumber > MAX_SEATS)
    {
        printf("Invalid seat number!\n");
        return;
    }

    if (seatStatus[seatNumber - 1] == 1)
    {
        printf("Sorry! This seat is already booked.\n");
        return;
    }

    fare = calculateFare(transport, distance);

    if (fare < 0)
    {
        printf("Invalid transport type!\n");
        return;
    }

    // Store the booking details
    tickets[totalBookings].ticketNumber = totalBookings + 1;
    tickets[totalBookings].passengerId = passengerId;

    strcpy(tickets[totalBookings].transport, transport);
    strcpy(tickets[totalBookings].from, source);
    strcpy(tickets[totalBookings].to, destination);

    tickets[totalBookings].seatNumber = seatNumber;
    tickets[totalBookings].distance = distance;
    tickets[totalBookings].fare = fare;
    tickets[totalBookings].status = 1;

    seatStatus[seatNumber - 1] = 1;

    totalBookings++;

    // Save booking details in a file
    file = fopen("bookings.txt", "a");

    if (file != NULL)
    {
        fprintf(file,
                "Ticket: %d | Passenger ID: %d | Transport: %s | From: %s | To: %s | Seat: %d | Fare: Rs. %.2f | CONFIRMED\n",
                totalBookings, passengerId, transport,
                source, destination, seatNumber, fare);

        fclose(file);
    }

    printf("\n===== BOOKING SUCCESSFUL =====\n");
    printf("Ticket Number: %d\n", totalBookings);
    printf("Seat Number: %d\n", seatNumber);
    printf("Total Fare: Rs. %.2f\n", fare);
}

// Function to cancel a booked ticket
void cancelTicket()
{
    int ticketNumber, i;
    FILE *file;

    printf("Enter ticket number to cancel: ");

    if (scanf("%d", &ticketNumber) != 1)
    {
        printf("Invalid ticket number!\n");
        return;
    }

    for (i = 0; i < totalBookings; i++)
    {
        if (tickets[i].ticketNumber == ticketNumber &&
            tickets[i].status == 1)
        {
            tickets[i].status = 0;

            // Make the seat available again
            seatStatus[tickets[i].seatNumber - 1] = 0;

            file = fopen("cancellations.txt", "a");

            if (file != NULL)
            {
                fprintf(file, "Cancelled Ticket: %d\n", ticketNumber);
                fclose(file);
            }

            printf("Ticket cancelled successfully!\n");
            return;
        }
    }

    printf("Ticket not found or already cancelled!\n");
}

// Function to calculate fare separately
void showFare()
{
    char transport[10];
    float distance, fare;

    printf("Enter transport (Bus/Rail): ");
    scanf("%9s", transport);

    printf("Enter distance in km: ");

    if (scanf("%f", &distance) != 1 || distance <= 0)
    {
        printf("Invalid distance!\n");
        return;
    }

    fare = calculateFare(transport, distance);

    if (fare < 0)
    {
        printf("Invalid transport type!\n");
    }
    else
    {
        printf("Total Fare = Rs. %.2f\n", fare);
    }
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n===== TICKET MANAGEMENT SYSTEM =====\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Calculate Fare\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                bookTicket();
                break;

            case 2:
                cancelTicket();
                break;

            case 3:
                showFare();
                break;

            case 4:
                printf("Thank you for using Ticket Management System!\n");
                break;

            default:
                printf("Please enter a valid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
