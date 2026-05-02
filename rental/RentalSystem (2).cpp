// ============================================================
//   VEHICLE RENTAL SYSTEM  —  Enhanced Interactive C++ App
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <memory>
#include <algorithm>
#include <ctime>
#include <climits>
using namespace std;




void printLine(char c = '-', int len = 56) {
    cout << "  " << DIM;
    for (int i = 0; i < len; i++) cout << c;
    cout << RESET << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "\n";
    printLine('=');
    cout << "  " << BOLD << CYAN << "  " << title << RESET << "\n";
    printLine('=');
    cout << "\n";
}

string getDate() {
    time_t t = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%d %b %Y", localtime(&t));
    return string(buf);
}

// Safe integer input
int getInt(const string& prompt, int lo = INT_MIN, int hi = INT_MAX) {
    int val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val && val >= lo && val <= hi) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "  Invalid input. Try again.\n" << RESET;
    }
}

// Safe double input
double getDouble(const string& prompt, double lo = 0) {
    double val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val && val >= lo) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "  Invalid input. Try again.\n" << RESET;
    }
}

string getString(const string& prompt) {
    string s;
    cout << "  " << prompt;
    getline(cin, s);
    return s;
}

bool getYesNo(const string& prompt) {
    char c;
    while (true) {
        cout << "  " << prompt << " (y/n): ";
        cin >> c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (c == 'y' || c == 'Y') return true;
        if (c == 'n' || c == 'N') return false;
        cout << RED << "  Please enter y or n.\n" << RESET;
    }
}

// ─── Format currency ────────────────────────────────────────
string rupee(int amount) {
    string s = to_string(amount);
    int pos = (int)s.size() - 3;
    while (pos > 0) { s.insert(pos, ","); pos -= 2; }
    return "Rs." + s;
}

// ============================================================
//   BOOKING RECORD
// ============================================================
struct Booking {
    int    id;
    string vehicleName;
    string vehicleType;
    int    days;
    bool   isWeekend;
    bool   loyaltyDiscount;
    int    totalCost;
    string date;
};

// ============================================================
//   BASE CLASS — Vehicle
// ============================================================
class Vehicle {
protected:
    int    id;
    string name;
    int    rentPerDay;

public:
    static int totalVehicles;
    static int nextId;

    Vehicle(const string& n, int r)
        : name(n), rentPerDay(r) {
        id = nextId++;
        totalVehicles++;
    }

    // Copy constructor
    Vehicle(const Vehicle& v)
        : id(v.id), name(v.name), rentPerDay(v.rentPerDay) {}

    virtual ~Vehicle() { totalVehicles--; }

    // ── Getters ──────────────────────────────────────────
    int         getId()         const { return id; }
    string      getName()       const { return name; }
    int         getRentPerDay() const { return rentPerDay; }
    virtual string getType()    const = 0;
    virtual string getExtra()   const = 0;   // type-specific detail line

    // ── Virtual: calculate total rent ────────────────────
    virtual int calculateRent(int days, bool isWeekend) const {
        int total = rentPerDay * days;
        if (days > 5)    total -= total * 10 / 100;   // 10% bulk discount
        if (isWeekend)   total += 200;                 // weekend surcharge
        return total;
    }

    // ── Operator overloading: combined rent/day ───────────
    int operator+(const Vehicle& v) const {
        return this->rentPerDay + v.rentPerDay;
    }

    bool operator<(const Vehicle& v) const {
        return this->rentPerDay < v.rentPerDay;
    }

    // ── Friend function ───────────────────────────────────
    friend void applyLoyaltyDiscount(Vehicle& v);

    // ── Display ───────────────────────────────────────────
    virtual void display(bool showId = true) const {
        if (showId)
            cout << "  " << DIM << "[" << id << "]" << RESET << " ";
        else
            cout << "  ";

        cout << BOLD << name << RESET
             << "  " << DIM << "(" << getType() << ")" << RESET << "\n";
        cout << "      Rent/day : " << YELLOW << BOLD << rupee(rentPerDay) << RESET << "\n";
        cout << "      " << getExtra() << "\n";
    }

    // ── Mini card (single line) ───────────────────────────
    virtual void displayCard(int index) const {
        cout << "  " << BOLD << "[" << index << "]" << RESET << " "
             << CYAN << left << setw(18) << name << RESET
             << " " << DIM << setw(7) << getType() << RESET
             << " " << YELLOW << right << setw(10) << rupee(rentPerDay) << RESET
             << "/day\n";
    }
};

