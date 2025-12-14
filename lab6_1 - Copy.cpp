#include <iostream>
using namespace std;

const int MAX_DOCTORS = 20;
const int MAX_PATIENTS = 50;

// Structure for Patient
struct Patient {
    char name[50];
    int age;
};

// Structure for Doctor
struct Doctor {
    char name[50];
};

int main() {
    Patient patients[MAX_PATIENTS];
    Doctor doctors[MAX_DOCTORS];

    int numDoctors = 0, numPatients = 0;
    int assigned = 0;

    int choice;
    do {
        cout << "\n******** Clinic Menu ********\n";
        cout << "1. Add Doctor\n";
        cout << "2. Patient Check-in\n";
        cout << "3. Assign Patients to Doctors\n";
        cout << "4. Display Assigned Patients\n";
        cout << "5. Display Waiting List\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                if (numDoctors < MAX_DOCTORS) {
                    cout << "Enter Doctor Name: ";
                    cin >> doctors[numDoctors].name;
                    numDoctors++;
                } else {
                    cout << "Maximum doctors reached.\n";
                }
                break;
            case 2:
                if (numPatients < MAX_PATIENTS) {
                    cout << "Enter Patient Name: ";
                    cin >> patients[numPatients].name;
                    cout << "Enter Patient Age: ";
                    cin >> patients[numPatients].age;
                    numPatients++;
                } else {
                    cout << "Maximum patients reached.\n";
                }
                break;
            case 3:
                if (assigned >= numPatients || assigned >= numDoctors) {
                    cout << "No unassigned patients or free doctors.\n";
                } else {
                    int toAssign = (numDoctors - assigned < numPatients - assigned) ? numDoctors - assigned : numPatients - assigned;
                    for (int i = 0; i < toAssign; ++i) {
                        cout << "Assigning Patient: " << patients[assigned].name 
                             << " (Age " << patients[assigned].age << ") to Doctor: " 
                             << doctors[assigned].name << endl;
                        assigned++;
                    }
                    if (toAssign == 0)
                        cout << "No new assignments possible.\n";
                }
                break;
            case 4:
                if (assigned == 0)
                    cout << "No patients have been assigned yet.\n";
                else {
                    cout << "Assigned Patients:\n";
                    for (int i = 0; i < assigned; ++i) {
                        cout << "Patient: " << patients[i].name 
                             << " (Age " << patients[i].age << ") to Doctor: " 
                             << doctors[i].name << endl;
                    }
                }
                break;
            case 5:
                if (assigned < numPatients) {
                    cout << "Waiting List:\n";
                    for (int i = assigned; i < numPatients; ++i) {
                        cout << "Patient: " << patients[i].name 
                             << " (Age " << patients[i].age << ")\n";
                    }
                } else {
                    cout << "No patients in waiting list.\n";
                }
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice! Enter again.\n";
        }
    } while (choice != 6);

    return 0;
}
