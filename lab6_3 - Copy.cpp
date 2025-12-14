#include <iostream>
#include <cstring>
using namespace std;

const int MAX = 50; // Maximum queue size

struct Passenger {
    char name[50];
};

class PassengerQueue {
    Passenger q[MAX];
    int front, rear, count;
public:
    PassengerQueue() {
        front = 0; rear = -1; count = 0;
    }

    bool isFull() { return count == MAX; }
    bool isEmpty() { return count == 0; }

    void enqueue() {
        if (isFull()) {
            cout << "Queue is full, cannot add new passenger!\n";
            return;
        }
        rear = (rear + 1) % MAX;
        cin.ignore(); // to handle newline if previous input was cin >>
        cout << "Enter passenger name: ";
        cin.getline(q[rear].name, 50);
        count++;
        cout << "Passenger added to the queue.\n";
    }

    void displayFront() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Passenger at the front: " << q[front].name << endl;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty. Nothing to remove.\n";
            return;
        }
        cout << "Passenger removed: " << q[front].name << endl;
        front = (front + 1) % MAX;
        count--;
    }

    void displayCount() {
        cout << "Number of passengers left in the queue: " << count << endl;
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "All passengers in queue:" << endl;
        int idx = front;
        for (int i = 0; i < count; ++i) {
            cout << q[idx].name << endl;
            idx = (idx + 1) % MAX;
        }
    }
};

int main() {
    PassengerQueue pq;
    int choice;
    do {
        cout << "\n====== Passenger Queue Menu ======\n";
        cout << "1. Add new passenger\n";
        cout << "2. Display passenger at front\n";
        cout << "3. Serve (remove) passenger at front\n";
        cout << "4. Display all passengers in queue\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                pq.enqueue();
                break;
            case 2:
                pq.displayFront();
                break;
            case 3:
                pq.dequeue();
                break;
            case 4:
                pq.displayAll();
                break;
            case 5:
                pq.displayCount();
                cout << "Exiting. Thank you!\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
