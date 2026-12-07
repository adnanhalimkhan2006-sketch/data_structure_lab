#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    int id;
    string name;
    string department;

    Student(int i, string n, string d) {
        id = i;
        name = n;
        department = d;
    }
};

class HashTable {
    struct Node {
        Student data;
        Node* next;

        Node(Student s) : data(s), next(NULL) {}
    };

    Node* table[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++)
            table[i] = NULL;

        insert(105, "Student105", "BSCS");
        insert(115, "Student115", "BSCS");
        insert(125, "Student125", "BSIT");
        insert(135, "Student135", "BSIT");
        insert(106, "Student106", "BSCS");
        insert(116, "Student116", "BSDS");
        insert(126, "Student126", "BSDS");
    }

    int hashFunction(int id) {
        return id % 10;
    }

    void insert(int id, string name, string department) {
        if (search(id)) {
            cout << "Student ID already exists.\n";
            return;
        }

        int index = hashFunction(id);
        Node* newNode = new Node(Student(id, name, department));
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Student inserted successfully.\n";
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

    void searchStudent(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "ID: " << current->data.id
                     << "\nName: " << current->data.name
                     << "\nDepartment: " << current->data.department << endl;
                return;
            }
            current = current->next;
        }
        cout << "Student not found.\n";
    }

    void deleteStudent(int id) {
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
                cout << "Student deleted successfully.\n";
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Student not found.\n";
    }

    void updateStudent(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "Enter new name: ";
                cin >> ws;
                getline(cin, current->data.name);
                cout << "Enter new department: ";
                getline(cin, current->data.department);
                cout << "Student updated successfully.\n";
                return;
            }
            current = current->next;
        }
        cout << "Student not found.\n";
    }

    void display() {
        for (int i = 0; i < 10; i++) {
            Node* current = table[i];
            int count = 0;

            cout << i << ": ";
            while (current != NULL) {
                cout << current->data.id << "(" << current->data.name << ") -> ";
                count++;
                current = current->next;
            }
            cout << "NULL    Total students: " << count << endl;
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
    HashTable students;
    int choice, id;
    string name, department;

    do {
        cout << "\n1. Insert Student\n2. Search Student\n3. Delete Student\n4. Update Student\n5. Display Hash Table\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter student ID: ";
            cin >> id;
            cout << "Enter name: ";
            cin >> ws;
            getline(cin, name);
            cout << "Enter department: ";
            getline(cin, department);
            students.insert(id, name, department);
            break;

        case 2:
            cout << "Enter student ID: ";
            cin >> id;
            students.searchStudent(id);
            break;

        case 3:
            cout << "Enter student ID: ";
            cin >> id;
            students.deleteStudent(id);
            break;

        case 4:
            cout << "Enter student ID: ";
            cin >> id;
            students.updateStudent(id);
            break;

        case 5:
            students.display();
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
