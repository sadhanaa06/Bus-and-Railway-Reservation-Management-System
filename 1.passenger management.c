#include <stdio.h>

#define MAX_PASSENGERS 100

// Union for storing identification details
typedef union {
    char collegeID[30];
    char passportID[30];
} Identification;

// Structure for passenger details
typedef struct {
    int id;
    char name[50];
    int age;
    int idType;
    Identification identity;
} Passenger;

Passenger passengers[MAX_PASSENGERS];
int passengerCount = 0;

// Function to add passenger details
void addPassenger(void)
{
    int type;
    Passenger *p;

    if (passengerCount == MAX_PASSENGERS) {
        printf("Passenger list is full.\n");
        return;
    }

    p = &passengers[passengerCount];

    printf("\nEnter passenger name: ");
    if (scanf("%49s", p->name) != 1) {
        printf("Invalid name.\n");
        return;
    }

    printf("Enter age: ");
    if (scanf("%d", &p->age) != 1 || p->age <= 0) {
        printf("Invalid age.\n");
        return;
    }

    printf("\nChoose identification type:\n");
    printf("1. College ID\n");
    printf("2. Passport ID\n");
    printf("Enter your choice: ");

    if (scanf("%d", &type) != 1 ||
        (type != 1 && type != 2)) {
        printf("Invalid identification choice.\n");
        return;
    }

    p->idType = type;

    if (type == 1) {
        printf("Enter College ID: ");
        if (scanf("%29s", p->identity.collegeID) != 1) {
            printf("Invalid College ID.\n");
            return;
        }
    }
    else {
        printf("Enter Passport ID: ");
        if (scanf("%29s", p->identity.passportID) != 1) {
            printf("Invalid Passport ID.\n");
            return;
        }
    }

    p->id = passengerCount + 1;
    passengerCount++;

    printf("\nPassenger added successfully!\n");
    printf("Passenger ID: %d\n", p->id);
}

// Function to display passenger details
void displayPassenger(void)
{
    int i;

    if (passengerCount == 0) {
        printf("\nNo passenger details available.\n");
        return;
    }

    printf("\n----- PASSENGER DETAILS -----\n");

    for (i = 0; i < passengerCount; i++) {

        printf("\nPassenger ID : %d\n", passengers[i].id);
        printf("Name         : %s\n", passengers[i].name);
        printf("Age          : %d\n", passengers[i].age);

        if (passengers[i].idType == 1) {
            printf("College ID   : %s\n",
                   passengers[i].identity.collegeID);
        }
        else {
            printf("Passport ID  : %s\n",
                   passengers[i].identity.passportID);
        }
    }
}

// Main menu
int main(void)
{
    int choice;

    do {
        printf("\n===== PASSENGER MANAGEMENT SYSTEM =====\n");
        printf("1. Add Passenger\n");
        printf("2. Display Passenger Details\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Program will close.\n");
            return 1;
        }

        switch (choice) {

            case 1:
                addPassenger();
                break;

            case 2:
                displayPassenger();
                break;

            case 3:
                printf("\nThank you. Exiting the program.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 3);

    return 0;
}