int Vehicle::totalVehicles = 0;
int Vehicle::nextId        = 1;

// Friend function: applies Rs.50 loyalty discount to rent/day
void applyLoyaltyDiscount(Vehicle& v) {
    if (v.rentPerDay > 50) {
        v.rentPerDay -= 50;
        cout << GREEN << "  Loyalty discount applied! New rate: "
             << rupee(v.rentPerDay) << "/day\n" << RESET;
    } else {
        cout << RED << "  Cannot apply discount — rate too low.\n" << RESET;
    }
}

// ============================================================
//   DERIVED CLASS — Car
// ============================================================
class Car : public Vehicle {
    int  seats;
    bool ac;

public:
    Car(const string& n, int r, int s, bool hasAC)
        : Vehicle(n, r), seats(s), ac(hasAC) {}

    string getType()  const override { return "Car"; }
    string getExtra() const override {
        string s = "Seats : " + to_string(seats);
        s += "  |  AC : ";
        s += ac ? "Yes" : "No";
        return s;
    }

    // Car adds Rs.300 premium
    int calculateRent(int days, bool isWeekend) const override {
        return Vehicle::calculateRent(days, isWeekend) + 300;
    }

    void display(bool showId = true) const override {
        Vehicle::display(showId);
        cout << "      " << DIM << "Type premium : +Rs.300" << RESET << "\n";
    }
};

// ============================================================
//   DERIVED CLASS — Bike
// ============================================================
class Bike : public Vehicle {
    bool helmet;
    bool electric;

public:
    Bike(const string& n, int r, bool h, bool e)
        : Vehicle(n, r), helmet(h), electric(e) {}

    string getType()  const override { return "Bike"; }
    string getExtra() const override {
        string s = "Helmet : ";
        s += helmet ? "Included" : "Not included";
        s += "  |  Electric : ";
        s += electric ? "Yes" : "No";
        return s;
    }

    // Bike saves Rs.100
    int calculateRent(int days, bool isWeekend) const override {
        int total = Vehicle::calculateRent(days, isWeekend) - 100;
        return total < 0 ? 0 : total;
    }

    void display(bool showId = true) const override {
        Vehicle::display(showId);
        cout << "      " << DIM << "Type saving  : -Rs.100" << RESET << "\n";
    }
};

// ============================================================
//   DERIVED CLASS — Truck
// ============================================================
class Truck : public Vehicle {
    double payloadTons;
    bool   refrigerated;

public:
    Truck(const string& n, int r, double p, bool ref)
        : Vehicle(n, r), payloadTons(p), refrigerated(ref) {}

    string getType()  const override { return "Truck"; }
    string getExtra() const override {
        string s = "Payload : " + to_string(payloadTons).substr(0,4) + "t";
        s += "  |  Refrigerated : ";
        s += refrigerated ? "Yes" : "No";
        return s;
    }

    // Truck adds Rs.600 premium
    int calculateRent(int days, bool isWeekend) const override {
        return Vehicle::calculateRent(days, isWeekend) + 600;
    }

    void display(bool showId = true) const override {
        Vehicle::display(showId);
        cout << "      " << DIM << "Type premium : +Rs.600" << RESET << "\n";
    }
};

// ============================================================
//   TEMPLATE UTILITY — print any labelled value
// ============================================================
template <typename T>
void printInfo(const string& label, T value, const string& color = WHITE) {
    cout << "  " << DIM << left << setw(24) << label << RESET
         << color << value << RESET << "\n";
}

// ============================================================
//   RENTAL SYSTEM  (main controller)
// ============================================================
class RentalSystem {
    vector<shared_ptr<Vehicle>> fleet;
    vector<Booking>             bookings;
    int                         nextBookingId = 1;

    // ── Helper: pick a vehicle by menu ───────────────────
    int pickVehicle(const string& prompt) const {
        if (fleet.empty()) {
            cout << RED << "  No vehicles in fleet.\n" << RESET;
            return -1;
        }
        cout << "\n" << BOLD << "  " << prompt << RESET << "\n\n";
        for (int i = 0; i < (int)fleet.size(); i++)
            fleet[i]->displayCard(i + 1);

        return getInt("\nChoose vehicle (1-" + to_string(fleet.size()) + "): ", 1, (int)fleet.size()) - 1;
    }

