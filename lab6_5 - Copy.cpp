#include <iostream>
#include <cstring>
using namespace std;

struct CallNode {
    char callerName[50];
    char callerNumber[20];
    CallNode* next;
};

class CallQueue {
    CallNode* front;
    CallNode* rear;
    int count;
public:
    CallQueue() {
        front = rear = nullptr;
        count = 0;
    }

    void enqueue() {
        CallNode* newCall = new CallNode();
        cin.ignore(); // flush buffer in case previous input was cin >>
        cout << "Enter customer name: ";
        cin.getline(newCall->callerName, 50);
        cout << "Enter customer phone number: ";
        cin.getline(newCall->callerNumber, 20);
        newCall->next = nullptr;
        if (rear == nullptr) {
            front = rear = newCall;
        } else {
            rear->next = newCall;
            rear = newCall;
        }
        count++;
        cout << "Call added to the queue.\n";
    }

    void dequeue() {
        if (front == nullptr) {
            cout << "No calls in the queue. System is waiting for customer calls...\n";
            return;
        }
        CallNode* temp = front;
        cout << "Serving call for: " << temp->callerName << " (" << temp->callerNumber << ")\n";
        front = front->next;
        if (front == nullptr)
            rear = nullptr;
        delete temp;
        count--;
    }

    void display() {
        if (front == nullptr) {
            cout << "No calls in the queue.\n";
            return;
        }
        cout << "Calls in the queue:\n";
        CallNode* temp = front;
        int i = 1;
        while(temp != nullptr) {
            cout << i << ". " << temp->callerName << " (" << temp->callerNumber << ")\n";
            i++;
            temp = temp->next;
        }
    }

    void displayCount() {
        cout << "Number of customer calls waiting: " << count << endl;
    }
};

int main() {
    CallQueue queue;
    int choice;
    do {
        cout << "\n===== CALL CENTER MENU =====\n";
        cout << "1. Enqueue new customer call\n";
        cout << "2. Dequeue and assist next call\n";
        cout << "3. Display all waiting calls\n";
        cout << "4. Show number of waiting calls\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                queue.enqueue();
                break;
            case 2:
                queue.dequeue();
                break;
            case 3:
                queue.display();
                break;
            case 4:
                queue.displayCount();
                break;
            case 5:
                cout << "Exiting system. Thank you!\n";
                break;
            default:
                cout << "Invalid choice. Try again!\n";
        }
    } while(choice != 5);

    return 0;
}
