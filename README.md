# Hotel Management System - C++
## Compile & Run
g++ hotel.cpp -o hotel
./hotel
## Features
- Room class: number, type, price, booked/free, guest
- Booking: guest name, phone, nights, bill
- Menu: Show Rooms, Book, Check-Out & Bill, List Bookings, Exit
- Double booking prevented - booked room cannot be booked again
- Check-Out: Bill = price * nights, printed neatly
- Files: rooms.txt & bookings.txt saved after every change, loaded on start
## Sample Run
1. Show Rooms -> 101 Single Rs.1000 FREE
2. Book Room 101, Guest: Bharathi, Nights: 2 -> Bill Rs.2000
3. Book Room 101 again -> Already Booked!
4. Check-Out 101 -> BILL Rs.2000
5. Close & Reopen -> Bookings still there (file test)
Made by Bharathi
