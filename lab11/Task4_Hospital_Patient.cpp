#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;

    Patient(int i, string n, int a, string d) {
        id = i;
        name = n;
        age = a;
        doctor = d;
    }
};

class HashTable {
    struct Node {
        Patient data;
        Node* next;

        Node(Patient p) : data(p), next(NULL) {}
    };

    Node* table[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++)
            table[i] = NULL;

        insert(401, "Patient401", 20, "Doctor1");
        insert(411, "Patient411", 25, "Doctor2");
        insert(421, "Patient421", 30, "Doctor3");
        insert(402, "Patient402", 22, "Doctor1");
        insert(412, "Patient412", 28, "Doctor2");
        insert(422, "Patient422", 35, "Doctor3");
        insert(403, "Patient403", 40, "Doctor1");
    }

    int hashFunction(int id) {
        return id % 10;
    }

    bool search(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id)
                return true;
            current = current->next;
        }
        return false;
    }

    void insert(int id, string name, int age, string doctor) {
        if (search(id)) {
            cout << "Patient ID already exists.\n";
            return;
        }

        int index = hashFunction(id);
        Node* newNode = new Node(Patient(id, name, age, doctor));
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Patient inserted successfully.\n";
    }

    void searchPatient(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "Patient ID: " << current->data.id
                     << "\nName: " << current->data.name
                     << "\nAge: " << current->data.age
                     << "\nDoctor: " << current->data.doctor << endl;
                return;
            }
            current = current->next;
        }
        cout << "Patient not found.\n";
    }

    void deletePatient(int id) {
        int index = hashFunction(id);
        Node* current = table[index];
        Node* previous = NULL;

        while (current != NULL) {
            if (current->data.id == id) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                cout << "Patient deleted successfully.\n";
                display();
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Patient not found.\n";
    }

    void updatePatient(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "Enter new name: ";
                cin >> ws;
                getline(cin, current->data.name);
                cout << "Enter new age: ";
                cin >> current->data.age;
                cout << "Enter assigned doctor's name: ";
                cin >> ws;
                getline(cin, current->data.doctor);
                cout << "Patient updated successfully.\n";
                display();
                return;
            }
            current = current->next;
        }
        cout << "Patient not found.\n";
    }

    void display() {
        cout << "\nPatient Records:\n";
        for (int i = 0; i < 10; i++) {
            Node* current = table[i];
            cout << i << ": ";
            while (current != NULL) {
                cout << "[" << current->data.id << ", "
                     << current->data.name << ", "
                     << current->data.age << ", "
                     << current->data.doctor << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }

    ~HashTable() {
        for (int i = 0; i < 10; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

int main() {
    HashTable patients;
    int choice, id, age;
    string name, doctor;

    do {
        cout << "\n1. Insert Patient\n2. Search Patient\n3. Delete Patient\n4. Update Patient\n5. Display Records\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter patient ID: ";
            cin >> id;
            cout << "Enter name: ";
            cin >> ws;
            getline(cin, name);
            cout << "Enter age: ";
            cin >> age;
            cout << "Enter doctor's name: ";
            cin >> ws;
            getline(cin, doctor);
            patients.insert(id, name, age, doctor);
            patients.display();
            break;

        case 2:
            cout << "Enter patient ID: ";
            cin >> id;
            patients.searchPatient(id);
            break;

        case 3:
            cout << "Enter patient ID: ";
            cin >> id;
            patients.deletePatient(id);
            break;

        case 4:
            cout << "Enter patient ID: ";
            cin >> id;
            patients.updatePatient(id);
            break;

        case 5:
            patients.display();
            break;

        case 0:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
