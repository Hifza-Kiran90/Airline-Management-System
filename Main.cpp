#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_FLIGHTS = 100;
const int MAX_PASSENGERS = 100;
const int MAX_BOOKINGS = 100;
const int INPUT_LIMIT = 10000;

struct Flight
{
    int flightNumber;
    string source;
    string destination;
    string flightDate;
    string departureTime;
    string arrivalTime;
    int seatsAvailable;
    double fare;
};

struct Passenger
{
    string name;
    string userId;
    string password;
    int bookedFlights[MAX_BOOKINGS];
    string bookedDates[MAX_BOOKINGS];
    int bookedCount;
};

struct Admin
{
    string userId;
    string password;
};

Flight flights[MAX_FLIGHTS];
Passenger passengers[MAX_PASSENGERS];

int totalFlights = 0;
int totalPassengers = 0;

Admin adminAccount = {"admin", "air123"};

// ---------- INPUT HELPERS ----------

void clearInputLine()
{
    cin.clear();
    cin.ignore(INPUT_LIMIT, '\n');
}

int readInt(const string& prompt)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            clearInputLine();
            return value;
        }

        cout << "Invalid input. Please enter a whole number.\n";
        clearInputLine();
    }
}

double readDouble(const string& prompt)
{
    double value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            clearInputLine();

            if (value >= 0)
                return value;
        }
        else
        {
            clearInputLine();
        }

        cout << "Invalid input. Please enter a valid non-negative amount.\n";
    }
}

string readText(const string& prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        getline(cin >> ws, value);

        if (!value.empty())
            return value;

        cout << "This field cannot be empty.\n";
    }
}

int stringToInt(const string& text)
{
    int value = 0;
    int sign = 1;
    int start = 0;

    if (text.empty())
        return -1;

    if (text[0] == '-')
    {
        sign = -1;
        start = 1;
    }

    if (start == (int)text.length())
        return -1;

    for (int i = start; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return -1;

        value = value * 10 + (text[i] - '0');
    }

    return value * sign;
}

double stringToDouble(const string& text)
{
    double value = 0;
    double decimalPlace = 0.1;
    bool decimalFound = false;
    bool digitFound = false;
    int sign = 1;

    if (text.empty())
        return -1;

    int i = 0;

    if (text[0] == '-')
    {
        sign = -1;
        i = 1;
    }

    for (; i < (int)text.length(); i++)
    {
        if (text[i] == '.' && !decimalFound)
        {
            decimalFound = true;
        }
        else if (text[i] >= '0' && text[i] <= '9')
        {
            digitFound = true;

            if (!decimalFound)
                value = value * 10 + (text[i] - '0');
            else
            {
                value += (text[i] - '0') * decimalPlace;
                decimalPlace *= 0.1;
            }
        }
        else
        {
            return -1;
        }
    }

    if (!digitFound)
        return -1;

    return value * sign;
}

// ---------- FILE HANDLING ----------

void savePassengers()
{
    ofstream file("passengers.txt");

    if (!file)
    {
        cout << "Error: Could not save passenger data.\n";
        return;
    }

    for (int i = 0; i < totalPassengers; i++)
    {
        file << passengers[i].name << '\n';
        file << passengers[i].userId << '\n';
        file << passengers[i].password << '\n';
        file << passengers[i].bookedCount << '\n';

        for (int j = 0; j < passengers[i].bookedCount; j++)
        {
            file << passengers[i].bookedFlights[j] << '\n';
            file << passengers[i].bookedDates[j] << '\n';
        }
    }
}

void loadPassengers()
{
    ifstream file("passengers.txt");

    if (!file)
        return;

    totalPassengers = 0;

    while (totalPassengers < MAX_PASSENGERS)
    {
        Passenger p = {};
        string line;
        int count;

        if (!getline(file, p.name))
            break;

        if (!getline(file, p.userId) ||
            !getline(file, p.password) ||
            !getline(file, line))
            break;

        count = stringToInt(line);

        if (count < 0 || count > MAX_BOOKINGS)
            break;

        p.bookedCount = 0;
        bool validRecord = true;

        for (int j = 0; j < count; j++)
        {
            int flightNumber;

            if (!getline(file, line))
            {
                validRecord = false;
                break;
            }

            flightNumber = stringToInt(line);

            if (flightNumber < 0 || !getline(file, line))
            {
                validRecord = false;
                break;
            }

            p.bookedFlights[p.bookedCount] = flightNumber;
            p.bookedDates[p.bookedCount] = line;
            p.bookedCount++;
        }

        if (!validRecord)
            break;

        passengers[totalPassengers] = p;
        totalPassengers++;
    }
}

