#include <iostream>
#include <cstring>
using namespace std;

const int MAX = 5; // Maximum number of orders

struct Order {
    int order_no;
    char customer_name[50];
    char pizza_type[30];
};

class PizzaParlour {
    Order orders[MAX];
    int front, rear, count;
    int nextOrderNumber;
public:
    PizzaParlour() {
        front = 0;
        rear = -1;
        count = 0;
        nextOrderNumber = 1;
    }

    bool isFull() { return count == MAX; }
    bool isEmpty() { return count == 0; }

    void placeOrder() {
        if (isFull()) {
            cout << "Sorry, parlour is FULL. No new orders can be placed.\n";
            return;
        }
        rear = (rear + 1) % MAX;
        orders[rear].order_no = nextOrderNumber;

        cin.ignore(); // Clear the buffer before getline
        cout << "Enter customer name: ";
        cin.getline(orders[rear].customer_name, 50);

        cout << "Choose Pizza Type:\n";
        cout << "1. Margherita\n";
        cout << "2. Cheese\n";
        cout << "3. Veg Supreme\n";
        cout << "4. Pepperoni\n";
        cout << "5. Paneer\n";
        cout << "Enter your choice (number): ";
        int pChoice;
        cin >> pChoice;

        switch (pChoice) {
            case 1: strcpy(orders[rear].pizza_type, "Margherita"); break;
            case 2: strcpy(orders[rear].pizza_type, "Cheese"); break;
            case 3: strcpy(orders[rear].pizza_type, "Veg Supreme"); break;
            case 4: strcpy(orders[rear].pizza_type, "Pepperoni"); break;
            case 5: strcpy(orders[rear].pizza_type, "Paneer"); break;
            default: strcpy(orders[rear].pizza_type, "Unknown"); break;
        }

        cout << "Order placed! Order number is " << nextOrderNumber << ".\n";
        nextOrderNumber++;
        count++;
    }

    void serveOrder() {
        if (isEmpty()) {
            cout << "No orders to serve!\n";
            return;
        }
        cout << "Serving Order No: " << orders[front].order_no << ", Customer: "
             << orders[front].customer_name << ", Pizza: "
             << orders[front].pizza_type << endl;
        front = (front + 1) % MAX;
        count--;
    }

    void displayOrders() {
        if (isEmpty()) {
            cout << "No pending orders.\n";
            return;
        }
        cout << "Pending Orders:\n";
        int i = front, c = 0;
        while (c < count) {
            cout << "Order No: " << orders[i].order_no << ", Customer: "
                 << orders[i].customer_name << ", Pizza: "
                 << orders[i].pizza_type << endl;
            i = (i + 1) % MAX;
            c++;
        }
    }
};

int main() {
    PizzaParlour parlour;
    int choice;
    do {
        cout << "\n====== Pizza Parlour Menu ======\n";
        cout << "1. Place Order\n";
        cout << "2. Serve Order\n";
        cout << "3. Display Orders\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                parlour.placeOrder();
                break;
            case 2:
                parlour.serveOrder();
                break;
            case 3:
                parlour.displayOrders();
                break;
            case 4:
                cout << "Exiting. Enjoy your pizza!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
