#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Student {
    int rollNo;
    string name;
    float marks;
    bool occupied;
    bool deleted;

    Student() {
        rollNo = -1;
        name = "";
        marks = 0.0;
        occupied = false;
        deleted = false;
    }
};

class HashTable {
private:
    Student table[TABLE_SIZE];

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    void insert(int roll, string name, float marks) {
        int index = hashFunction(roll);
        int startIndex = index;

        while (table[index].occupied && !table[index].deleted) {
            if (table[index].rollNo == roll) {
                cout << "Student with Roll No " << roll << " already exists.\n";
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex) {
                cout << "Hash table full. Cannot insert record.\n";
                return;
            }
        }

        table[index].rollNo = roll;
        table[index].name = name;
        table[index].marks = marks;
        table[index].occupied = true;
        table[index].deleted = false;
        cout << "Inserted: " << name << " (Roll No: " << roll << ") at index " << index << endl;
    }

    void search(int roll) {
        int index = hashFunction(roll);
        int startIndex = index;

        while (table[index].occupied) {
            if (!table[index].deleted && table[index].rollNo == roll) {
                cout << "\nStudent Found:\n";
                cout << "Roll No: " << table[index].rollNo << endl;
                cout << "Name: " << table[index].name << endl;
                cout << "Marks: " << table[index].marks << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex)
                break;
        }

        cout << "\nStudent not found.\n";
    }

    void deleteRecord(int roll) {
        int index = hashFunction(roll);
        int startIndex = index;

        while (table[index].occupied) {
            if (!table[index].deleted && table[index].rollNo == roll) {
                table[index].deleted = true;
                cout << "Deleted student with Roll No: " << roll << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex)
                break;
        }

        cout << "Record not found. Cannot delete.\n";
    }

    void display() {
        cout << "\nStudent Database (Hash Table):\n";
        cout << "Index\tRoll No\tName\t\tMarks\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].occupied && !table[i].deleted)
                cout << i << "\t" << table[i].rollNo << "\t" << table[i].name << "\t\t" << table[i].marks << endl;
            else
                cout << i << "\t--\t--\t\t--\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice;
    while (true) {
        cout << "\n--- Student Database Menu ---\n";
        cout << "1. Insert Record\n";
        cout << "2. Search Record\n";
        cout << "3. Delete Record\n";
        cout << "4. Display Table\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int roll;
            string name;
            float marks;
            cout << "Enter Roll No: ";
            cin >> roll;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Marks: ";
            cin >> marks;
            ht.insert(roll, name, marks);
        }
        else if (choice == 2) {
            int roll;
            cout << "Enter Roll No to search: ";
            cin >> roll;
            ht.search(roll);
        }
        else if (choice == 3) {
            int roll;
            cout << "Enter Roll No to delete: ";
            cin >> roll;
            ht.deleteRecord(roll);
        }
        else if (choice == 4) {
            ht.display();
        }
        else if (choice == 5) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
