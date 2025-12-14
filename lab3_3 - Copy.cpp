#include <iostream>
#include <iomanip>
using namespace std;

struct Appointment {
    int start;  // in minutes from midnight
    int end;    // in minutes from midnight
    Appointment *next;
};

// Converts minutes into hh:mm format
string formatTime(int mins) {
    int h = mins / 60;
    int m = mins % 60;
    char buf[6];
    sprintf(buf, "%02d:%02d", h, m);
    return string(buf);
}

// Create and insert a new appointment in random position
void insertRandom(Appointment* &head, Appointment* newAppt) {
    if (!head || rand() % 2 == 0) {
        newAppt->next = head;
        head = newAppt;
        return;
    }
    Appointment *curr = head;
    while (curr->next && rand() % 2) {
        curr = curr->next;
    }
    newAppt->next = curr->next;
    curr->next = newAppt;
}

// Prints all booked appointments in order
void displayAppointments(Appointment* head) {
    if (!head) cout << "No appointments booked.\n";
    else {
        cout << "Booked Appointments:\n";
        cout << "-------------------\n";
        int idx = 1;
        for(Appointment *curr = head; curr; curr = curr->next, ++idx)
            cout << idx << ". " << formatTime(curr->start) << " - " << formatTime(curr->end) << '\n';
    }
}

// Show available slots (between appointments)
void displayAvailableSlots(Appointment* head, int sDay, int eDay, int minDur) {
    cout << "Available Time Slots:\n";
    int currTime = sDay;
    Appointment *curr = head;
    int cnt = 0;
    while (curr) {
        if (curr->start - currTime >= minDur) {
            cout << formatTime(currTime) << " - " << formatTime(curr->start) << '\n';
            cnt++;
        }
        currTime = curr->end;
        curr = curr->next;
    }
    if (eDay - currTime >= minDur) {
        cout << formatTime(currTime) << " - " << formatTime(eDay) << '\n';
        cnt++;
    }
    if (cnt == 0) cout << "No available slots.\n";
}

// Checks for overlapping appointments
bool isFree(Appointment* head, int s, int e) {
    while (head) {
        if (!((e <= head->start) || (s >= head->end)))
            return false;
        head = head->next;
    }
    return true;
}

// Books an appointment if possible
bool bookAppointment(Appointment* &head, int sDay, int eDay, int minDur, int maxDur) {
    int h1, m1, dur;
    cout << "Enter appointment start time (HH MM): ";
    cin >> h1 >> m1;
    cout << "Enter duration (in minutes): ";
    cin >> dur;
    int start = h1 * 60 + m1;
    int end = start + dur;
    if (start < sDay || end > eDay || dur < minDur || dur > maxDur) {
        cout << "Invalid slot or duration.\n";
        return false;
    }
    // Insert (temporarily) in order for overlapping check
    Appointment* t = new Appointment{ start, end, nullptr };
    Appointment* dummy = nullptr;
    insertRandom(dummy, t); // singly node, simplified for overlap check
    if(!isFree(head, start, end)) {
        cout << "Slot overlaps with an existing appointment.\n";
        delete t;
        return false;
    }
    insertRandom(head, t);   // Random insertion as requested
    cout << "Appointment booked at " << formatTime(start) << " - " << formatTime(end) << '\n';
    return true;
}

// Cancels appointment by providing start time and end time
bool cancelAppointment(Appointment* &head) {
    int h1, m1, h2, m2;
    cout << "Enter appointment start time (HH MM): ";
    cin >> h1 >> m1;
    cout << "Enter appointment end time (HH MM): ";
    cin >> h2 >> m2;
    int s = h1 * 60 + m1;
    int e = h2 * 60 + m2;
    Appointment* curr = head, *prev = nullptr;
    while (curr) {
        if (curr->start == s && curr->end == e) {
            if (prev) prev->next = curr->next;
            else head = curr->next;
            delete curr;
            cout << "Appointment cancelled.\n";
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    cout << "No such appointment found.\n";
    return false;
}

// Sort appointments by time (data swap)
void sortByTimeData(Appointment* head) {
    for (Appointment* i = head; i && i->next; i = i->next) {
        for (Appointment* j = i->next; j; j = j->next) {
            if (i->start > j->start) {
                swap(i->start, j->start);
                swap(i->end, j->end);
            }
        }
    }
    cout << "Appointments sorted (data swap).\n";
}

// Sort appointments by pointer manipulation
void sortByTimePointer(Appointment* &head) {
    if(!head || !head->next) return;
    Appointment *sorted = nullptr;
    while(head) {
        Appointment *minPrev = nullptr, *min = head, *prev = nullptr, *curr = head;
        for(; curr; prev = curr, curr = curr->next) {
            if(curr->start < min->start) {
                minPrev = prev;
                min = curr;
            }
        }
        if (minPrev)
            minPrev->next = min->next;
        else
            head = min->next;
        min->next = sorted;
        sorted = min;
    }
    // Now reverse to correct order
    Appointment* rev = nullptr;
    while(sorted) {
        Appointment* next = sorted->next;
        sorted->next = rev;
        rev = sorted;
        sorted = next;
    }
    head = rev;
    cout << "Appointments sorted (pointer manipulation).\n";
}

// Menu-driven main
int main() {
    Appointment* head = nullptr;
    const int DAY_START = 9 * 60, DAY_END = 17 * 60;   // 9AM to 5PM
    const int MIN_DURATION = 30, MAX_DURATION = 120;   // 30-120 min
    srand(time(0));
    int ch;
    do {
        cout << "\nAppointment Scheduler Menu:\n";
        cout << "1. Display booked appointments\n";
        cout << "2. Display available slots\n";
        cout << "3. Book appointment\n";
        cout << "4. Cancel appointment\n";
        cout << "5. Sort (data swap)\n";
        cout << "6. Sort (pointer manipulation)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;
        switch (ch) {
            case 1:
                sortByTimePointer(head); // always display in time order
                displayAppointments(head);
                break;
            case 2:
                sortByTimePointer(head); // so slots are between in order
                displayAvailableSlots(head, DAY_START, DAY_END, MIN_DURATION);
                break;
            case 3:
                bookAppointment(head, DAY_START, DAY_END, MIN_DURATION, MAX_DURATION);
                break;
            case 4:
                cancelAppointment(head);
                break;
            case 5:
                sortByTimeData(head);
                break;
            case 6:
                sortByTimePointer(head);
                break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while(ch != 0);

    // Cleanup memory
    Appointment* curr = head;
    while(curr) {
        Appointment* t = curr;
        curr = curr->next;
        delete t;
    }
    return 0;
}
