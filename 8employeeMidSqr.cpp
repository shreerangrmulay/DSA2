#include <iostream>
#include <string>
#include <cmath>
using namespace std;

const int TABLE_SIZE = 10;

struct Employee {
    int id;
    string name;
    string department;
    bool occupied;

    Employee() {
        id = -1;
        name = "";
        department = "";
        occupied = false;
    }
};

class HashTable {
private:
    Employee table[TABLE_SIZE];

    int midSquareHash(int key) {
        long long square = (long long)key * key;
        string sqStr = to_string(square);

        int len = sqStr.length();
        int mid = len / 2;

        string midDigits;
        if (len >= 2)
            midDigits = sqStr.substr(max(0, mid - 1), 2);
        else
            midDigits = sqStr;

        int midValue = stoi(midDigits);
        return midValue % TABLE_SIZE;
    }

public:
    void insert(int id, string name, string dept) {
        int index = midSquareHash(id);
        int startIndex = index;

        while (table[index].occupied) {
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex) {
                cout << "Hash table full. Cannot insert " << name << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].department = dept;
        table[index].occupied = true;

        cout << "Inserted " << name << " (ID: " << id << ") at index " << index << endl;
    }

    void search(int id) {
        int index = midSquareHash(id);
        int startIndex = index;

        while (table[index].occupied) {
            if (table[index].id == id) {
                cout << "\nEmployee Found!\n";
                cout << "ID: " << table[index].id << endl;
                cout << "Name: " << table[index].name << endl;
                cout << "Department: " << table[index].department << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex)
                break;
        }

        cout << "\nEmployee not found.\n";
    }

    void display() {
        cout << "\nEmployee Database (Hash Table):\n";
        cout << "Index\tID\tName\t\tDepartment\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].occupied)
                cout << i << "\t" << table[i].id << "\t" << table[i].name << "\t\t" << table[i].department << endl;
            else
                cout << i << "\t--\t--\t\t--\n";
        }
    }
};

int main() {
    HashTable ht;
    ht.insert(101, "Alice", "HR");
    ht.insert(222, "Bob", "Finance");
    ht.insert(333, "Charlie", "IT");
    ht.insert(444, "David", "Sales");
    ht.insert(555, "Eva", "Admin");

    ht.display();

    int searchId;
    cout << "\nEnter Employee ID to search: ";
    cin >> searchId;
    ht.search(searchId);

    return 0;
}