void saveFlights()
{
    ofstream file("flights.txt");

    if (!file)
    {
        cout << "Error: Could not save flight data.\n";
        return;
    }

    for (int i = 0; i < totalFlights; i++)
    {
        file << flights[i].flightNumber << '\n';
        file << flights[i].source << '\n';
        file << flights[i].destination << '\n';
        file << flights[i].flightDate << '\n';
        file << flights[i].departureTime << '\n';
        file << flights[i].arrivalTime << '\n';
        file << flights[i].seatsAvailable << '\n';
        file << flights[i].fare << '\n';
    }
}

void loadFlights()
{
    ifstream file("flights.txt");

    if (!file)
        return;

    totalFlights = 0;

    while (totalFlights < MAX_FLIGHTS)
    {
        Flight f;
        string line;

        if (!getline(file, line))
            break;

        f.flightNumber = stringToInt(line);

        if (f.flightNumber < 0 ||
            !getline(file, f.source) ||
            !getline(file, f.destination) ||
            !getline(file, f.flightDate) ||
            !getline(file, f.departureTime) ||
            !getline(file, f.arrivalTime) ||
            !getline(file, line))
            break;

        f.seatsAvailable = stringToInt(line);

        if (f.seatsAvailable < 0 || !getline(file, line))
            break;

        f.fare = stringToDouble(line);

        if (f.fare < 0)
            break;

        flights[totalFlights] = f;
        totalFlights++;
    }
}


// ---------- COMPLETE DATA MANAGEMENT ----------

void saveAllData()
{
    saveFlights();
    savePassengers();
    cout << "\nAll flight and passenger data has been saved successfully.\n";
}

void loadAllData()
{
    loadFlights();
    loadPassengers();
    cout << "\nData has been loaded from flights.txt and passengers.txt.\n";
}

// ---------- SEARCH HELPERS ----------

int findFlightIndex(int flightNumber)
{
    for (int i = 0; i < totalFlights; i++)
    {
        if (flights[i].flightNumber == flightNumber)
            return i;
    }

    return -1;
}

int findPassengerIndex(const string& userId)
{
    for (int i = 0; i < totalPassengers; i++)
    {
        if (passengers[i].userId == userId)
            return i;
    }

    return -1;
}

bool passengerHasFlight(int passengerIndex, int flightNumber)
{
    for (int i = 0; i < passengers[passengerIndex].bookedCount; i++)
    {
        if (passengers[passengerIndex].bookedFlights[i] == flightNumber)
            return true;
    }

    return false;
}

// ---------- FLIGHT DISPLAY ----------

void listAllFlights()
{
    if (totalFlights == 0)
    {
        cout << "\nNo flights are available right now.\n";
        return;
    }

    cout << "\n==================== AVAILABLE FLIGHTS ====================\n";

    for (int i = 0; i < totalFlights; i++)
    {
        cout << "\nFlight Number: " << flights[i].flightNumber
             << "\nRoute: " << flights[i].source << " -> " << flights[i].destination
             << "\nDate: " << flights[i].flightDate
             << "\nTime: " << flights[i].departureTime << " - " << flights[i].arrivalTime
             << "\nAvailable Seats: " << flights[i].seatsAvailable
             << "\nFare: $" << flights[i].fare << '\n';
        cout << "------------------------------------------------------------\n";
    }
}

// ---------- PASSENGER ACCOUNT ----------

void passengerSignup()
{
    if (totalPassengers >= MAX_PASSENGERS)
    {
        cout << "\nPassenger limit reached. Signup is currently unavailable.\n";
        return;
    }

    Passenger p = {};

    cout << "\n==================== PASSENGER SIGNUP ====================\n";
    p.name = readText("Enter your full name: ");
    p.userId = readText("Create a user ID: ");

    if (findPassengerIndex(p.userId) != -1)
    {
        cout << "This user ID is already registered. Please try another one.\n";
        return;
    }

    p.password = readText("Create a password: ");
    p.bookedCount = 0;

    passengers[totalPassengers] = p;
    totalPassengers++;

    savePassengers();

    cout << "\nSignup successful. You can now log in.\n";
}

int passengerLogin()
{
    string userId = readText("User ID: ");
    string password = readText("Password: ");

    for (int i = 0; i < totalPassengers; i++)
    {
        if (passengers[i].userId == userId &&
            passengers[i].password == password)
            return i;
    }

    return -1;
}

// ---------- BOOKING MANAGEMENT ----------

