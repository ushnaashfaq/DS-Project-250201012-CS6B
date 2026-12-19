#include <iostream>
#include <string>
using namespace std;

struct Parcel {
    int id;              // Tracking ID (unique key)
    string sender;
    string receiver;
    string city;
    double weight;
};

void printParcel(Parcel p) {
    cout << p.id << " | " << p.sender << " -> " << p.receiver
         << " | " << p.city << " | " << p.weight << "kg" << endl;
}

// ===== STRUCTURE 1: DYNAMIC ARRAY =====
class DynamicArray {
    Parcel* data;     // parcels ka array
    int size;         // abhi kitne parcels hain
    int capacity;     // array ki total jagah

    // jagah khatam ho jaye to array double kar do
    void grow() {
        capacity = capacity * 2;
        Parcel* newData = new Parcel[capacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    DynamicArray() {
        size = 0;
        capacity = 10;
        data = new Parcel[capacity];
    }

    ~DynamicArray() {
        delete[] data;
    }

    // SEARCH: shuru se aakhir tak check karo  -> O(n)
    int search(int id) {
        for (int i = 0; i < size; i++) {
            if (data[i].id == id) {
                return i;      // mil gaya, position wapas karo
            }
        }
        return -1;             // nahi mila
    }

    // INSERT: pehle duplicate check O(n), phir aakhir mein add
    bool insert(Parcel p) {
        if (search(p.id) != -1) {
            return false;      // ID pehle se maujood hai
        }
        if (size == capacity) {
            grow();
        }
        data[size] = p;
        size++;
        return true;
    }

    // DELETE: dhoondo, phir baaki sab ko ek jagah aage khiskao -> O(n)
    bool remove(int id) {
        int pos = search(id);
        if (pos == -1) {
            return false;
        }
        for (int i = pos; i < size - 1; i++) {
            data[i] = data[i + 1];
        }
        size--;
        return true;
    }

    // UPDATE: dhoondo, phir sender/receiver/city/weight badal do -> O(n)
    bool update(int id, Parcel newData) {
        int pos = search(id);
        if (pos == -1) {
            return false;
        }
        data[pos].sender = newData.sender;
        data[pos].receiver = newData.receiver;
        data[pos].city = newData.city;
        data[pos].weight = newData.weight;
        return true;
    }

    // DISPLAY: pehle 'limit' parcels dikhao
    void display(int limit) {
        for (int i = 0; i < size && i < limit; i++) {
            printParcel(data[i]);
        }
    }

    int count() {
        return size;
    }

    // memory (bytes): object + poora array
    long memoryUsed() {
        return sizeof(DynamicArray) + (long)capacity * sizeof(Parcel);
    }
};

// ===== STRUCTURE 2: SINGLY LINKED LIST =====
struct Node {
    Parcel data;
    Node* next;        // agle node ka address
};

class LinkedList {
    Node* head;        // pehle node ka address
    int size;

public:
    LinkedList() {
        head = NULL;
        size = 0;
    }

    ~LinkedList() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // SEARCH: head se shuru karke ek ek node dekho -> O(n)
    Node* search(int id) {
        Node* current = head;
        while (current != NULL) {
            if (current->data.id == id) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    // INSERT: duplicate check O(n), phir head par add O(1)
    bool insert(Parcel p) {
        if (search(p.id) != NULL) {
            return false;
        }
        Node* newNode = new Node;
        newNode->data = p;
        newNode->next = head;
        head = newNode;
        size++;
        return true;
    }

    // DELETE: node dhoondo, phir pichle node ka next jod do -> O(n)
    bool remove(int id) {
        Node* current = head;
        Node* previous = NULL;
        while (current != NULL) {
            if (current->data.id == id) {
                if (previous == NULL) {
                    head = current->next;       // pehla node tha
                } else {
                    previous->next = current->next;
                }
                delete current;
                size--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    // UPDATE: node dhoondo, data badal do -> O(n)
    bool update(int id, Parcel newData) {
        Node* node = search(id);
        if (node == NULL) {
            return false;
        }
        node->data.sender = newData.sender;
        node->data.receiver = newData.receiver;
        node->data.city = newData.city;
        node->data.weight = newData.weight;
        return true;
    }

    // DISPLAY: pehle 'limit' parcels dikhao
    void display(int limit) {
        Node* current = head;
        int i = 0;
        while (current != NULL && i < limit) {
            printParcel(current->data);
            current = current->next;
            i++;
        }
    }

    int count() {
        return size;
    }

    // memory (bytes): object + har node
    long memoryUsed() {
        return sizeof(LinkedList) + (long)size * sizeof(Node);
    }
};

int main() {
    LinkedList list;

    list.insert({1001, "Ali", "Sara", "Lahore", 2.5});
    list.insert({1002, "Ahmed", "Hira", "Karachi", 4.0});
    list.insert({1003, "Bilal", "Zainab", "Multan", 1.2});

    cout << "--- After insert (newest first) ---" << endl;
    list.display(10);

    Node* found = list.search(1002);
    if (found != NULL) {
        cout << "Search 1002: found, sender = " << found->data.sender << endl;
    }

    list.update(1002, {1002, "Usman", "Fatima", "Quetta", 9.9});
    cout << "--- After update ---" << endl;
    list.display(10);

    list.remove(1001);
    cout << "--- After delete 1001 ---" << endl;
    list.display(10);

    cout << "Count: " << list.count() << endl;
    cout << "Memory: " << list.memoryUsed() << " bytes" << endl;
    return 0;
}