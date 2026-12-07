#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;

    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
    }
};

class HashTable {
    struct Node {
        Book data;
        Node* next;

        Node(Book b) : data(b), next(NULL) {}
    };

    Node* table[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++)
            table[i] = NULL;

        insert(201, "Book201", "Author1");
        insert(211, "Book211", "Author2");
        insert(221, "Book221", "Author3");
        insert(202, "Book202", "Author1");
        insert(212, "Book212", "Author2");
        insert(222, "Book222", "Author3");
        insert(203, "Book203", "Author1");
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

    void insert(int id, string title, string author) {
        if (search(id)) {
            cout << "Book ID already exists.\n";
            return;
        }

        int index = hashFunction(id);
        Node* newNode = new Node(Book(id, title, author));
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Book inserted successfully.\n";
    }

    void searchBook(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "Book ID: " << current->data.id
                     << "\nTitle: " << current->data.title
                     << "\nAuthor: " << current->data.author << endl;
                return;
            }
            current = current->next;
        }
        cout << "Book not found.\n";
    }

    void deleteBook(int id) {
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
                cout << "Book deleted successfully.\n";
                display();
                return;
            }
            previous = current;
            current = current->next;
        }
        cout << "Book not found.\n";
    }

    void updateBook(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->data.id == id) {
                cout << "Enter new title: ";
                cin >> ws;
                getline(cin, current->data.title);
                cout << "Enter new author: ";
                getline(cin, current->data.author);
                cout << "Book updated successfully.\n";
                display();
                return;
            }
            current = current->next;
        }
        cout << "Book not found.\n";
    }

    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < 10; i++) {
            Node* current = table[i];
            cout << i << ": ";
            while (current != NULL) {
                cout << current->data.id << " (" << current->data.title
                     << ", " << current->data.author << ") -> ";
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
    HashTable books;
    int choice, id;
    string title, author;

    do {
        cout << "\n1. Insert Book\n2. Search Book\n3. Delete Book\n4. Update Book\n5. Display Hash Table\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter book ID: ";
            cin >> id;
            cout << "Enter title: ";
            cin >> ws;
            getline(cin, title);
            cout << "Enter author: ";
            getline(cin, author);
            books.insert(id, title, author);
            books.display();
            break;

        case 2:
            cout << "Enter book ID: ";
            cin >> id;
            books.searchBook(id);
            break;

        case 3:
            cout << "Enter book ID: ";
            cin >> id;
            books.deleteBook(id);
            break;

        case 4:
            cout << "Enter book ID: ";
            cin >> id;
            books.updateBook(id);
            break;

        case 5:
            books.display();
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