void bookFlight(int passengerIndex)
{
    if (totalFlights == 0)
    {
        cout << "\nNo flights are available for booking.\n";
        return;
    }

    if (passengers[passengerIndex].bookedCount >= MAX_BOOKINGS)
    {
        cout << "\nYou have reached your booking limit.\n";
        return;
    }

    listAllFlights();

    int flightNumber = readInt("\nEnter the flight number you want to book: ");
    int flightIndex = findFlightIndex(flightNumber);

    if (flightIndex == -1)
    {
        cout << "Flight not found.\n";
        return;
    }

    if (flights[flightIndex].seatsAvailable <= 0)
    {
        cout << "Sorry, no seats are available on this flight.\n";
        return;
    }

    if (passengerHasFlight(passengerIndex, flightNumber))
    {
        cout << "You have already booked this flight.\n";
        return;
    }

    string date = readText("Confirm the flight date shown above: ");

    if (date != flights[flightIndex].flightDate)
    {
        cout << "The entered date does not match the selected flight.\n";
        return;
    }

    int bookingIndex = passengers[passengerIndex].bookedCount;

    passengers[passengerIndex].bookedFlights[bookingIndex] = flightNumber;
    passengers[passengerIndex].bookedDates[bookingIndex] = date;
    passengers[passengerIndex].bookedCount++;

    flights[flightIndex].seatsAvailable--;

    saveFlights();
    savePassengers();

    cout << "\nFlight booked successfully.\n";
}

void cancelBooking(int passengerIndex)
{
    Passenger& p = passengers[passengerIndex];

    if (p.bookedCount == 0)
    {
        cout << "\nYou have no bookings to cancel.\n";
        return;
    }

    cout << "\n==================== YOUR BOOKINGS ====================\n";

    for (int i = 0; i < p.bookedCount; i++)
    {
        cout << i + 1 << ". Flight " << p.bookedFlights[i]
             << " | Date: " << p.bookedDates[i] << '\n';
    }

    int choice = readInt("Enter the booking number to cancel: ");

    if (choice < 1 || choice > p.bookedCount)
    {
        cout << "Invalid booking selection.\n";
        return;
    }

    int index = choice - 1;
    int flightIndex = findFlightIndex(p.bookedFlights[index]);

    if (flightIndex != -1)
        flights[flightIndex].seatsAvailable++;

    for (int i = index; i < p.bookedCount - 1; i++)
    {
        p.bookedFlights[i] = p.bookedFlights[i + 1];
        p.bookedDates[i] = p.bookedDates[i + 1];
    }

    p.bookedCount--;

    saveFlights();
    savePassengers();

    cout << "\nBooking cancelled successfully.\n";
}

void displayBookingInfo(int passengerIndex)
{
    Passenger& p = passengers[passengerIndex];

    if (p.bookedCount == 0)
    {
        cout << "\nYou have not booked any flights yet.\n";
        return;
    }

    cout << "\n==================== MY BOOKINGS ====================\n";

    for (int i = 0; i < p.bookedCount; i++)
    {
        int flightIndex = findFlightIndex(p.bookedFlights[i]);

        if (flightIndex == -1)
        {
            cout << "\nFlight " << p.bookedFlights[i]
                 << " is no longer listed in the system.\n";
            continue;
        }

        cout << "\nFlight Number: " << flights[flightIndex].flightNumber
             << "\nFrom: " << flights[flightIndex].source
             << "\nTo: " << flights[flightIndex].destination
             << "\nDate: " << p.bookedDates[i]
             << "\nTime: " << flights[flightIndex].departureTime
             << " - " << flights[flightIndex].arrivalTime
             << "\nFare: $" << flights[flightIndex].fare << '\n';
        cout << "------------------------------------------------------\n";
    }
}

// ---------- ADMIN ----------

bool loginAdmin()
{
    cout << "\n==================== ADMIN LOGIN ====================\n";

    string userId = readText("Admin ID: ");
    string password = readText("Admin password: ");

    return userId == adminAccount.userId &&
           password == adminAccount.password;
}

void addFlight()
{
    if (totalFlights >= MAX_FLIGHTS)
    {
        cout << "\nFlight list is full. No more flights can be added.\n";
        return;
    }

    Flight f;

    cout << "\n==================== ADD NEW FLIGHT ====================\n";

    f.flightNumber = readInt("Flight number: ");

    if (f.flightNumber < 0 || findFlightIndex(f.flightNumber) != -1)
    {
        cout << "Invalid or already existing flight number.\n";
        return;
    }

    f.source = readText("Departure location: ");
    f.destination = readText("Destination: ");
    f.flightDate = readText("Flight date (DD-MM-YYYY): ");
    f.departureTime = readText("Departure time: ");
    f.arrivalTime = readText("Arrival time: ");

    f.seatsAvailable = readInt("Number of available seats: ");

    if (f.seatsAvailable < 0)
    {
        cout << "Seats cannot be negative. Flight was not added.\n";
        return;
    }

    f.fare = readDouble("Ticket fare: ");

    flights[totalFlights] = f;
    totalFlights++;

    saveFlights();

    cout << "\nNew flight added successfully.\n";
}

