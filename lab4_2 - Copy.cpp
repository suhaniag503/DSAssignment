#include <iostream>
using namespace std;

struct PolyNode {
    int coeff;
    int exp;
    PolyNode* next;
    PolyNode(int c, int e) : coeff(c), exp(e), next(nullptr) {}
};

// Insert in decreasing order of exponent
void insertTerm(PolyNode*& head, int coeff, int exp) {
    if (coeff == 0) return;
    PolyNode* n = new PolyNode(coeff, exp);
    if (!head || exp > head->exp) {
        n->next = head;
        head = n;
        return;
    }
    PolyNode* curr = head;
    PolyNode* prev = nullptr;
    while (curr && curr->exp > exp) {
        prev = curr;
        curr = curr->next;
    }
    if (curr && curr->exp == exp) {
        curr->coeff += coeff;
        delete n; // Not needed
    } else {
        n->next = curr;
        if (prev) prev->next = n;
    }
}

// Display polynomial
void display(PolyNode* head) {
    if (!head) { cout << "0\n"; return; }
    while (head) {
        if (head->coeff > 0 && head != nullptr)
            cout << (head == nullptr ? "" : "+");
        cout << head->coeff << "x^" << head->exp;
        if (head->next && head->next->coeff > 0)
            cout << " + ";
        else if (head->next && head->next->coeff < 0)
            cout << " ";
        head = head->next;
    }
    cout << "\n";
}

// Add two polynomials
PolyNode* addPoly(PolyNode* a, PolyNode* b) {
    PolyNode* res = nullptr;
    PolyNode *pa = a, *pb = b;
    while (pa && pb) {
        if (pa->exp > pb->exp) {
            insertTerm(res, pa->coeff, pa->exp);
            pa = pa->next;
        } else if (pa->exp < pb->exp) {
            insertTerm(res, pb->coeff, pb->exp);
            pb = pb->next;
        } else {
            insertTerm(res, pa->coeff + pb->coeff, pa->exp);
            pa = pa->next;
            pb = pb->next;
        }
    }
    while (pa) {
        insertTerm(res, pa->coeff, pa->exp);
        pa = pa->next;
    }
    while (pb) {
        insertTerm(res, pb->coeff, pb->exp);
        pb = pb->next;
    }
    return res;
}

// Free the list
void cleanup(PolyNode* &head) {
    while(head) {
        PolyNode* t = head;
        head = head->next;
        delete t;
    }
}

int main() {
    PolyNode *poly1 = nullptr, *poly2 = nullptr, *sum = nullptr;
    int n, c, e;
    cout << "Enter number of terms in first polynomial: ";
    cin >> n;
    cout << "Enter terms as <coefficient> <exponent> (highest power first):\n";
    for(int i=0; i<n; ++i) {
        cin >> c >> e;
        insertTerm(poly1, c, e);
    }
    cout << "Enter number of terms in second polynomial: ";
    cin >> n;
    cout << "Enter terms as <coefficient> <exponent> (highest power first):\n";
    for(int i=0; i<n; ++i) {
        cin >> c >> e;
        insertTerm(poly2, c, e);
    }
    cout << "Polynomial 1: ";
    display(poly1);
    cout << "Polynomial 2: ";
    display(poly2);
    sum = addPoly(poly1, poly2);
    cout << "Sum: ";
    display(sum);

    cleanup(poly1);
    cleanup(poly2);
    cleanup(sum);
    return 0;
}
