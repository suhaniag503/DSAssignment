#include <iostream>
#include <cstring>
using namespace std;

const int MAX = 30;

struct Queue {
    char arr[MAX][50];
    int front, rear, count;
    Queue() : front(0), rear(-1), count(0) {}
    bool isFull()  { return count == MAX; }
    bool isEmpty() { return count == 0; }

    void enqueue() {
        if (isFull()) {
            cout << "Queue is full! Cannot add more.\n";
            return;
        }
        rear = (rear + 1) % MAX;
        cin.ignore(); // flush input buffer for getline
        cout << "Enter value to enqueue: ";
        cin.getline(arr[rear], 50);
        count++;
        cout << "Value added to queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty! Nothing to delete.\n";
            return;
        }
        cout << "Deleted value: " << arr[front] << endl;
        front = (front + 1) % MAX;
        count--;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return;
        }
        cout << "Queue contents:" << endl;
        int idx = front;
        for (int i = 0; i < count; ++i) {
            cout << arr[idx] << endl;
            idx = (idx + 1) % MAX;
        }
    }
};

int main() {
    Queue q1, q2;
    int mainChoice, qChoice;

    do {
        cout << "\n===== Multiple Queues Menu =====\n";
        cout << "1. Add to Queue\n";
        cout << "2. Delete from Queue\n";
        cout << "3. Display Queue\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> mainChoice;

        switch(mainChoice) {
            case 1:
                cout << "Add to (1) Queue 1 or (2) Queue 2? ";
                cin >> qChoice;
                if (qChoice == 1) q1.enqueue();
                else if (qChoice == 2) q2.enqueue();
                else cout << "Invalid queue selection.\n";
                break;
            case 2:
                cout << "Delete from (1) Queue 1 or (2) Queue 2? ";
                cin >> qChoice;
                if (qChoice == 1) q1.dequeue();
                else if (qChoice == 2) q2.dequeue();
                else cout << "Invalid queue selection.\n";
                break;
            case 3:
                cout << "Display (1) Queue 1 or (2) Queue 2? ";
                cin >> qChoice;
                if (qChoice == 1) q1.display();
                else if (qChoice == 2) q2.display();
                else cout << "Invalid queue selection.\n";
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while(mainChoice != 4);

    return 0;
}