void removeFlight()
{
    if (totalFlights == 0)
    {
        cout << "\nThere are no flights to remove.\n";
        return;
    }

    int flightNumber = readInt("Enter the flight number to remove: ");
    int index = findFlightIndex(flightNumber);

    if (index == -1)
    {
        cout << "Flight not found. Nothing was removed.\n";
        return;
    }

    // Remove this flight from every passenger's booking list.
    for (int p = 0; p < totalPassengers; p++)
    {
        int j = 0;

        while (j < passengers[p].bookedCount)
        {
            if (passengers[p].bookedFlights[j] == flightNumber)
            {
                for (int k = j; k < passengers[p].bookedCount - 1; k++)
                {
                    passengers[p].bookedFlights[k] =
                        passengers[p].bookedFlights[k + 1];

                    passengers[p].bookedDates[k] =
                        passengers[p].bookedDates[k + 1];
                }

                passengers[p].bookedCount--;
            }
            else
            {
                j++;
            }
        }
    }

    for (int i = index; i < totalFlights - 1; i++)
        flights[i] = flights[i + 1];

    totalFlights--;

    saveFlights();
    savePassengers();

    cout << "\nFlight and its related bookings removed successfully.\n";
}

void listAllPassengers()
{
    if (totalPassengers == 0)
    {
        cout << "\nNo passengers are registered yet.\n";
        return;
    }

    cout << "\n==================== REGISTERED PASSENGERS ====================\n";

    for (int i = 0; i < totalPassengers; i++)
    {
        cout << "\nName: " << passengers[i].name
             << "\nUser ID: " << passengers[i].userId
             << "\nTotal Bookings: " << passengers[i].bookedCount << '\n';
        cout << "---------------------------------------------------------------\n";
    }
}

void adminMenu()
{
    int choice;

    do
    {
        cout << "\n==================== ADMIN MENU ====================\n";
        cout << "1. Add New Flight\n";
        cout << "2. Remove Existing Flight\n";
        cout << "3. List All Flights\n";
        cout << "4. List All Passengers\n";
        cout << "5. Save All Data\n";
        cout << "6. Reload Data From Files\n";
        cout << "7. Logout\n";

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
            addFlight();
            break;

        case 2:
            removeFlight();
            break;

        case 3:
            listAllFlights();
            break;

        case 4:
            listAllPassengers();
            break;

        case 5:
            saveAllData();
            break;

        case 6:
            loadAllData();
            break;

        case 7:
            cout << "\nAdmin logged out successfully.\n";
            break;

        default:
            cout << "Invalid option. Please select from 1 to 7.\n";
        }

    } while (choice != 7);
}

// ---------- PASSENGER MENU ----------

void passengerMenu(int passengerIndex)
{
    int choice;

    do
    {
        cout << "\n==================== PASSENGER MENU ====================\n";
        cout << "1. Book a Flight\n";
        cout << "2. Cancel a Booking\n";
        cout << "3. View All Flights\n";
        cout << "4. View My Bookings\n";
        cout << "5. Logout\n";

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
            bookFlight(passengerIndex);
            break;

        case 2:
            cancelBooking(passengerIndex);
            break;

        case 3:
            listAllFlights();
            break;

        case 4:
            displayBookingInfo(passengerIndex);
            break;

        case 5:
            cout << "\nPassenger logged out successfully.\n";
            break;

        default:
            cout << "Invalid option. Please select from 1 to 5.\n";
        }

    } while (choice != 5);
}

// ---------- MAIN ----------

int main()
{
    loadAllData();

    cout << "\n============================================================\n";
    cout << "       Hifza's AIRLINE RESERVATION SYSTEM\n";
    cout << "============================================================\n";

    int userType;

    do
    {
        cout << "\n1. Passenger\n";
        cout << "2. Admin\n";
        cout << "3. Exit\n";

        userType = readInt("Choose an option: ");

        if (userType == 1)
        {
            int passengerChoice;

            cout << "\n1. Login\n";
            cout << "2. Signup\n";

            passengerChoice = readInt("Choose an option: ");

            if (passengerChoice == 2)
            {
                passengerSignup();
            }
            else if (passengerChoice != 1)
            {
                cout << "Invalid option.\n";
                continue;
            }

            int passengerIndex = passengerLogin();

            if (passengerIndex != -1)
            {
                cout << "\nWelcome, " << passengers[passengerIndex].name << "!\n";
                passengerMenu(passengerIndex);
            }
            else
            {
                cout << "\nInvalid user ID or password.\n";
            }
        }
        else if (userType == 2)
        {
            if (loginAdmin())
                adminMenu();
            else
                cout << "\nInvalid admin credentials.\n";
        }
        else if (userType == 3)
        {
            cout << "\nThank you for using H.R.U.B Airline Reservation System.\n";
        }
        else
        {
            cout << "\nInvalid option. Please select 1, 2, or 3.\n";
        }

    } while (userType != 3);

    return 0;
}
