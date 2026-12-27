
#include <stdio.h>
#include <string.h>

#define MAX_PASSENGERS 100
#define MAX_SEATS 20
#define MAX_RESERVATIONS 100

/* Passenger details */

typedef union
{
    char collegeID[30];
    char passportID[30];
} Identification;

typedef struct
{
    int id;
    char name[50];
    int age;
    int idType;
    Identification identity;
} Passenger;

Passenger passengers[MAX_PASSENGERS];
int passengerCount = 0;

/* Register a new passenger */

void addPassenger()
{
    Passenger *p;
    int type;

    if (passengerCount >= MAX_PASSENGERS)
    {
        printf("\nPassenger limit reached!\n");
        return;
    }

    p = &passengers[passengerCount];

    printf("\nEnter passenger name: ");
    if (scanf("%49s", p->name) != 1)
        return;

    printf("Enter age: ");
    if (scanf("%d", &p->age) != 1 || p->age <= 0)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("\nSelect ID type:\n");
    printf("1. College ID\n");
    printf("2. Passport ID\n");
    printf("Enter choice: ");

    if (scanf("%d", &type) != 1 || (type != 1 && type != 2))
    {
        printf("Invalid choice!\n");
        return;
    }

    if (type == 1)
    {
        printf("Enter College ID: ");
        if (scanf("%29s", p->identity.collegeID) != 1)
            return;
    }
    else
    {
        printf("Enter Passport ID: ");
        if (scanf("%29s", p->identity.passportID) != 1)
            return;
    }

    p->id = passengerCount + 1;
    p->idType = type;

    passengerCount++;

    printf("\nPassenger registered successfully!\n");
    printf("Your Passenger ID is: %d\n", p->id);
}

/* Display passenger information */

void displayPassenger()
{
    int i;

    if (passengerCount == 0)
    {
        printf("\nNo passengers registered yet.\n");
        return;
    }

    printf("\n------ PASSENGER DETAILS ------\n");

    for (i = 0; i < passengerCount; i++)
    {
        printf("\nPassenger ID : %d\n", passengers[i].id);
        printf("Name         : %s\n", passengers[i].name);
        printf("Age          : %d\n", passengers[i].age);

        if (passengers[i].idType == 1)
            printf("College ID   : %s\n",
                   passengers[i].identity.collegeID);
        else
            printf("Passport ID  : %s\n",
                   passengers[i].identity.passportID);
    }
}

/* Seat management */

typedef struct
{
    int number;
    int booked;
} Seat;

Seat seats[MAX_SEATS];

void initializeSeats()
{
    int i;

    for (i = 0; i < MAX_SEATS; i++)
    {
        seats[i].number = i + 1;
        seats[i].booked = 0;
    }
}

void displaySeats()
{
    int i;

    printf("\n------ SEAT DETAILS ------\n");

    for (i = 0; i < MAX_SEATS; i++)
    {
        printf("Seat %02d : %s\n",
               seats[i].number,
               seats[i].booked ? "Booked" : "Available");
    }
}

int checkAvailability(int seatNo)
{
    if (seatNo < 1 || seatNo > MAX_SEATS)
        return 0;

    return seats[seatNo - 1].booked == 0;
}

/* Ticket and reservation details */

typedef struct
{
    int ticketNo;
    int passengerId;
    char transport[10];
    char source[40];
    char destination[40];
    int seatNo;
    float distance;
    float fare;
    int active;
} Reservation;

Reservation reservations[MAX_RESERVATIONS];

int reservationCount = 0;
int bookingCount = 0;

/* Calculate ticket fare */

float calculateFare(char transport[], float distance)
{
    if (strcmp(transport, "Bus") == 0 ||
        strcmp(transport, "bus") == 0)
    {
        return distance * 2.0f;
    }
    else if (strcmp(transport, "Rail") == 0 ||
             strcmp(transport, "rail") == 0)
    {
        return distance * 1.5f;
    }

    return -1;
}

/* Book a ticket */

