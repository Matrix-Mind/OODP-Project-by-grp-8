#include <iostream>
#include <string>
using namespace std;

// Base Class: Person
class Person {
protected:
    string name;
    int age;
    string phoneNo;

public:
    Person() {
        name = "";
        age = 0;
        phoneNo = "";
    }

    void inputPerson() {
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter phone number: ";
        cin >> phoneNo;
    }

    void displayPerson() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Phone: " << phoneNo << endl;
    }
};

// Derived Class: Guest (Single Inheritance)
class Guest : public Person {
private:
    int guestID;
    string address;

public:
    Guest() {
        guestID = 0;
        address = "";
    }

    void inputGuest() {
        cout << "Enter guest ID: ";
        cin >> guestID;
        inputPerson();
        cout << "Enter address: ";
        cin.ignore();
        getline(cin, address);
    }

    void displayGuest() {
        cout << "\nGUEST DETAILS" << endl;
        cout << "Guest ID: " << guestID << endl;
        displayPerson();
        cout << "Address: " << address << endl;
    }
};

// Room Class
class Room {
private:
    int roomNo;
    string roomType;
    double pricePerNight;
    bool isOccupied;

public:
    // Default Constructor
    Room() {
        roomNo = 0;
        roomType = "";
        pricePerNight = 0.0;
        isOccupied = false;
    }

    // Parameterized Constructor (Constructor Overloading)
    Room(int num, string type, double price) {
        roomNo = num;
        roomType = type;
        pricePerNight = price;
        isOccupied = false;
    }

    void bookRoom() {
        if (!isOccupied) {
            isOccupied = true;
            cout << "Room " << roomNo << " booked successfully!" << endl;
        } else {
            cout << "Room " << roomNo << " is already occupied!" << endl;
        }
    }

    void checkOut() {
        if (isOccupied) {
            isOccupied = false;
            cout << "Checked out from room " << roomNo << endl;
        } else {
            cout << "Room is already vacant!" << endl;
        }
    }

    double calculateCharges(int nights) {
        return pricePerNight * nights;
    }

    void displayRoom() {
        cout << "\nRoom Details" << endl;
        cout << "Room number: " << roomNo << endl;
        cout << "Room yype: " << roomType << endl;
        cout << "Price per night: Rs." << pricePerNight << endl;
        cout << "Status: " << (isOccupied ? "Occupied" : "Available") << endl;
    }

    // Getters for encapsulation
    int getRoomNo() { return roomNo; }
    string getRoomType() { return roomType; }
    double getPricePerNight() { return pricePerNight; }
    bool getOccupiedStatus() { return isOccupied; }
};

// Bill Class
class Bill {
private:
    double roomCharges;
    double foodCharges;
    double totalAmount;

public:
    Bill() {
        roomCharges = 0.0;
        foodCharges = 0.0;
        totalAmount = 0.0;
    }

    void setRoomCharges(double charges) {
        roomCharges = charges;
    }

    void addFoodCharges(double charges) {
        foodCharges += charges;
    }

    void calculateTotal() {
        totalAmount = roomCharges + foodCharges;
    }

    void displayBill() {
        cout << "\nBILL SUMMARY" << endl;
        cout << "Room charges: Rs." << roomCharges << endl;
        cout << "Food charges: Rs." << foodCharges << endl;
        cout << "Total amount: Rs." << totalAmount << endl;
    }

    // Operator Overloading: Add two bills
    Bill operator+(const Bill &b) {
        Bill result;
        result.roomCharges = this->roomCharges + b.roomCharges;
        result.foodCharges = this->foodCharges + b.foodCharges;
        result.totalAmount = this->totalAmount + b.totalAmount;
        return result;
    }
};

// Main Function
int main() {
    cout << "HOTEL MANAGEMENT SYSTEM" << endl;
    // Exception Handling for invalid inputs
    try {
        // Create Guest
        Guest guest1;
        cout << "Enter Guest Information" << endl;
        guest1.inputGuest();

        // Create Rooms using Constructor Overloading
        Room room1(101, "Standard", 2000);
        Room room2(102, "Deluxe", 3500);
        Room room3(103, "Suite", 5000);

        cout << "\nAvailable Rooms" << endl;
        room1.displayRoom();
        room2.displayRoom();
        room3.displayRoom();

        // Book a room
        int roomChoice;
        cout << "\nEnter room number to book (101/102/103): ";
        cin >> roomChoice;

        if (roomChoice == 101) {
            room1.bookRoom();
        } else if (roomChoice == 102) {
            room2.bookRoom();
        } else if (roomChoice == 103) {
            room3.bookRoom();
        } else {
            throw roomChoice;
        }

        // Calculate charges
        int nights;
        cout << "Enter number of nights: ";
        cin >> nights;

        if (nights <= 0) {
            throw nights;
        }

        double roomCharges = 0;
        if (roomChoice == 101) {
            roomCharges = room1.calculateCharges(nights);
        } else if (roomChoice == 102) {
            roomCharges = room2.calculateCharges(nights);
        } else if (roomChoice == 103) {
            roomCharges = room3.calculateCharges(nights);
        }

        // Create Bill
        Bill bill1;
        bill1.setRoomCharges(roomCharges);

        // Add food charges
        double foodExpense;
        cout << "Enter food charges: Rs.";
        cin >> foodExpense;
        bill1.addFoodCharges(foodExpense);

        // Calculate total
        bill1.calculateTotal();

        // Display all information
        cout << "   BOOKING CONFIRMATION" << endl;

        guest1.displayGuest();

        if (roomChoice == 101) {
            room1.displayRoom();
        } else if (roomChoice == 102) {
            room2.displayRoom();
        } else if (roomChoice == 103) {
            room3.displayRoom();
        }

        cout << "\nStay Duration: " << nights << " night(s)" << endl;
        bill1.displayBill();

        cout << "   Thank you for choosing our hotel!" << endl;

    } catch (int invalidInput) {
        cout << "\nERROR: Invalid input - " << invalidInput << endl;
        cout << "Please restart the program and enter valid data." << endl;
    } catch (...) {
        cout << "\nERROR: Something went wrong!" << endl;
    }

    return 0;
}
