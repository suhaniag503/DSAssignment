#include <iostream>
using namespace std;

struct Node {
    int price;
    Node* next;
    Node(int p): price(p), next(nullptr) {}
};

class StockPriceStack {
    Node* top;
public:
    StockPriceStack(): top(nullptr) {}

    void record(int price) {
        Node* n = new Node(price);
        n->next = top;
        top = n;
    }

    bool remove(int &removedPrice) {
        if (!top) {
            return false;
        }
        Node* temp = top;
        removedPrice = temp->price;
        top = top->next;
        delete temp;
        return true;
    }

    bool latest(int &latestPrice) {
        if (!top) return false;
        latestPrice = top->price;
        return true;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void displayHistory() {
        cout << "Stock Price History (most recent first): ";
        Node* temp = top;
        while (temp) {
            cout << temp->price << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    ~StockPriceStack() {
        while (top) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

int main() {
    StockPriceStack tracker;
    int ch, price, result;
    do {
        cout << "\nMenu:\n";
        cout << "1. Record new price\n";
        cout << "2. Remove latest price\n";
        cout << "3. Show latest price\n";
        cout << "4. Display price history\n";
        cout << "5. Check if price log is empty\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;
        switch(ch) {
            case 1:
                cout << "Enter price: ";
                cin >> price;
                tracker.record(price);
                break;
            case 2:
                if (tracker.remove(result))
                    cout << "Removed latest price: " << result << endl;
                else
                    cout << "No prices to remove.\n";
                break;
            case 3:
                if (tracker.latest(result))
                    cout << "Most recent price is: " << result << endl;
                else
                    cout << "No prices recorded yet.\n";
                break;
            case 4:
                tracker.displayHistory();
                break;
            case 5:
                if (tracker.isEmpty())
                    cout << "No prices recorded.\n";
                else
                    cout << "There are stock prices in history.\n";
                break;
            case 0:
                cout << "Exiting stock price tracker.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (ch != 0);

    return 0;
}
