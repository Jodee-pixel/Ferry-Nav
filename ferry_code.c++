#include <iostream>
#include <limits>
#include <string>

using namespace std;

namespace UI {
    void init() {
        cout << "\033[2J\033[H";
        cout.flush();
    }

    string paint(const string& text, const string& color) {
        return "\033[" + color + "m" + text + "\033[0m";
    }

    void line() {
        cout << "  " << paint(string(54, '-'), "36") << '\n';
    }

    void heading(const string& title) {
        cout << "\n";
        line();
        cout << "  " << paint(title, "1;36") << "\n";
        line();
    }

    void field(const string& label, const string& value) {
        cout << "  " << label << " " << value << '\n';
    }

    void message(const string& title, const string& text, const string& color) {
        cout << "\n  " << paint(title, "1;" + color) << "\n";
        cout << "  " << text << "\n";
        line();
    }

    bool number(const string& prompt, int& value) {
        cout << "  " << prompt;
        if (!(cin >> value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return false;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return true;
    }

    bool text(const string& prompt, string& value) {
        cout << "  " << prompt;
        if (!getline(cin, value)) return false;
        return true;
    }
}

struct Passenger {
    string name;
    string phone;
};

struct WaitingNode {
    Passenger passenger;
    WaitingNode* next;

    WaitingNode(const Passenger& p) : passenger(p), next(nullptr) {}
};

class WaitingList {
private:
    WaitingNode* head;
    WaitingNode* tail;

public:
    WaitingList() : head(nullptr), tail(nullptr) {}

    ~WaitingList() {
        while (head) {
            WaitingNode* removed = head;
            head = head->next;
            delete removed;
        }
    }

    WaitingList(const WaitingList&) = delete;
    WaitingList& operator=(const WaitingList&) = delete;

    bool isEmpty() const {
        return head == nullptr;
    }

    void enqueue(const Passenger& passenger) {
        WaitingNode* node = new WaitingNode(passenger);
        if (!tail) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    Passenger dequeue() {
        if (!head) return Passenger();
        WaitingNode* removed = head;
        Passenger passenger = removed->passenger;
        head = head->next;
        if (!head) tail = nullptr;
        delete removed;
        return passenger;
    }

    void display() const {
        if (!head) {
            cout << "    " << UI::paint("No passengers waiting.", "90") << '\n';
            return;
        }
        cout << "    " << UI::paint("Waiting:", "33") << '\n';
        WaitingNode* current = head;
        int position = 1;
        while (current) {
            cout << "      " << position++ << ". " << current->passenger.name
                 << " | " << current->passenger.phone << '\n';
            current = current->next;
        }
    }
};

struct BookingNode {
    int bookingID;
    int tripID;
    Passenger passenger;
    BookingNode* next;

    BookingNode(int booking, int trip, const Passenger& p)
        : bookingID(booking), tripID(trip), passenger(p), next(nullptr) {}
};

class BookingList {
private:
    BookingNode* head;

public:
    BookingList() : head(nullptr) {}

    ~BookingList() {
        while (head) {
            BookingNode* removed = head;
            head = head->next;
            delete removed;
        }
    }

    BookingList(const BookingList&) = delete;
    BookingList& operator=(const BookingList&) = delete;

    void addBooking(int bookingID, int tripID, const Passenger& passenger) {
        BookingNode* node = new BookingNode(bookingID, tripID, passenger);
        if (!head) {
            head = node;
            return;
        }
        BookingNode* current = head;
        while (current->next) current = current->next;
        current->next = node;
    }

    BookingNode* searchBooking(int bookingID) {
        BookingNode* current = head;
        while (current) {
            if (current->bookingID == bookingID) return current;
            current = current->next;
        }
        return nullptr;
    }

    bool cancelBooking(int bookingID, int& tripID) {
        BookingNode* current = head;
        BookingNode* previous = nullptr;
        while (current) {
            if (current->bookingID == bookingID) {
                tripID = current->tripID;
                if (previous) previous->next = current->next;
                else head = current->next;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        tripID = -1;
        return false;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    void displayBookings() const {
        UI::heading("ALL CONFIRMED RESERVATIONS");
        if (!head) {
            UI::message("NO BOOKINGS", "No confirmed reservations have been made.", "33");
            return;
        }
        BookingNode* current = head;
        while (current) {
            cout << "  " << UI::paint("Booking #" + to_string(current->bookingID), "1;32") << '\n';
            cout << "    Trip ID: " << current->tripID << '\n';
            cout << "    Passenger: " << current->passenger.name << '\n';
            cout << "    Phone: " << current->passenger.phone << '\n';
            UI::line();
            current = current->next;
        }
    }
};

struct Trip {
    int tripID;
    string departure;
    string destination;
    string departureTime;
    int totalSeats;
    int availableSeats;
    WaitingList waitingList;

    Trip(int id = 0, const string& departureName = "", const string& destinationName = "",
         const string& time = "", int seats = 0)
        : tripID(id),
          departure(departureName),
          destination(destinationName),
          departureTime(time),
          totalSeats(seats),
          availableSeats(seats),
          waitingList() {}
};

class FerrySystem {
private:
    static const int TRIP_COUNT = 6;
    Trip trips[TRIP_COUNT];
    BookingList bookings;
    int nextBookingID;

    int findTrip(int tripID) const {
        for (int i = 0; i < TRIP_COUNT; i++) {
            if (trips[i].tripID == tripID) return i;
        }
        return -1;
    }

    void printTrips(const int* order, const string& title) const {
        UI::heading(title);
        cout << "  " << UI::paint("ID  TIME  ROUTE", "1;36") << '\n';
        UI::line();
        for (int i = 0; i < TRIP_COUNT; i++) {
            const Trip& trip = trips[order[i]];
            cout << "  " << trip.tripID
                 << "   " << trip.departureTime
                 << "  " << trip.departure << " -> " << trip.destination
                 << "  " << UI::paint(to_string(trip.availableSeats) + " seats", trip.availableSeats > 0 ? "32" : "31")
                 << '\n';
        }
        UI::line();
    }

    void displayTrips() const {
        int order[TRIP_COUNT];
        for (int i = 0; i < TRIP_COUNT; i++) order[i] = i;
        printTrips(order, "FERRY SCHEDULE");
    }

    void receipt(int bookingID, const Trip& trip, const Passenger& passenger) const {
        UI::heading("BOOKING RECEIPT");
        cout << "  " << UI::paint("Booking ID: " + to_string(bookingID), "1;32") << '\n';
        UI::field("Passenger:", passenger.name);
        UI::field("Phone:", passenger.phone);
        UI::field("Trip:", trip.departure + " -> " + trip.destination);
        UI::field("Departure:", trip.departureTime);
        UI::line();
    }

public:
   FerrySystem()
        : trips{
              Trip(1, "St. George's", "Carriacou", "08:00", 40),
              Trip(2, "St. George's", "Carriacou", "12:00", 40),
              Trip(3, "St. George's", "Petite Martinique", "09:30", 35),
              Trip(4, "Carriacou", "St. George's", "10:30", 40),
              Trip(5, "Carriacou", "St. George's", "16:30", 40),
              Trip(6, "Petite Martinique", "St. George's", "17:30", 35)
          },
          nextBookingID(1) {}

    void bookSeat() {
        displayTrips();
        UI::heading("NEW RESERVATION");
        int id;
        if (!UI::number("Trip ID: ", id)) return;
        int index = findTrip(id);
        if (index == -1) {
            UI::message("ERROR", "Invalid Trip ID.", "31");
            return;
        }

        Trip& trip = trips[index];
        UI::field("Selected route:", trip.departure + " -> " + trip.destination);
        Passenger passenger;
        if (!UI::text("Passenger name: ", passenger.name)) return;
        if (!UI::text("Phone number: ", passenger.phone)) return;

        if (trip.availableSeats > 0) {
            int bookingID = nextBookingID++;
            bookings.addBooking(bookingID, id, passenger);
            trip.availableSeats--;
            UI::message("SUCCESS", "Booking confirmed! Keep your booking ID.", "32");
            receipt(bookingID, trip, passenger);
        } else {
            trip.waitingList.enqueue(passenger);
            UI::message("WAITLIST", "Ferry full. " + passenger.name + " has joined the waiting list.", "33");
        }
    }

    void processWaitlist(int index) {
        if (index < 0 || index >= TRIP_COUNT) return;
        Trip& trip = trips[index];
        if (!trip.waitingList.isEmpty()) {
            Passenger passenger = trip.waitingList.dequeue();
            int bookingID = nextBookingID++;
            bookings.addBooking(bookingID, trip.tripID, passenger);
            UI::message("SUCCESS", passenger.name + " has been moved from the waiting list.", "32");
            receipt(bookingID, trip, passenger);
        } else if (trip.availableSeats < trip.totalSeats) {
            trip.availableSeats++;
            UI::field("Seats available:", to_string(trip.availableSeats));
        }
    }

    void cancelReservation() {
        UI::heading("CANCEL RESERVATION");
        int id;
        int tripID;
        if (!UI::number("Booking ID: ", id)) return;
        if (bookings.cancelBooking(id, tripID)) {
            UI::message("SUCCESS", "Booking cancelled successfully.", "32");
            processWaitlist(findTrip(tripID));
        } else {
            UI::message("ERROR", "Booking not found.", "31");
        }
    }

    void searchReservation() {
        UI::heading("FIND RESERVATION");
        int id;
        if (!UI::number("Booking ID: ", id)) return;
        BookingNode* result = bookings.searchBooking(id);
        if (result) {
            int tripIndex = findTrip(result->tripID);
            if (tripIndex == -1) {
                UI::message("ERROR", "The trip for this booking could not be found.", "31");
                return;
            }
            UI::message("SUCCESS", "Booking found.", "32");
            receipt(id, trips[tripIndex], result->passenger);
        } else {
            UI::message("ERROR", "Booking not found.", "31");
        }
    }

    void displayWaitlists() const {
        UI::heading("PASSENGER WAITING LISTS");
        for (int i = 0; i < TRIP_COUNT; i++) {
            const Trip& trip = trips[i];
            cout << '\n' << UI::paint(
                "  Trip " + to_string(trip.tripID) + ": " +
                trip.departure + " -> " + trip.destination,
                "1;36") << '\n';
            trip.waitingList.display();
        }
        UI::line();
    }

    void sortTrips() const {
        int order[TRIP_COUNT];
        for (int i = 0; i < TRIP_COUNT; i++) order[i] = i;
        for (int i = 1; i < TRIP_COUNT; i++) {
            int current = order[i];
            int j = i - 1;
            while (j >= 0 && trips[order[j]].departureTime > trips[current].departureTime) {
                order[j + 1] = order[j];
                j--;
            }
            order[j + 1] = current;
        }
        printTrips(order, "FERRY SCHEDULE | SORTED BY TIME");
    }

    void menu() {
        while (true) {
            int available = 0;
            int total = 0;
            for (int i = 0; i < TRIP_COUNT; i++) {
                available += trips[i].availableSeats;
                total += trips[i].totalSeats;
            }

            UI::heading("GRENADA FERRY BOOKING SYSTEM");
            cout << "  Grenada  |  Carriacou  |  Petite Martinique\n\n";
            cout << "  TRIPS: " << TRIP_COUNT
                 << "     AVAILABLE SEATS: " << available
                 << "     CONFIRMED: " << total - available << '\n';
            UI::line();
            cout << "  " << UI::paint("FERRY SERVICES", "1;36") << '\n'
                 << "  [1] View ferry trips\n"
                 << "  [2] Book a ferry seat\n"
                 << "  [7] Sort ferry trips by time\n\n"
                 << "  " << UI::paint("RESERVATIONS", "1;36") << '\n'
                 << "  [3] Cancel a booking\n"
                 << "  [4] Search for a booking\n"
                 << "  [5] View all bookings\n"
                 << "  [6] View waiting lists\n\n"
                 << "  [8] Exit\n";
            UI::line();

            int choice;
            if (!UI::number("Select an option [1-8]: ", choice)) {
                if (!cin) break;
                continue;
            }

            switch (choice) {
                case 1: displayTrips(); break;
                case 2: bookSeat(); break;
                case 3: cancelReservation(); break;
                case 4: searchReservation(); break;
                case 5: bookings.displayBookings(); break;
                case 6: displayWaitlists(); break;
                case 7: sortTrips(); break;
                case 8:
                    UI::message("EXIT", "Thank you for choosing Grenada Ferry Booking.", "36");
                    return;
                default:
                    UI::message("ERROR", "Choose a number from 1 to 8.", "31");
            }

            if (!cin) break;
            cout << "\n  Press ENTER to return to the main menu...";
            string back;
            if (!getline(cin, back)) break;
        }
    }
};

int main() {
    UI::init();
    FerrySystem system;
    system.menu();
    return 0;
}
