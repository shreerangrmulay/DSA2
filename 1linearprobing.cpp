#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

class HashEntry {
public:
    int key;
    string value;

    HashEntry(int k, string v) {
        key = k;
        value = v;
    }
};

class HashTable {
private:
    HashEntry* table[TABLE_SIZE];

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = nullptr;
    }

    // Hash function
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    // Insert key-value pair
    void insert(int key, string value) {
        int index = hashFunction(key);
        int startIndex = index; // to detect full table

        while (table[index] != nullptr && table[index]->key != key) {
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex) {
                cout << "Hash table is full!\n";
                return;
            }
        }

        table[index] = new HashEntry(key, value);
        cout << "Inserted (" << key << ", " << value << ") at index " << index << endl;
    }

    // Search key
    string search(int key) {
        int index = hashFunction(key);
        int startIndex = index;

        while (table[index] != nullptr) {
            if (table[index]->key == key)
                return table[index]->value;
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex)
                break;
        }
        return "Not Found";
    }

    // Delete key
    void remove(int key) {
        int index = hashFunction(key);
        int startIndex = index;

        while (table[index] != nullptr) {
            if (table[index]->key == key) {
                delete table[index];
                table[index] = nullptr;
                cout << "Deleted key " << key << " from index " << index << endl;
                return;
            }
            index = (index + 1) % TABLE_SIZE;
            if (index == startIndex)
                break;
        }
        cout << "Key not found!\n";
    }

    // Display the table
    void display() {
        cout << "\nHash Table Contents:\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i] != nullptr)
                cout << i << " --> (" << table[i]->key << ", " << table[i]->value << ")\n";
            else
                cout << i << " --> Empty\n";
        }
    }
};

int main() {
    HashTable ht;
    ht.insert(1, "Apple");
    ht.insert(11, "Mango");
    ht.insert(21, "Banana");
    ht.insert(31, "Cherry");

    ht.display();

    cout << "\nSearch key 21: " << ht.search(21) << endl;
    cout << "Search key 5: " << ht.search(5) << endl;

    ht.remove(11);
    ht.display();

    return 0;
}
