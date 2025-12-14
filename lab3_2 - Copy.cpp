#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct SeatNode 
{
    int seatNumber;
    bool booked;
    SeatNode* prev;
    SeatNode* next;
};

const int ROWS = 8;
const int SEATS = 8;
SeatNode* rowHeads[ROWS];

// Initialize the doubly circular linked list for all rows
void initializeSeats() 
{
    srand(time(0)); // For random bookings
    for (int i = 0; i < ROWS; ++i) {
        SeatNode* head = nullptr;
        SeatNode* last = nullptr;
        for (int j = 1; j <= SEATS; ++j) 
        {
            SeatNode* temp = new SeatNode;
            temp->seatNumber = j;
            temp->booked = (rand() % 2 == 0); // Randomly booked
            temp->next = nullptr;
            temp->prev = nullptr;
            if (!head) 
            {
                head = temp;
            } 
            else 
            {
                last->next = temp;
                temp->prev = last;
            }
            last = temp;
        }
       
        head->prev = last;
        last->next = head;
        rowHeads[i] = head;
    }
}

void displaySeats() 
{
    cout << "----------------------------"<<endl;
    cout << "\nCurrent Seat Status:\n";
    cout << "\nN = Seat Not Available";
    cout << "\nY = Seat Available\n";
    for (int i = 0; i < ROWS; ++i) 
    {
        cout << "Row " << i + 1 << ": ";
        SeatNode* curr = rowHeads[i];
        int count = 0;
        do 
        {
            cout << "[" << curr->seatNumber << (curr->booked ? "N" : "Y") << "] ";
            curr = curr->next;
            count++;
        } while (count < SEATS);
        cout << "\n";
    }
}

void bookSeats() 
{
    int row, seat, n;
    cout << "Enter row number (1-8): ";
    cin >> row;
    cout << "How many seats to book?: ";
    cin >> n;
    for (int i = 0; i < n; ++i) 
    {
        cout << "Enter seat number to book (1-8): ";
        cin >> seat;
        SeatNode* curr = rowHeads[row - 1];
        for (int s = 1; s < seat; ++s) curr = curr->next;
        if (!curr->booked) 
        {
            curr->booked = true;
            cout << "Seat " << seat << " in Row " << row << " booked.\n";
        } 
        else 
        {
            cout << "Seat " << seat << " already booked.\n";
        }
    }
}

// Cancel an existing booking
void cancelSeats() 
{
    int row, seat, n;
    cout << "Enter row number (1-8): ";
    cin >> row;
    cout << "How many seats to cancel?: ";
    cin >> n;
    for (int i = 0; i < n; ++i) 
    {
        cout << "Enter seat number to cancel (1-8): ";
        cin >> seat;
        SeatNode* curr = rowHeads[row - 1];
        for (int s = 1; s < seat; ++s) curr = curr->next;
        if (curr->booked) 
        {
            curr->booked = false;
            cout << "Seat " << seat << " in Row " << row << " cancelled.\n";
        } 
        else 
        {
            cout << "Seat " << seat << " is not booked.\n";
        }
    }
}


int main() 
{
    initializeSeats();
    int ch;
    do 
    {
        cout<<"-------------------------------------"<<endl;
        cout<<"Galaxy Multiplex Ticket Reservation"<<endl;
        cout<<"1. Display Seats"<<endl;
        cout<<"2. Book Seats"<<endl;
        cout<<"3. Cancel Booking"<<endl;
        cout<<"4. Exit"<<endl;
        cout<<"Choose option: "<<endl;
        cin >> ch;
        switch (ch) 
        {
            case 1: 
            displaySeats(); 
            break;

            case 2: 
            bookSeats(); 
            break;

            case 3: 
            cancelSeats(); 
            break;

            case 4: 
            cout << "Exiting...\n"; 
            break;

            default: 
            cout << "Invalid option!\n";
            break;
        }
    } while (ch != 4);
    return 0;
}
