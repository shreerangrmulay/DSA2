#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Node {
    int key;
    string value;
    Node* next;

    Node(int k, string v) {
        key = k;
        value = v;
        next = nullptr;
    }
};

class HashTable {
private:
    Node* table[TABLE_SIZE];

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = nullptr;
    }

    void insert(int key, string value) {
        int index = hashFunction(key);
        Node* newNode = new Node(key, value);

        if (table[index] == nullptr) {
            table[index] = newNode;
            cout << "Inserted (" << key << ", " << value << ") at index " << index << endl;
        } else {
            Node* temp = table[index];
            while (temp->next != nullptr) {
                if (temp->key == key) {  
                    temp->value = value;
                    cout << "Updated key " << key << " with new value " << value << endl;
                    delete newNode;
                    return;
                }
                temp = temp->next;
            }
            temp->next = newNode;
            cout << "Collision occurred. Added (" << key << ", " << value << ") at index " << index << endl;
        }
    }

    string search(int key) {
        int index = hashFunction(key);
        Node* temp = table[index];

        while (temp != nullptr) {
            if (temp->key == key)
                return temp->value;
            temp = temp->next;
        }
        return "Not Found";
    }

    void remove(int key) {
        int index = hashFunction(key);
        Node* temp = table[index];
        Node* prev = nullptr;

        while (temp != nullptr && temp->key != key) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Key not found!\n";
            return;
        }

        if (prev == nullptr)
            table[index] = temp->next;
        else
            prev->next = temp->next;

        delete temp;
        cout << "Deleted key " << key << " from index " << index << endl;
    }

    void display() {
        cout << "\nHash Table Contents:\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << i << " --> ";
            Node* temp = table[i];
            while (temp != nullptr) {
                cout << "(" << temp->key << ", " << temp->value << ") --> ";
                temp = temp->next;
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
    cout << "Search key 9: " << ht.search(9) << endl;

    ht.remove(11);
    ht.display();

    return 0;
}
