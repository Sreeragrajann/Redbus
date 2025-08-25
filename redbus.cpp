#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
using namespace std;

// --- Structures ---
struct User {
    string name, age, gender, phone, email;
};

struct Booking {
    string phone, source, destination, date, returnDate;
    string busName, seatNo, passengerName, paymentMethod;
    int price;
};

// --- Utility Functions ---
bool fileExists(const string &filename) {
    ifstream f(filename);
    return f.good();
}

// Generate random OTP
string generateOTP() {
    srand(time(0));
    int otp = rand() % 9000 + 1000; // 4 digit OTP
    return to_string(otp);
}

// --- User Handling ---
bool isPhoneRegistered(string phone) {
    ifstream fin("user.csv");
    string line;
    while (getline(fin, line)) {
        if (line.find(phone) != string::npos) {
            return true;
        }
    }
    return false;
}

void registerUser() {
    User u;
    cout << "Enter Name: "; cin >> u.name;
    cout << "Enter Age: "; cin >> u.age;
    cout << "Enter Gender: "; cin >> u.gender;
    cout << "Enter Phone (10 digits): "; cin >> u.phone;
    cout << "Enter Email (optional): "; cin >> u.email;

    if (u.phone.size() != 10) {
        cout << "Invalid phone number!\n";
        return;
    }

    string otp = generateOTP();
    cout << "OTP sent: " << otp << "\nEnter OTP: ";
    string entered; cin >> entered;

    if (entered == otp) {
        ofstream fout("user.csv", ios::app);
        fout << u.name << "," << u.age << "," << u.gender << "," << u.phone << "," << u.email << "\n";
        fout.close();
        cout << "Account created successfully!\n";
    } else {
        cout << "OTP verification failed. Registration cancelled.\n";
    }
}

bool loginUser() {
    string phone;
    cout << "Enter Phone Number: ";
    cin >> phone;

    if (!isPhoneRegistered(phone)) {
        cout << "Account does not exist. Please Register first.\n";
        return false;
    }

    string otp = generateOTP();
    cout << "OTP sent: " << otp << "\nEnter OTP: ";
    string entered; cin >> entered;

    if (entered == otp) {
        cout << "Login successful!\n";
        return true;
    } else {
        cout << "Invalid OTP. Login failed.\n";
        return false;
    }
}

// --- Booking Handling ---
void saveBooking(Booking b) {
    ofstream fout("bookings.csv", ios::app);
    fout << b.phone << "," << b.source << "," << b.destination << "," << b.date << "," 
         << b.returnDate << "," << b.busName << "," << b.seatNo << "," << b.passengerName 
         << "," << b.paymentMethod << "," << b.price << "\n";
    fout.close();
}

void viewBookings(string phone) {
    ifstream fin("bookings.csv");
    string line;
    bool found = false;
    while (getline(fin, line)) {
        if (line.find(phone) != string::npos) {
            cout << line << "\n";
            found = true;
        }
    }
    if (!found) cout << "No bookings found.\n";
}

void cancelBooking(string phone) {
    ifstream fin("bookings.csv");
    ofstream temp("temp.csv");
    string line;
    bool cancelled = false;

    while (getline(fin, line)) {
        if (line.find(phone) != string::npos && !cancelled) {
            cout << "Booking found: " << line << "\n";
            cout << "Confirm cancellation? (y/n): ";
            char c; cin >> c;
            if (c == 'y' || c == 'Y') {
                cout << "Booking cancelled. Refund processed.\n";
                cancelled = true;
                continue; // skip writing this booking
            }
        }
        temp << line << "\n";
    }
    fin.close(); temp.close();

    remove("bookings.csv");
    rename("temp.csv", "bookings.csv");
}

// --- Ticket Booking Process ---
void bookTicket(string phone) {
    Booking b;
    b.phone = phone;

    cout << "Enter Source: "; cin >> b.source;
    cout << "Enter Destination: "; cin >> b.destination;
    cout << "Enter Journey Date (DD/MM/YYYY): "; cin >> b.date;
    cout << "Return Journey? (y/n): ";
    char ret; cin >> ret;
    if (ret == 'y') {
        cout << "Enter Return Date: "; cin >> b.returnDate;
    } else {
        b.returnDate = "-";
    }

    // Simulated bus list
    cout << "Available buses:\n1. KPN Travels (AC Sleeper)\n2. SRS Travels (Non-AC Seater)\n";
    int ch; cin >> ch;
    if (ch == 1) { b.busName = "KPN Travels"; b.price = 1200; }
    else { b.busName = "SRS Travels"; b.price = 800; }

    cout << "Select Seat No: "; cin >> b.seatNo;
    cout << "Passenger Name: "; cin >> b.passengerName;

    // Payment
    cout << "Select Payment Method:\n1. UPI\n2. Credit Card\n3. Debit Card\n4. Net Banking\nChoice: ";
    int pay; cin >> pay;
    switch (pay) {
        case 1: b.paymentMethod = "UPI"; break;
        case 2: b.paymentMethod = "CreditCard"; break;
        case 3: b.paymentMethod = "DebitCard"; break;
        case 4: b.paymentMethod = "NetBanking"; break;
        default: b.paymentMethod = "Other";
    }

    string otp = generateOTP();
    cout << "Payment OTP sent: " << otp << "\nEnter OTP: ";
    string entered; cin >> entered;
    if (entered == otp) {
        cout << "Payment successful!\n";
        saveBooking(b);
        cout << "Booking confirmed!\n";
    } else {
        cout << "Payment failed. Booking cancelled.\n";
    }
}

// --- Main Menu ---
void menu(string phone) {
    int choice;
    do {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Book Ticket\n2. View Bookings\n3. Cancel Bookings\n4. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: bookTicket(phone); break;
            case 2: viewBookings(phone); break;
            case 3: cancelBooking(phone); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}

// --- MAIN ---
int main() {
    cout << "=== Welcome to RedBus Simulation ===\n";
    cout << "Turn on Data/Wifi... App loading...\n";

    int choice;
    cout << "1. Login\n2. Signup\nChoice: ";
    cin >> choice;

    string phone;
    if (choice == 1) {
        if (!loginUser()) return 0;
      
    } else {
        registerUser();
       
        if (!loginUser()) return 0;
    }

    menu(phone);
    cout << "Thank you for using RedBus!\n";
    return 0;
}
