#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty {
    int id;
    string name;
    string department;
    Faculty() {
        id = -1;
        name = "";
        department = "";
    }
};

class HashTable {
private:
    Faculty table[TABLE_SIZE];

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    void insert(int id, string name, string dept) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].id != -1 && table[index].id != id) {
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex) {
                cout << "Hash Table Full. Cannot insert record.\n";
                return;
            }
        }

        table[index].id = id;
        table[index].name = name;
        table[index].department = dept;
        cout << "Inserted: " << name << " (ID: " << id << ") at index " << index << endl;
    }

    void search(int id) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].id != -1) {
            if (table[index].id == id) {
                cout << "\nFaculty Found:\n";
                cout << "ID: " << table[index].id << endl;
                cout << "Name: " << table[index].name << endl;
                cout << "Department: " << table[index].department << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex)
                break;
        }
        cout << "\nFaculty not found.\n";
    }

    void display() {
        cout << "\nFaculty Database (Hash Table):\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].id != -1)
                cout << i << " --> [ID: " << table[i].id << ", Name: " << table[i].name
                     << ", Dept: " << table[i].department << "]\n";
            else
                cout << i << " --> Empty\n";
        }
    }
};

int main() {
    HashTable ht;
    ht.insert(101, "Dr. Sharma", "Computer Engg");
    ht.insert(111, "Prof. Patel", "IT");
    ht.insert(121, "Dr. Deshmukh", "Mechanical");
    ht.insert(131, "Prof. Singh", "Civil");
    ht.insert(141, "Dr. Kulkarni", "Electrical");

    ht.display();

    int fid;
    cout << "\nEnter Faculty ID to search: ";
    cin >> fid;
    ht.search(fid);

    return 0;
}