void bookTicket()
{
    int passengerId, seatNo;
    char transport[10];
    char source[40], destination[40];
    float distance, fare;

    FILE *fp;
    Reservation *r;

    if (passengerCount == 0)
    {
        printf("\nPlease register a passenger first.\n");
        return;
    }

    if (reservationCount >= MAX_RESERVATIONS)
    {
        printf("\nReservation limit reached!\n");
        return;
    }

    printf("\nEnter Passenger ID: ");
    if (scanf("%d", &passengerId) != 1 ||
        passengerId < 1 || passengerId > passengerCount)
    {
        printf("Invalid Passenger ID!\n");
        return;
    }

    printf("Enter Transport (Bus/Rail): ");
    if (scanf("%9s", transport) != 1)
        return;

    fare = calculateFare(transport, 1);

    if (fare < 0)
    {
        printf("Invalid transport type!\n");
        return;
    }

    printf("Enter Source: ");
    if (scanf("%39s", source) != 1)
        return;

    printf("Enter Destination: ");
    if (scanf("%39s", destination) != 1)
        return;

    printf("Enter Distance in km: ");
    if (scanf("%f", &distance) != 1 || distance <= 0)
    {
        printf("Invalid distance!\n");
        return;
    }

    printf("Enter Seat Number (1-20): ");
    if (scanf("%d", &seatNo) != 1 ||
        seatNo < 1 || seatNo > MAX_SEATS)
    {
        printf("Invalid seat number!\n");
        return;
    }

    if (!checkAvailability(seatNo))
    {
        printf("Sorry, this seat is already booked.\n");
        return;
    }

    fare = calculateFare(transport, distance);

    r = &reservations[reservationCount];

    bookingCount++;

    r->ticketNo = bookingCount;
    r->passengerId = passengerId;
    strcpy(r->transport, transport);
    strcpy(r->source, source);
    strcpy(r->destination, destination);
    r->seatNo = seatNo;
    r->distance = distance;
    r->fare = fare;
    r->active = 1;

    seats[seatNo - 1].booked = 1;

    reservationCount++;

    /* Save booking details in a file */

    fp = fopen("bookings.txt", "a");

    if (fp != NULL)
    {
        fprintf(fp,
                "Ticket: %d | Passenger ID: %d | Transport: %s | From: %s | To: %s | Seat: %d | Fare: Rs. %.2f | CONFIRMED\n",
                bookingCount, passengerId, transport,
                source, destination, seatNo, fare);

        fclose(fp);
    }
    else
    {
        printf("Unable to save booking details.\n");
    }

    printf("\n========== TICKET BOOKED ==========\n");
    printf("Ticket Number : %d\n", bookingCount);
    printf("Passenger ID  : %d\n", passengerId);
    printf("Transport     : %s\n", transport);
    printf("Seat Number   : %d\n", seatNo);
    printf("Total Fare    : Rs. %.2f\n", fare);
    printf("===================================\n");
}

/* Cancel an existing ticket */

void cancelTicket()
{
    int ticketNo, i;
    FILE *fp;

    printf("\nEnter Ticket Number: ");

    if (scanf("%d", &ticketNo) != 1)
    {
        printf("Invalid ticket number!\n");
        return;
    }

    for (i = 0; i < reservationCount; i++)
    {
        if (reservations[i].ticketNo == ticketNo &&
            reservations[i].active == 1)
        {
            reservations[i].active = 0;

            seats[reservations[i].seatNo - 1].booked = 0;

            fp = fopen("cancellations.txt", "a");

            if (fp != NULL)
            {
                fprintf(fp, "Cancelled Ticket: %d\n", ticketNo);
                fclose(fp);
            }

            printf("\nTicket cancelled successfully!\n");
            return;
        }
    }

    printf("\nTicket not found or already cancelled.\n");
}

/* Generate reservation report */

void generateReport()
{
    int i;
    int activeBookings = 0;
    int cancelledBookings = 0;

    printf("\n====================================\n");
    printf("       RESERVATION REPORT\n");
    printf("====================================\n");

    printf("Total Bookings Made : %d\n", bookingCount);

    for (i = 0; i < reservationCount; i++)
    {
        if (reservations[i].active == 1)
            activeBookings++;
        else
            cancelledBookings++;
    }

    printf("Confirmed Bookings  : %d\n", activeBookings);
    printf("Cancelled Bookings  : %d\n", cancelledBookings);

    printf("------------------------------------\n");

    if (activeBookings == 0)
    {
        printf("No active reservations available.\n");
    }
    else
    {
        for (i = 0; i < reservationCount; i++)
        {
            if (reservations[i].active == 1)
            {
                int p = reservations[i].passengerId - 1;

                printf("\nTicket Number : %d\n",
                       reservations[i].ticketNo);

                printf("Passenger Name: %s\n",
                       passengers[p].name);

                printf("Transport     : %s\n",
                       reservations[i].transport);

                printf("Source        : %s\n",
                       reservations[i].source);

                printf("Destination   : %s\n",
                       reservations[i].destination);

                printf("Seat Number   : %d\n",
                       reservations[i].seatNo);

                printf("Distance      : %.2f km\n",
                       reservations[i].distance);

                printf("Total Fare    : Rs. %.2f\n",
                       reservations[i].fare);

                printf("------------------------------------\n");
            }
        }
    }

    printf("\n========== END OF REPORT ==========\n");
}

/* Main menu */

int main()
{
    int choice;
    char transport[10];
    float distance, fare;

    initializeSeats();

    do
    {
        printf("\n====================================\n");
        printf("   BUS AND RAILWAY RESERVATION SYSTEM\n");
        printf("====================================\n");

        printf("1. Register Passenger\n");
        printf("2. Display Available Seats\n");
        printf("3. Book Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. Calculate Fare\n");
        printf("6. Display Passenger Details\n");
        printf("7. Generate Reservation Report\n");
        printf("8. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Program closing.\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                addPassenger();
                break;

            case 2:
                displaySeats();
                break;

            case 3:
                bookTicket();
                break;

            case 4:
                cancelTicket();
                break;

            case 5:
                printf("\nEnter Transport (Bus/Rail): ");

                if (scanf("%9s", transport) != 1)
                    break;

                printf("Enter Distance in km: ");

                if (scanf("%f", &distance) != 1 ||
                    distance <= 0)
                {
                    printf("Invalid distance!\n");
                    break;
                }

                fare = calculateFare(transport, distance);

                if (fare < 0)
                    printf("Invalid transport type!\n");
                else
                    printf("Total Fare = Rs. %.2f\n", fare);

                break;

            case 6:
                displayPassenger();
                break;

            case 7:
                generateReport();
                break;

            case 8:
                printf("\nThank you for using our system!\n");
                printf("Have a safe journey!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}

