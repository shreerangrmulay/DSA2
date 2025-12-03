#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string company;
    bool placed;
    bool occupied;
    bool deleted;

    Student() {
        rollNo = -1;
        name = "";
        company = "";
        placed = false;
        occupied = false;
        deleted = false;
    }
};

class PlacementPortal {
private:
    vector<Student> table;
    int size;
    int count;
    const double LOAD_FACTOR_LIMIT = 0.7;

    int hash1(int key) const {
        return key % size;
    }

    int hash2(int key) const {
        return 7 - (key % 7); 
    }

    void rehash() {
        vector<Student> oldTable = table;
        size *= 2;
        table.clear();
        table.resize(size);
        count = 0;

        for (auto &s : oldTable) {
            if (s.occupied && !s.deleted)
                insert(s.rollNo, s.name, s.company, s.placed);
        }

        cout << "\n[Rehashing done] -> New table size: " << size << endl;
    }

public:
    PlacementPortal(int initialSize = 10) {
        size = initialSize;
        count = 0;
        table.resize(size);
    }

    void insert(int roll, string name, string company, bool placed) {
        if ((double)count / size > LOAD_FACTOR_LIMIT) {
            rehash();
        }

        int index = hash1(roll);
        int step = hash2(roll);
        int startIndex = index;

        while (table[index].occupied && !table[index].deleted) {
            if (table[index].rollNo == roll) {
                cout << "Record already exists for Roll No " << roll << ".\n";
                return;
            }
            index = (index + step) % size;
            if (index == startIndex) {
                cout << "Table full. Cannot insert record.\n";
                return;
            }
        }

        table[index].rollNo = roll;
        table[index].name = name;
        table[index].company = company;
        table[index].placed = placed;
        table[index].occupied = true;
        table[index].deleted = false;
        count++;

        cout << "Inserted: " << name << " (Roll No: " << roll << ") at index " << index << endl;
    }

    void search(int roll) {
        int index = hash1(roll);
        int step = hash2(roll);
        int startIndex = index;

        while (table[index].occupied) {
            if (!table[index].deleted && table[index].rollNo == roll) {
                cout << "\nStudent Found:\n";
                cout << "Roll No: " << table[index].rollNo << endl;
                cout << "Name: " << table[index].name << endl;
                cout << "Company: " << table[index].company << endl;
                cout << "Placed: " << (table[index].placed ? "Yes" : "No") << endl;
                return;
            }
            index = (index + step) % size;
            if (index == startIndex)
                break;
        }

        cout << "\nStudent not found.\n";
    }

    void deleteRecord(int roll) {
        int index = hash1(roll);
        int step = hash2(roll);
        int startIndex = index;

        while (table[index].occupied) {
            if (!table[index].deleted && table[index].rollNo == roll) {
                table[index].deleted = true;
                cout << "Deleted student record with Roll No: " << roll << endl;
                count--;
                return;
            }
            index = (index + step) % size;
            if (index == startIndex)
                break;
        }

        cout << "Record not found. Cannot delete.\n";
    }

    void display() {
        cout << "\n--- College Placement Records (Hash Table) ---\n";
        cout << "Index\tRoll No\tName\t\tCompany\t\tPlaced\n";
        for (int i = 0; i < size; i++) {
            if (table[i].occupied && !table[i].deleted) {
                cout << i << "\t" << table[i].rollNo << "\t" << table[i].name << "\t\t"
                     << table[i].company << "\t\t" << (table[i].placed ? "Yes" : "No") << endl;
            } else {
                cout << i << "\t--\t--\t\t--\t\t--\n";
            }
        }
    }
};

int main() {
    PlacementPortal portal;
    int choice;

    while (true) {
        cout << "\n--- Smart College Placement Portal ---\n";
        cout << "1. Insert Record\n";
        cout << "2. Search Record\n";
        cout << "3. Delete Record\n";
        cout << "4. Display All\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int roll;
            string name, company;
            char placedChar;
            bool placed;

            cout << "Enter Roll No: ";
            cin >> roll;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Company: ";
            cin >> company;
            cout << "Placed (y/n): ";
            cin >> placedChar;
            placed = (placedChar == 'y' || placedChar == 'Y');

            portal.insert(roll, name, company, placed);
        } 
        else if (choice == 2) {
            int roll;
            cout << "Enter Roll No to search: ";
            cin >> roll;
            portal.search(roll);
        } 
        else if (choice == 3) {
            int roll;
            cout << "Enter Roll No to delete: ";
            cin >> roll;
            portal.deleteRecord(roll);
        } 
        else if (choice == 4) {
            portal.display();
        } 
        else if (choice == 5) {
            cout << "Exiting...\n";
            break;
        } 
        else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}