#include <iostream>
#include <list>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

class HashTable {
private:
    list<pair<int, string>> table[TABLE_SIZE];

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    void insert(int key, string value) {
        int index = hashFunction(key);

        for (auto &pair : table[index]) {
            if (pair.first == key) {
                pair.second = value;
                cout << "Updated key " << key << " with value " << value << " at index " << index << endl;
                return;
            }
        }

        table[index].push_back(make_pair(key, value));
        cout << "Inserted (" << key << ", " << value << ") at index " << index << endl;
    }

    string search(int key) {
        int index = hashFunction(key);

        for (auto &pair : table[index]) {
            if (pair.first == key)
                return pair.second;
        }
        return "Not Found";
    }

    void remove(int key) {
        int index = hashFunction(key);

        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->first == key) {
                table[index].erase(it);
                cout << "Deleted key " << key << " from index " << index << endl;
                return;
            }
        }
        cout << "Key not found!\n";
    }

    void display() {
        cout << "\nHash Table Contents:\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << i << " --> ";
            for (auto &pair : table[i]) {
                cout << "(" << pair.first << ", " << pair.second << ") --> ";
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(1, "Apple");
    ht.insert(11, "Mango");
    ht.insert(21, "Banana");
    ht.insert(5, "Cherry");
    ht.insert(15, "Peach");

    ht.display();

    cout << "\nSearch key 21: " << ht.search(21) << endl;
    cout << "Search key 99: " << ht.search(99) << endl;

    ht.remove(11);
    ht.display();

    return 0;
}
