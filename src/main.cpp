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

int main() {
    DynamicArray arr;

    arr.insert({1001, "Ali", "Sara", "Lahore", 2.5});
    arr.insert({1002, "Ahmed", "Hira", "Karachi", 4.0});
    arr.insert({1003, "Bilal", "Zainab", "Multan", 1.2});

    cout << "--- After insert ---" << endl;
    arr.display(10);

    cout << "Search 1002: position " << arr.search(1002) << endl;

    arr.update(1002, {1002, "Usman", "Fatima", "Quetta", 9.9});
    cout << "--- After update ---" << endl;
    arr.display(10);

    arr.remove(1001);
    cout << "--- After delete 1001 ---" << endl;
    arr.display(10);

    cout << "Count: " << arr.count() << endl;
    cout << "Memory: " << arr.memoryUsed() << " bytes" << endl;
    return 0;
}