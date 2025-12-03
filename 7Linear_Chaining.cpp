#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty {
    int id;
    string name;
    string department;
    int chain;
    bool occupied;

    Faculty() {
        id = -1;
        name = "";
        department = "";
        chain = -1;
        occupied = false;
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

        if (!table[index].occupied) {
            table[index].id = id;
            table[index].name = name;
            table[index].department = dept;
            table[index].occupied = true;
            cout << "Inserted " << name << " at index " << index << endl;
            return;
        }

        int existingHash = hashFunction(table[index].id);

        if (existingHash == index) {
            int newIndex = (index + 1) % TABLE_SIZE;
            while (table[newIndex].occupied && newIndex != index)
                newIndex = (newIndex + 1) % TABLE_SIZE;

            if (newIndex == index) {
                cout << "Hash table full. Cannot insert " << name << endl;
                return;
            }

            table[newIndex].id = id;
            table[newIndex].name = name;
            table[newIndex].department = dept;
            table[newIndex].occupied = true;

            int temp = index;
            while (table[temp].chain != -1)
                temp = table[temp].chain;

            table[temp].chain = newIndex;

            cout << "Inserted " << name << " at index " << newIndex << " (chained to " << temp << ")" << endl;
        }

        else {
            Faculty tempFaculty = table[index]; 
            table[index].id = id;
            table[index].name = name;
            table[index].department = dept;
            table[index].occupied = true;
            table[index].chain = -1;
            cout << "Replaced displaced record. Inserted " << name << " at index " << index << endl;

            int prevIndex = existingHash;
            while (table[prevIndex].chain != index && table[prevIndex].chain != -1)
                prevIndex = table[prevIndex].chain;

            if (table[prevIndex].chain == index)
                table[prevIndex].chain = tempFaculty.chain;

            insert(tempFaculty.id, tempFaculty.name, tempFaculty.department);
        }
    }

    void search(int id) {
        int index = hashFunction(id);
        if (!table[index].occupied) {
            cout << "\nFaculty not found.\n";
            return;
        }

        int temp = index;
        while (temp != -1) {
            if (table[temp].id == id) {
                cout << "\nFaculty Found:\n";
                cout << "ID: " << table[temp].id << endl;
                cout << "Name: " << table[temp].name << endl;
                cout << "Department: " << table[temp].department << endl;
                return;
            }
            temp = table[temp].chain;
        }
        cout << "\nFaculty not found.\n";
    }

    void display() {
        cout << "\nFaculty Database (Hash Table):\n";
        cout << "Index\tID\tName\t\tDepartment\tChain\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i].occupied)
                cout << i << "\t" << table[i].id << "\t" << table[i].name << "\t\t"
                     << table[i].department << "\t\t" << table[i].chain << endl;
            else
                cout << i << "\t--\t--\t\t--\t\t" << table[i].chain << endl;
        }
    }
};

int main() {
    HashTable ht;
    ht.insert(101, "Dr. Sharma", "Computer");
    ht.insert(111, "Prof. Patel", "IT");
    ht.insert(121, "Dr. Deshmukh", "Mechanical");
    ht.insert(102, "Prof. Singh", "Civil");
    ht.insert(112, "Dr. Kulkarni", "Electrical");

    ht.display();

    int fid;
    cout << "\nEnter Faculty ID to search: ";
    cin >> fid;
    ht.search(fid);

    return 0;
}
