#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Room { int number; string type; double price; bool booked; string guest; int nights; };
struct Booking { int roomNo; string guest; string phone; int nights; double bill; };

vector<Room> rooms;
vector<Booking> bookings;

void loadRooms() {
    rooms.clear();
    ifstream f("rooms.txt");
    if (!f) {
        rooms = {{101,"Single",1000,false,"",0},{102,"Double",1800,false,"",0},{103,"Deluxe",2500,false,"",0},{104,"Suite",4000,false,"",0},{105,"Single",1000,false,"",0}};
        return;
    }
    Room r; while (f >> r.number >> r.type >> r.price >> r.booked) {
        getline(f, r.guest); if (r.guest.size()>0 && r.guest[0]==' ') r.guest.erase(0,1);
        // guest format: Name_Nights - simplified, reload as guest only
        rooms.push_back(r);
    }
}
void saveRooms() {
    ofstream f("rooms.txt");
    for (auto &r: rooms) f << r.number << " " << r.type << " " << r.price << " " << r.booked << " " << (r.guest.empty()?"-":r.guest) << " " << r.nights << "\n";
}
void loadBookings() {
    bookings.clear(); ifstream f("bookings.txt"); if (!f) return;
    Booking b; while (f >> b.roomNo >> b.guest >> b.phone >> b.nights >> b.bill) bookings.push_back(b);
}
void saveBookings() {
    ofstream f("bookings.txt");
    for (auto &b: bookings) f << b.roomNo << " " << b.guest << " " << b.phone << " " << b.nights << " " << b.bill << "\n";
}
void showRooms() {
    cout << "\n--- All Rooms ---\n";
    for (auto &r: rooms) cout << "Room " << r.number << " | " << r.type << " | Rs." << r.price << "/night | " << (r.booked?"BOOKED by "+r.guest:"FREE") << "\n";
}
void bookRoom() {
    int no, nights; string name, phone;
    cout << "Enter Room Number to Book: "; cin >> no;
    for (auto &r: rooms) if (r.number == no) {
        if (r.booked) { cout << "Already Booked! Cannot book again until check-out." << endl; return; }
        cout << "Guest Name (no space, use _): "; cin >> name;
        cout << "Phone: "; cin >> phone;
        cout << "Nights: "; cin >> nights;
        r.booked = true; r.guest = name; r.nights = nights;
        double bill = r.price * nights;
        bookings.push_back({no, name, phone, nights, bill});
        saveRooms(); saveBookings();
        cout << "Booked Successfully! Room " << no << " for " << name << " | Bill: Rs." << bill << endl;
        return;
    }
    cout << "Room not found!" << endl;
}
void checkOut() {
    int no; cout << "Enter Room Number to Check-Out: "; cin >> no;
    for (auto &r: rooms) if (r.number == no) {
        if (!r.booked) { cout << "Room is already Free!" << endl; return; }
        double bill = r.price * r.nights;
        cout << "\n===== BILL =====\nGuest: " << r.guest << "\nRoom: " << r.number << " (" << r.type << ")\nNights: " << r.nights << "\nPrice/Night: Rs." << r.price << "\nTOTAL: Rs." << bill << "\n================\n";
        r.booked = false; r.guest = ""; r.nights = 0;
        for (int i=0;i<(int)bookings.size();i++) if (bookings[i].roomNo==no) { bookings.erase(bookings.begin()+i); break; }
        saveRooms(); saveBookings();
        cout << "Checked Out Successfully!" << endl; return;
    }
    cout << "Room not found!" << endl;
}
void listBookings() {
    cout << "\n--- Current Bookings ---\n";
    if (bookings.empty()) cout << "No bookings.\n";
    for (auto &b: bookings) cout << "Room " << b.roomNo << " | " << b.guest << " | " << b.phone << " | " << b.nights << " nights | Bill Rs." << b.bill << "\n";
}
int main() {
    loadRooms(); loadBookings();
    int ch;
    while (true) {
        cout << "\n=== HOTEL MANAGEMENT ===\n1. Show Rooms\n2. Book Room\n3. Check-Out & Bill\n4. List Current Bookings\n5. Exit\nEnter Choice: ";
        if (!(cin >> ch)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); cout << "Invalid input!\n"; continue; }
        if (ch==1) showRooms();
        else if (ch==2) bookRoom();
        else if (ch==3) checkOut();
        else if (ch==4) listBookings();
        else if (ch==5) { cout << "Thank you! Data saved.\n"; break; }
        else cout << "Invalid choice!\n";
    }
    return 0;
}
