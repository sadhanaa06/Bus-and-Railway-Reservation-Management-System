# Bus and Railway Reservation Management System

## Project Description
The **Bus and Railway Reservation Management System** is a menu-driven C application for managing passenger details and reservations. It allows users to register passengers, check seat availability, book and cancel tickets, calculate fares, and view reservation reports.

## Main Features
- Passenger registration and passenger-detail display
- Bus and railway transport selection
- Seat availability checking
- Ticket booking and cancellation
- Fare calculation based on transport type and distance
- Reservation report generation
- Booking and cancellation records stored in text files

## C Concepts Used
Arrays, functions, pointers, structures, unions, file handling, and storage classes (`auto`, `register`, `static`, and `extern`).

## Team Members and Responsibilities

| Team Member | Module |
|---|---|
| **Sadhanaa S** | Passenger Management |
| **Megasri S** | Seat Management |
| **Dhanusri S** | Ticket Booking, Cancellation and Fare Calculation |
| **Pavithra L** | Report Generation and Main Menu |

## Project Files
- `Full_Bus_Railway_Reservation.c` – Complete integrated program
- `Member_1_Passenger_Management.c` – Passenger module
- `Member_2_Seat_Management.c` – Seat module
- `Member_3_Reservation_Management.c` – Booking and cancellation module
- `Member_4_Fare_Report.c` – Fare and report module

## How to Compile and Run

Compile the complete integrated program using GCC:

```bash
gcc Full_Bus_Railway_Reservation.c -o reservation
```

Run on Windows:

```bash
reservation.exe
```

Run on Linux/macOS:

```bash
./reservation
```

**Note:** Compile only `Full_Bus_Railway_Reservation.c` for the integrated application. The four member files are separate module files. The current program uses sample fare rates and stores passenger and seat information only during the running session; booking and cancellation logs are saved in text files.

## Conclusion
This project demonstrates the practical use of C programming concepts to manage bus and railway reservations through a simple menu-driven application. It also provides team members with experience in modular programming and teamwork.
