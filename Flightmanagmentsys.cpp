#include <iostream>
#include <stdexcept>
#include <limits>
using namespace std;

// Custom exception for invalid booking
class BookingException : public exception {
public:
    const char* what() const noexcept override {
        return "Booking error: Invalid booking operation!";
    }
};

// Flight class representing a flight
class Flight {
private:
    int flightNumber;
    string destination;
    string date;

public:
    Flight(int fn = 0, string dest = "", string d = "") : flightNumber(fn), destination(dest), date(d) {}

    // Setters and Getters
    void setFlightNumber(int fn) { flightNumber = fn; }
    int getFlightNumber() const { return flightNumber; }

    void setDestination(const string& dest) { destination = dest; }
    const string& getDestination() const { return destination; }

    void setDate(const string& d) { date = d; }
    const string& getDate() const { return date; }

    void display() const {
        cout << "Flight Number: " << flightNumber << ", Destination: " << destination << ", Date: " << date << endl;
    }
};

// Customer class representing a customer
class Customer {
private:
    int customerId;
    string name;
    string email;

public:
    Customer(int id = 0, string n = "", string e = "") : customerId(id), name(n), email(e) {}

    // Setters and Getters
    void setCustomerId(int id) { customerId = id; }
    int getCustomerId() const { return customerId; }

    void setName(const string& n) { name = n; }
    const string& getName() const { return name; }

    void setEmail(const string& e) { email = e; }
    const string& getEmail() const { return email; }

    void display() const {
        cout << "Customer ID: " << customerId << ", Name: " << name << ", Email: " << email << endl;
    }
};

// Booking class representing a booking
class Booking {
private:
    int bookingId;
    Customer customer;
    Flight flight;

public:
    Booking(int id = 0, const Customer& c = Customer(), const Flight& f = Flight()) 
        : bookingId(id), customer(c), flight(f) {}

    // Setters and Getters
    void setBookingId(int id) { bookingId = id; }
    int getBookingId() const { return bookingId; }

    void setCustomer(const Customer& c) { customer = c; }
    const Customer& getCustomer() const { return customer; }

    void setFlight(const Flight& f) { flight = f; }
    const Flight& getFlight() const { return flight; }

    void display() const {
        cout << "Booking ID: " << bookingId << endl;
        customer.display();
        flight.display();
    }
};

// FlightBookingSystem class for managing the system
class FlightBookingSystem {
private:
    Flight flights[10]; // Raw array of flights (maximum 10)
    Customer customers[10]; // Raw array of customers (maximum 10)
    Booking bookings[10]; // Raw array of bookings (maximum 10)
    int flightCount = 0;
    int customerCount = 0;
    int bookingCount = 0;

public:
    // Add a flight
    void addFlight(const Flight& flight) {
        if (flightCount < 10) {
            flights[flightCount++] = flight;
        } else {
            cout << "Error: Maximum number of flights reached!" << endl;
        }
    }

    // Add a customer
    void addCustomer(const Customer& customer) {
        if (customerCount < 10) {
            customers[customerCount++] = customer;
        } else {
            cout<< "Error: Maximum number of customers reached!" << endl;
        }
    }

    // Add a booking
    void addBooking(const Booking& booking) {
        if (bookingCount < 10) {
            bookings[bookingCount++] = booking;
        } else {
            cerr << "Error: Maximum number of bookings reached!" << endl;
        }
    }

    // Display all flights
    void displayFlights() const {
        cout << "\nAll Flights:\n";
        for (int i = 0; i < flightCount; ++i) {
            flights[i].display();
        }
    }

    // Display all customers
    void displayCustomers() const {
        cout << "\nAll Customers:\n";
        for (int i = 0; i < customerCount; ++i) {
            customers[i].display();
        }
    }

    // Display all bookings
    void displayBookings() const {
        cout << "\nAll Bookings:\n";
        for (int i = 0; i < bookingCount; ++i) {
            bookings[i].display();
        }
    }

    // Book a flight
    void bookFlight(int customerId, int flightNumber) {
        Customer* cust = nullptr;
        Flight* flt = nullptr;

        // Find customer by customerId
        for (int i = 0; i < customerCount; ++i) {
            if (customers[i].getCustomerId() == customerId) {
                cust = &customers[i];
                break;
            }
        }

        // Find flight by flightNumber
        for (int i = 0; i < flightCount; ++i) {
            if (flights[i].getFlightNumber() == flightNumber) {
                flt = &flights[i];
                break;
            }
        }

        if (cust == nullptr || flt == nullptr) {
            throw BookingException();
        }

        // Create and add booking
        Booking newBooking(bookingCount + 1, *cust, *flt);
        addBooking(newBooking);
        cout << "Booking successful!" << endl;
    }
};

// Command parser for user input
class CommandParser {
public:
    static void showMenu() {
        cout << "\n=== Flight Booking System ===\n";
        cout << "1. Add Flight\n";
        cout << "2. Add Customer\n";
        cout << "3. Book Flight\n";
        cout << "4. Display Flights\n";
        cout << "5. Display Customers\n";
        cout << "6. Display Bookings\n";
        cout << "7. Exit\n";
    }

    static void parseCommand(int choice, FlightBookingSystem& system) {
        switch (choice) {
            case 1: {
                int flightNumber;
                string destination, date;
                cout << "Enter Flight Number: ";
                cin >> flightNumber;
                cin.ignore();
                cout << "Enter Destination: ";
                getline(cin, destination);
                cout << "Enter Date: ";
                getline(cin, date);
                system.addFlight(Flight(flightNumber, destination, date));
                break;
            }
            case 2: {
                int customerId;
                string name, email;
                cout << "Enter Customer ID: ";
                cin >> customerId;
                cin.ignore();
                cout << "Enter Name: ";
                getline(cin, name);
                cout << "Enter Email: ";
                getline(cin, email);
                system.addCustomer(Customer(customerId, name, email));
                break;
            }
            case 3: {
                int customerId, flightNumber;
                cout << "Enter Customer ID: ";
                cin >> customerId;
                cout << "Enter Flight Number: ";
                cin >> flightNumber;
                try {
                    system.bookFlight(customerId, flightNumber);
                } catch (const BookingException& e) {
                    cout << e.what() << endl;
                }
                break;
            }
            case 4:
                system.displayFlights();
                break;
            case 5:
                system.displayCustomers();
                break;
            case 6:
                system.displayBookings();
                break;
            case 7:
                cout << "Exiting system..." << endl;
                break;
            default:
                cout << "Invalid option. Please try again." << endl;
                break;
        }
    }
};

// Main function
int main() {
    FlightBookingSystem system;
    int choice = 0;

    // Simple menu loop
    do {
        CommandParser::showMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        CommandParser::parseCommand(choice, system);
    } while (choice != 7);

    return 0;
}