    // ── Print receipt ─────────────────────────────────────
    void printReceipt(const Booking& b, const Vehicle& v, int days, bool weekend) const {
        int base    = v.getRentPerDay() * days;
        int bulk    = days > 5 ? base * 10 / 100 : 0;
        int wknd    = weekend ? 200 : 0;
        string type = v.getType();
        int   extra = (type == "Car") ? 300 : (type == "Bike") ? -100 : (type == "Truck") ? 600 : 0;

        cout << "\n";
        printLine('=');
        cout << "  " << BOLD << "  RENTAL RECEIPT\n" << RESET;
        printLine('-');
        printInfo("Vehicle",       b.vehicleName,   CYAN);
        printInfo("Type",          b.vehicleType,   WHITE);
        printInfo("Days",          to_string(days), WHITE);
        printInfo("Season",        weekend ? "Weekend" : "Weekday", WHITE);
        printLine('-');
        printInfo("Base rate/day", rupee(v.getRentPerDay()), YELLOW);
        printInfo("Subtotal",      rupee(base), WHITE);
        if (bulk)  printInfo("Bulk discount (10%)", "- " + rupee(bulk), GREEN);
        if (wknd)  printInfo("Weekend surcharge",   "+ Rs.200", YELLOW);
        printInfo(type + " premium/saving",
                  (extra >= 0 ? "+ " : "- ") + rupee(abs(extra)),
                  extra < 0 ? GREEN : MAGENTA);
        printLine('-');
        printInfo<string>("TOTAL", rupee(b.totalCost), string(BOLD) + GREEN);
        printLine('=');
    }

public:
    // ── Seed demo data ────────────────────────────────────
    RentalSystem() {
        fleet.push_back(make_shared<Car>  ("Swift Dzire",  1000, 5, true));
        fleet.push_back(make_shared<Car>  ("Innova Crysta",1800, 7, true));
        fleet.push_back(make_shared<Bike> ("Yamaha FZ",     500, true,  false));
        fleet.push_back(make_shared<Bike> ("Ather 450X",    600, true,  true));
        fleet.push_back(make_shared<Truck>("Tata Ace",      1800, 1.5,  false));
        fleet.push_back(make_shared<Truck>("Ashok Leyland", 3500, 10.0, true));
    }

