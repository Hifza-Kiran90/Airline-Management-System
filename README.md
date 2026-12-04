# Airline Reservation System

A console-based Airline Reservation System developed in C++ that allows passengers to manage flight bookings while providing administrators with tools to manage flights and passenger records.

The project demonstrates fundamental C++ programming concepts, including structures, functions, arrays, file handling, input validation, and menu-driven programming.

## Overview

The Airline Reservation System provides two interfaces:

- **Passenger Panel:** Allows users to create accounts, log in, view available flights, book tickets, cancel bookings, and check their booking history.
- **Admin Panel:** Allows administrators to add new flights, remove existing flights, view flight records, and manage passenger information.

The system uses text files to store information, ensuring that records remain available even after the program is closed.

## Features

### Passenger Features
- Passenger registration and login
- Unique User ID validation
- View all available flights
- Book flight tickets
- Check seat availability
- Prevent duplicate bookings
- Cancel existing bookings
- Automatically update available seats
- View personal booking details

### Admin Features
- Secure admin login
- Add new flights
- Remove existing flights
- View all saved flights
- View registered passengers
- Manually save all system data
- Reload data from text files

### File Handling
The system uses two text files for permanent data storage:

| File | Description |
|---|---|
| `flights.txt` | Stores flight information and available seats. |
| `passengers.txt` | Stores passenger accounts and booking records. |

Data is automatically loaded when the application starts. Changes are saved to the respective files, and administrators can also manually save or reload all data.

## Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC / MinGW
- **IDE:** Visual Studio Code
- **Libraries:** 
  - `iostream`
  - `fstream`
  - `string`

No external libraries are required.

## Project Structure

```text
Airline-Reservation-System/
│
├── main.cpp
├── flights.txt
├── passengers.txt
└── README.md
```

The two text files are generated automatically when the application saves data.

## Default Admin Credentials

For initial access to the administrator panel:

| Field | Value |
|---|---|
| Admin ID | `admin` |
| Password | `air123` |

**Note:** These are default credentials defined in the source code.

## How to Run

### 1. Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

### 2. Open the Project Folder

```bash
cd Airline-Reservation-System
```

### 3. Compile the Program

```bash
g++ main.cpp -o airline
```

### 4. Run the Application

**Windows:**

```bash
airline.exe
```

**Linux / macOS:**

```bash
./airline
```

## Application Workflow

1. Launch the application.
2. Select Passenger or Admin.
3. Log in or register as a passenger.
4. Administrators can add and manage flights.
5. Passengers can view available flights and make bookings.
6. Booking and cancellation operations automatically update seat availability.
7. System records are stored in text files for future use.

## Concepts Demonstrated

This project applies several fundamental C++ concepts:

- Structures (`struct`)
- Functions and modular programming
- Fixed-size arrays
- Loops and conditional statements
- String manipulation
- File input/output (`ifstream`, `ofstream`)
- Input validation
- Searching and record management
- Menu-driven programming

## Future Improvements

Possible enhancements for future versions include:

- Password encryption
- Ticket generation and printing
- Flight search and filtering
- Seat selection
- Booking reference numbers
- Graphical user interface
- Database integration

## Author

Developed as a C++ programming project to demonstrate practical implementation of fundamental programming concepts and file management.

---

**Airline Reservation System**  
*Efficient Flight Management and Passenger Booking Through C++.*
