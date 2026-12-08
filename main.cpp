#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

// STEP 1: Store the information for one student.
struct Student {
    string id;
    string name;
    string department;
    int year;
    double gpa;
};

// STEP 2: A node stores one student and two links.
struct Node {
    Student data;
    Node* next;
    Node* prev;
};

// STEP 3: Manage all student nodes in a doubly linked list.
class StudentList {
private:
    Node* head; // First node
    Node* tail; // Last node

    // Find a node by student ID. Return nullptr if not found.
    Node* findNode(const string& id) const {
        Node* current = head;

        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    // Check whether an ID is already used.
    bool idExists(const string& id) const {
        return findNode(id) != nullptr;
    }

public:
    // Read a complete student record (called by main()).
    Student inputStudent() const {
        Student s;

        cout << "Enter student ID: ";
        getline(cin, s.id);

        cout << "Enter full name: ";
        getline(cin, s.name);

        cout << "Enter department: ";
        getline(cin, s.department);

        cout << "Enter year of study: ";
        cin >> s.year;

        cout << "Enter GPA: ";
        cin >> s.gpa;

        // Remove the leftover newline so the next getline works.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return s;
    }

    // Print one student record.
    void printStudent(const Student& s) const {
        cout << "Student ID: " << s.id << '\n';
        cout << "Name: " << s.name << '\n';
        cout << "Department: " << s.department << '\n';
        cout << "Year: " << s.year << '\n';
        cout << "GPA: " << fixed << setprecision(2) << s.gpa << '\n';
        cout << "-----------------------------\n";
    }

public:
    // STEP 4: Start with an empty list.
    StudentList() {
        head = nullptr;
        tail = nullptr;
    }

    // STEP 5: Add a student at the beginning.
    void addBeginning(const Student& s) {
        if (idExists(s.id)) {
            cout << "Duplicate ID! Student not added.\n";
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;
        newNode->prev = nullptr;
        newNode->next = head;

        if (head == nullptr) {
            // The list was empty; this node is both first and last.
            tail = newNode;
        } else {
            head->prev = newNode;
        }

        head = newNode;
        cout << "Student added at the beginning.\n";
    }

    // STEP 6: Add a student at the end.
    void addEnd(const Student& s) {
        if (idExists(s.id)) {
            cout << "Duplicate ID! Student not added.\n";
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;
        newNode->next = nullptr;
        newNode->prev = tail;

        if (tail == nullptr) {
            // The list was empty.
            head = newNode;
        } else {
            tail->next = newNode;
        }

        tail = newNode;
        cout << "Student added at the end.\n";
    }

    // STEP 7: Insert at a position (positions start from 1).
    void insertPosition(const Student& s, int position) {
        if (idExists(s.id)) {
            cout << "Duplicate ID! Student not added.\n";
            return;
        }

        int total = countStudents();
        if (position < 1 || position > total + 1) {
            cout << "Invalid position.\n";
            return;
        }

        if (position == 1) {
            addBeginning(s);
            return;
        }

        if (position == total + 1) {
            addEnd(s);
            return;
        }

        Node* current = head;
        for (int i = 1; i < position; i++) {
            current = current->next;
        }

        Node* newNode = new Node;
        newNode->data = s;

        // Connect the new node between current->prev and current.
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;

        cout << "Student inserted successfully.\n";
    }

    // STEP 8: Display from the first node to the last node.
    void displayForward() const {
        if (head == nullptr) {
            cout << "No student records found.\n";
            return;
        }

        Node* current = head;
        while (current != nullptr) {
            printStudent(current->data);
            current = current->next;
        }
    }

    // STEP 9: Display from the last node to the first node.
    void displayBackward() const {
        if (tail == nullptr) {
            cout << "No student records found.\n";
            return;
        }

        Node* current = tail;
        while (current != nullptr) {
            printStudent(current->data);
            current = current->prev;
        }
    }

    // STEP 10: Search for a student using the ID.
    void searchStudent(const string& id) const {
        Node* result = findNode(id);

        if (result == nullptr) {
            cout << "Student not found.\n";
        } else {
            cout << "Student found:\n";
            printStudent(result->data);
        }
    }

    // STEP 11: Update an existing student's information.
    void updateStudent(const string& id) {
        Node* current = findNode(id);

        if (current == nullptr) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter new full name: ";
        getline(cin, current->data.name);

        cout << "Enter new department: ";
        getline(cin, current->data.department);

        cout << "Enter new year: ";
        cin >> current->data.year;

        cout << "Enter new GPA: ";
        cin >> current->data.gpa;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Student updated successfully.\n";
    }

    // STEP 12: Delete a student using the ID.
    void deleteStudent(const string& id) {
        Node* current = findNode(id);

        if (current == nullptr) {
            cout << "Student not found.\n";
            return;
        }

        // Join the previous node to the next node.
        if (current->prev != nullptr) {
            current->prev->next = current->next;
        } else {
            head = current->next; // The first node is being deleted.
        }

        if (current->next != nullptr) {
            current->next->prev = current->prev;
        } else {
            tail = current->prev; // The last node is being deleted.
        }

        delete current; // Free the removed node's memory.
        cout << "Student deleted successfully.\n";
    }

    // STEP 13: Count the nodes in the list.
    int countStudents() const {
        int count = 0;
        Node* current = head;

        while (current != nullptr) {
            count++;
            current = current->next;
        }

        return count;
    }

    // STEP 14: Release every node when the list is destroyed.
    ~StudentList() {
        Node* current = head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
};

// STEP 15: Main function displays the menu and calls list operations.
int main() {
    StudentList list;
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add student at beginning\n";
        cout << "2. Add student at end\n";
        cout << "3. Insert student at position\n";
        cout << "4. Display students forward\n";
        cout << "5. Display students backward\n";
        cout << "6. Search student\n";
        cout << "7. Update student\n";
        cout << "8. Delete student\n";
        cout << "9. Count students\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                Student s = list.inputStudent();
                list.addBeginning(s);
                break;
            }
            case 2: {
                Student s = list.inputStudent();
                list.addEnd(s);
                break;
            }
            case 3: {
                Student s = list.inputStudent();
                int position;
                cout << "Enter position: ";
                cin >> position;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                list.insertPosition(s, position);
                break;
            }
            case 4:
                list.displayForward();
                break;
            case 5:
                list.displayBackward();
                break;
            case 6: {
                string id;
                cout << "Enter student ID to search: ";
                getline(cin, id);
                list.searchStudent(id);
                break;
            }
            case 7: {
                string id;
                cout << "Enter student ID to update: ";
                getline(cin, id);
                list.updateStudent(id);
                break;
            }
            case 8: {
                string id;
                cout << "Enter student ID to delete: ";
                getline(cin, id);
                list.deleteStudent(id);
                break;
            }
            case 9:
                cout << "Total students: " << list.countStudents() << '\n';
                break;
            case 0:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