    // ════════════════════════════════════════════════════════
    //  1. VIEW FLEET
    // ════════════════════════════════════════════════════════
    void viewFleet() {
        printHeader("FLEET - All Vehicles");

        if (fleet.empty()) {
            cout << RED << "  No vehicles in fleet.\n" << RESET;
            pauseScreen(); return;
        }

        cout << BOLD << "  " << left << setw(4) << "#"
             << setw(20) << "Name"
             << setw(8)  << "Type"
             << setw(12) << "Rate/Day" << RESET << "\n";
        printLine();

        for (int i = 0; i < (int)fleet.size(); i++) {
            cout << "  " << DIM << setw(4) << (i+1) << RESET;
            cout << CYAN << setw(20) << fleet[i]->getName() << RESET;
            cout << setw(8)  << fleet[i]->getType();
            cout << YELLOW << setw(12) << rupee(fleet[i]->getRentPerDay()) << RESET << "\n";
        }

        printLine();
        cout << "\n  " << DIM << "Total vehicles registered: "
             << RESET << BOLD << Vehicle::totalVehicles << RESET << "\n";

        cout << "\n  " << BOLD << "View full details for a vehicle? " << RESET;
        if (getYesNo("")) {
            int idx = pickVehicle("Select vehicle:");
            if (idx >= 0) {
                cout << "\n";
                printLine();
                fleet[idx]->display();
                printLine();
            }
        }
        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  2. ADD VEHICLE
    // ════════════════════════════════════════════════════════
    void addVehicle() {
        printHeader("ADD VEHICLE");

        cout << "  Vehicle type:\n"
             << "  " << BOLD << "[1]" << RESET << " Car\n"
             << "  " << BOLD << "[2]" << RESET << " Bike\n"
             << "  " << BOLD << "[3]" << RESET << " Truck\n";

        int type = getInt("\n  Choose type (1-3): ", 1, 3);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string name = getString("Name: ");
        int rent    = getInt("Rent per day (Rs.): ", 50);

        if (type == 1) {
            int  seats = getInt("Number of seats: ", 1, 20);
            bool ac    = getYesNo("AC available?");
            fleet.push_back(make_shared<Car>(name, rent, seats, ac));
        } else if (type == 2) {
            bool helmet = getYesNo("Helmet included?");
            bool elec   = getYesNo("Electric bike?");
            fleet.push_back(make_shared<Bike>(name, rent, helmet, elec));
        } else {
            double payload = getDouble("Payload capacity (tons): ", 0.1);
            bool   ref     = getYesNo("Refrigerated?");
            fleet.push_back(make_shared<Truck>(name, rent, payload, ref));
        }

        cout << GREEN << "\n  Vehicle \"" << name << "\" added successfully!\n" << RESET;
        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  3. REMOVE VEHICLE
    // ════════════════════════════════════════════════════════
    void removeVehicle() {
        printHeader("REMOVE VEHICLE");
        int idx = pickVehicle("Select vehicle to remove:");
        if (idx < 0) { pauseScreen(); return; }

        cout << "\n  Removing: " << RED << fleet[idx]->getName() << RESET << "\n";
        if (getYesNo("  Confirm?")) {
            fleet.erase(fleet.begin() + idx);
            cout << GREEN << "  Vehicle removed.\n" << RESET;
        } else {
            cout << DIM << "  Cancelled.\n" << RESET;
        }
        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  4. CALCULATE RENT
    // ════════════════════════════════════════════════════════
    void calculateRent() {
        printHeader("CALCULATE RENT");
        int idx = pickVehicle("Choose vehicle:");
        if (idx < 0) { pauseScreen(); return; }

        Vehicle& v = *fleet[idx];

        cout << "\n";
        printLine();
        v.display(false);
        printLine();

        int  days    = getInt("\n  Number of days (1-365): ", 1, 365);
        bool weekend = getYesNo("  Weekend rental?");

        int total = v.calculateRent(days, weekend);

        // dummy booking to print receipt
        Booking b { 0, v.getName(), v.getType(), days, weekend, false, total, getDate() };
        printReceipt(b, v, days, weekend);

        if (getYesNo("\n  Confirm and book?")) {
            b.id = nextBookingId++;
            bookings.push_back(b);
            cout << GREEN << "\n  Booking #" << b.id << " confirmed! Date: " << b.date << "\n" << RESET;
        }
        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  5. APPLY LOYALTY DISCOUNT
    // ════════════════════════════════════════════════════════
    void applyDiscount() {
        printHeader("APPLY LOYALTY DISCOUNT");
        cout << "  " << DIM << "Applies Rs.50 permanent discount to a vehicle's daily rate.\n\n" << RESET;

        int idx = pickVehicle("Choose vehicle:");
        if (idx < 0) { pauseScreen(); return; }

        cout << "\n  Current rate: " << YELLOW << rupee(fleet[idx]->getRentPerDay()) << "/day\n" << RESET;
        applyLoyaltyDiscount(*fleet[idx]);   // friend function call
        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  6. COMPARE TWO VEHICLES  (operator+ demo)
    // ════════════════════════════════════════════════════════
    void compareVehicles() {
        printHeader("COMPARE VEHICLES");

        if (fleet.size() < 2) {
            cout << RED << "  Need at least 2 vehicles.\n" << RESET;
            pauseScreen(); return;
        }

        cout << "  " << BOLD << "First vehicle:\n" << RESET;
        int a = pickVehicle("Select first vehicle:");
        if (a < 0) { pauseScreen(); return; }

        cout << "\n  " << BOLD << "Second vehicle:\n" << RESET;
        int b = pickVehicle("Select second vehicle:");
        if (b < 0 || b == a) { cout << RED << "  Same or invalid vehicle.\n" << RESET; pauseScreen(); return; }

        int  days    = getInt("\n  Number of days: ", 1, 365);
        bool weekend = getYesNo("  Weekend rental?");

        Vehicle& va = *fleet[a];
        Vehicle& vb = *fleet[b];

        int costA = va.calculateRent(days, weekend);
        int costB = vb.calculateRent(days, weekend);
        int combined = va + vb;    // operator+ overloading

        cout << "\n";
        printLine('=');
        cout << "  " << BOLD << "  COMPARISON RESULT\n" << RESET;
        printLine('-');

        auto row = [&](const string& label, const string& val, const string& col = WHITE) {
            cout << "  " << DIM << left << setw(28) << label << RESET
                 << col << val << RESET << "\n";
        };

        row(va.getName() + " total",   rupee(costA), CYAN);
        row(vb.getName() + " total",   rupee(costB), MAGENTA);
        row("Difference",              rupee(abs(costA - costB)), YELLOW);
        row("Combined rate/day (op+)", rupee(combined) + "/day", WHITE);

        printLine('-');
        string winner = (costA <= costB) ? va.getName() : vb.getName();
        cout << "  " << BOLD << GREEN << "  Cheaper option: " << winner << RESET << "\n";
        printLine('=');

        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  7. SORT FLEET
    // ════════════════════════════════════════════════════════
    void sortFleet() {
        printHeader("SORT FLEET");
        cout << "  Sort by:\n"
             << "  " << BOLD << "[1]" << RESET << " Rent (low to high)\n"
             << "  " << BOLD << "[2]" << RESET << " Rent (high to low)\n"
             << "  " << BOLD << "[3]" << RESET << " Name (A-Z)\n";

        int choice = getInt("\n  Choice: ", 1, 3);

        if (choice == 1)
            sort(fleet.begin(), fleet.end(),
                 [](const auto& a, const auto& b){ return *a < *b; });
        else if (choice == 2)
            sort(fleet.begin(), fleet.end(),
                 [](const auto& a, const auto& b){ return *b < *a; });
        else
            sort(fleet.begin(), fleet.end(),
                 [](const auto& a, const auto& b){ return a->getName() < b->getName(); });

        cout << GREEN << "\n  Fleet sorted.\n" << RESET;
        viewFleet();
    }

    // ════════════════════════════════════════════════════════
    //  8. BOOKING LOG
    // ════════════════════════════════════════════════════════
    void viewBookings() {
        printHeader("BOOKING LOG");

        if (bookings.empty()) {
            cout << DIM << "  No bookings yet.\n" << RESET;
            pauseScreen(); return;
        }

        int total = 0;
        cout << BOLD
             << "  " << left << setw(5) << "#"
             << setw(18) << "Vehicle"
             << setw(7)  << "Type"
             << setw(6)  << "Days"
             << setw(10) << "Weekend"
             << setw(12) << "Total"
             << "Date\n" << RESET;
        printLine();

        for (auto& b : bookings) {
            cout << "  " << DIM  << setw(5) << b.id << RESET
                 << CYAN         << setw(18) << b.vehicleName << RESET
                 << setw(7)      << b.vehicleType
                 << setw(6)      << b.days
                 << setw(10)     << (b.isWeekend ? "Yes" : "No")
                 << YELLOW       << setw(12) << rupee(b.totalCost) << RESET
                 << DIM          << b.date   << RESET << "\n";
            total += b.totalCost;
        }

        printLine();
        cout << "  " << BOLD << "Total bookings : " << bookings.size() << "\n" << RESET;
        cout << "  " << BOLD << "Total revenue  : " << GREEN << rupee(total) << RESET << "\n";
        printLine();

        pauseScreen();
    }

    // ════════════════════════════════════════════════════════
    //  MAIN MENU
    // ════════════════════════════════════════════════════════
    void run() {
        while (true) {
            clearScreen();
            cout << "\n";
            printLine('=');
            cout << "  " << BOLD << BG_BLUE << "   VEHICLE RENTAL SYSTEM   " << RESET << "\n";
            printLine('=');
            cout << "  " << DIM << "  Vehicles in fleet : " << RESET
                 << BOLD << Vehicle::totalVehicles << RESET
                 << "   |   Bookings : " << BOLD << bookings.size() << RESET << "\n";
            printLine('-');
           cout << "\n"
     << "  " << BOLD << "[1]" << RESET << "  View fleet\n"
     << "  " << BOLD << "[2]" << RESET << "  Add vehicle\n"
     << "  " << BOLD << "[3]" << RESET << "  Remove vehicle\n"
     << "  " << BOLD << "[4]" << RESET << "  Book vehicle\n"
     << "  " << BOLD << "[5]" << RESET << "  Apply loyalty discount\n"
     << "  " << BOLD << "[6]" << RESET << "  Compare two vehicles\n"
     << "  " << BOLD << "[7]" << RESET << "  Sort fleet\n"
     << "  " << BOLD << "[8]" << RESET << "  Booking log\n"
     << "\n"
     << "  " << DIM << "[0]" << RESET << "  Exit\n\n";
            printLine();
        
            int choice = getInt("  Choice: ", 0, 8);

            switch (choice) {
                case 1: viewFleet();      break;
                case 2: addVehicle();     break;
                case 3: removeVehicle();  break;
                case 4: calculateRent();  break;
                case 5: applyDiscount();  break;
                case 6: compareVehicles();break;
                case 7: sortFleet();      break;
                case 8: viewBookings();   break;
                case 0:
                    clearScreen();
                    cout << "\n  " << CYAN << "Thank you for using Vehicle Rental System.\n\n" << RESET;
                    return;
            }
        }
    }
};

// ============================================================
//   MAIN
// ============================================================
int main() {
    RentalSystem system;
    system.run();
    return 0;
}