#include <iostream>
using namespace std;

#define MAX 100   // Maximum size of array
#define K   3     // Number of stacks

class KStacks {
    int arr[MAX];   // Array to store actual content
    int top[K];     // Array to store indexes of tops of stacks
    int next[MAX];  // Array to store next entry in all stacks and free list
    int free;       // Beginning index of free list

public:
    KStacks() {
        free = 0;
        for (int i = 0; i < K; i++)
            top[i] = -1;
        for (int i = 0; i < MAX - 1; i++)
            next[i] = i + 1;
        next[MAX - 1] = -1; // -1 is end of free list
    }

    bool isFull() { return (free == -1); }
    bool isEmpty(int sn) { return (top[sn] == -1); }

    void push(int item, int sn) {
        if (isFull()) {
            cout << "Stack Overflow (All stacks full)\n";
            return;
        }
        // sn is stack number (0-based index for K stacks)
        int i = free;        // get free index
        free = next[i];      // update free to next available

        next[i] = top[sn];   // update next to top of stack
        top[sn] = i;         // set new top for stack sn
        arr[i] = item;       // put the item
    }

    void pop(int sn) {
        if (isEmpty(sn)) {
            cout << "Stack Underflow (Stack " << sn << " is empty)\n";
            return;
        }
        int i = top[sn];
        top[sn] = next[i];       // change top to previous element
        next[i] = free;          // add this element to free list
        free = i;
        cout << "Popped element: " << arr[i] << endl;
    }

    void display(int sn) {
        if (isEmpty(sn)) {
            cout << "Stack " << sn << " is empty.\n";
            return;
        }
        cout << "Stack " << sn << " elements (from top to bottom): ";
        for (int i = top[sn]; i != -1; i = next[i])
            cout << arr[i] << " ";
        cout << endl;
    }
};

int main() {
    KStacks ks;
    int choice, st, val;

    do {
        cout << "\nMenu:\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Display a stack\n";
        cout << "4. Check Stack Overflow\n";
        cout << "5. Check Stack Underflow\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter stack number (0-" << K-1 << "): "; cin >> st;
                cout << "Enter value: "; cin >> val;
                ks.push(val, st);
                break;
            case 2:
                cout << "Enter stack number (0-" << K-1 << "): "; cin >> st;
                ks.pop(st);
                break;
            case 3:
                cout << "Enter stack number (0-" << K-1 << "): "; cin >> st;
                ks.display(st);
                break;
            case 4:
                if (ks.isFull())
                    cout << "Stack Overflow! The array is full.\n";
                else
                    cout << "Not full. Still space available.\n";
                break;
            case 5:
                cout << "Enter stack number (0-" << K-1 << "): "; cin >> st;
                if (ks.isEmpty(st))
                    cout << "Stack Underflow! Stack " << st << " is empty.\n";
                else
                    cout << "Stack " << st << " is not empty.\n";
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
