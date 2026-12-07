#include <iostream>
#include <string>
using namespace std;

class Employee {
public:
    int id;
    string name;
    double salary;

    Employee(int i, string n, double s) {
        id = i;
        name = n;
        salary = s;
    }
};

class HashTable {
    struct Node {
        Employee data;
        Node* next;

        Node(Employee e) : data(e), next(NULL) {}
    };

    Node* table[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++)
            table[i] = NULL;

        insert(301, "Employee301", 30000);
        insert(311, "Employee311", 32000);
        insert(321, "Employee321", 34000);
        insert(302, "Employee302", 31000);
        insert(312, "Employee312", 33000);
        insert(322, "Employee322", 35000);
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

    void insert(int id, string name, double salary) {
        if (search(id)) {
            cout << "Employee ID already exists.\n";
            return;
        }

        int index = hashFunction(id);
        Node* newNode = new Node(Employee(id, name, salary));
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Employee inserted successfully.\n";
    }

    void searchEmployee(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "ID: " << current->data.id
                     << "\nName: " << current->data.name
                     << "\nSalary: " << current->data.salary << endl;
                return;
            }
            current = current->next;
        }
        cout << "Employee not found.\n";
    }

    void deleteEmployee(int id) {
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
                cout << "Employee deleted successfully.\n";
                display();
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Employee not found.\n";
    }

    void updateEmployee(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "Enter new name: ";
                cin >> ws;
                getline(cin, current->data.name);
                cout << "Enter new salary: ";
                cin >> current->data.salary;
                cout << "Employee updated successfully.\n";
                display();
                return;
            }
            current = current->next;
        }
        cout << "Employee not found.\n";
    }

    void display() {
        cout << "\nEmployee Records:\n";
        for (int i = 0; i < 10; i++) {
            Node* current = table[i];
            cout << i << ": ";
            while (current != NULL) {
                cout << "[" << current->data.id << ", "
                     << current->data.name << ", "
                     << current->data.salary << "] -> ";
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
    HashTable employees;
    int choice, id;
    string name;
    double salary;

    do {
        cout << "\n1. Insert Employee\n2. Search Employee\n3. Delete Employee\n4. Update Employee\n5. Display Records\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter employee ID: ";
            cin >> id;
            cout << "Enter name: ";
            cin >> ws;
            getline(cin, name);
            cout << "Enter salary: ";
            cin >> salary;
            employees.insert(id, name, salary);
            employees.display();
            break;

        case 2:
            cout << "Enter employee ID: ";
            cin >> id;
            employees.searchEmployee(id);
            break;

        case 3:
            cout << "Enter employee ID: ";
            cin >> id;
            employees.deleteEmployee(id);
            break;

        case 4:
            cout << "Enter employee ID: ";
            cin >> id;
            employees.updateEmployee(id);
            break;

        case 5:
            employees.display();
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
