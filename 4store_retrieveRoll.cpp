#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct Node {
    int rollNo;
    string name;
    float marks;
    Node* next;
    Node(int r, string n, float m) {
        rollNo = r;
        name = n;
        marks = m;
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

    void insert(int rollNo, string name, float marks) {
        int index = hashFunction(rollNo);
        Node* newNode = new Node(rollNo, name, marks);
        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            Node* temp = table[index];
            while (temp->next != nullptr) {
                if (temp->rollNo == rollNo) {
                    temp->name = name;
                    temp->marks = marks;
                    delete newNode;
                    return;
                }
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }

    Node* search(int rollNo) {
        int index = hashFunction(rollNo);
        Node* temp = table[index];
        while (temp != nullptr) {
            if (temp->rollNo == rollNo)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void remove(int rollNo) {
        int index = hashFunction(rollNo);
        Node* temp = table[index];
        Node* prev = nullptr;
        while (temp != nullptr && temp->rollNo != rollNo) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr) return;
        if (prev == nullptr)
            table[index] = temp->next;
        else
            prev->next = temp->next;
        delete temp;
    }

    void display() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << i << " --> ";
            Node* temp = table[i];
            while (temp != nullptr) {
                cout << "[" << temp->rollNo << ", " << temp->name << ", " << temp->marks << "] --> ";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable ht;
    ht.insert(101, "Alice", 85.5);
    ht.insert(111, "Bob", 90.0);
    ht.insert(121, "Charlie", 78.5);
    ht.insert(105, "David", 92.0);

    ht.display();

    int roll;
    cout << "\nEnter roll number to search: ";
    cin >> roll;
    Node* student = ht.search(roll);
    if (student)
        cout << "Found: " << student->name << " with marks " << student->marks << endl;
    else
        cout << "Record not found.\n";

    return 0;
}
