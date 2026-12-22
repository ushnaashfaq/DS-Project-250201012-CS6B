#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <cstdlib>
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
    Parcel* data;     // array of parcels
    int size;         // number of parcels stored
    int capacity;     // total space in the array

    // double the capacity when the array is full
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

    // SEARCH: linear scan, O(n)
    int search(int id) {
        for (int i = 0; i < size; i++) {
            if (data[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    // INSERT: duplicate check O(n), then add at the end
    bool insert(Parcel p) {
        if (search(p.id) != -1) {
            return false;
        }
        if (size == capacity) {
            grow();
        }
        data[size] = p;
        size++;
        return true;
    }

    // DELETE: find, then shift the remaining items left, O(n)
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

    // UPDATE: O(n)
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

    void display(int limit) {
        for (int i = 0; i < size && i < limit; i++) {
            printParcel(data[i]);
        }
    }

    int count() {
        return size;
    }

    long memoryUsed() {
        return sizeof(DynamicArray) + (long)capacity * sizeof(Parcel);
    }
};

// ===== STRUCTURE 2: SINGLY LINKED LIST =====
struct Node {
    Parcel data;
    Node* next;        // address of the next node
};

class LinkedList {
    Node* head;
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

    // SEARCH: visit each node, O(n)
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

    // INSERT: duplicate check O(n), then add at the head O(1)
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

    // DELETE: find the node, then link the previous node past it, O(n)
    bool remove(int id) {
        Node* current = head;
        Node* previous = NULL;
        while (current != NULL) {
            if (current->data.id == id) {
                if (previous == NULL) {
                    head = current->next;
                }
                else {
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

    // UPDATE: O(n)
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

    long memoryUsed() {
        return sizeof(LinkedList) + (long)size * sizeof(Node);
    }
};

// ===== STRUCTURE 3: BINARY SEARCH TREE =====
struct TreeNode {
    Parcel data;
    TreeNode* left;     // smaller IDs
    TreeNode* right;    // larger IDs
};

class BST {
    TreeNode* root;
    int size;

    TreeNode* insertHelper(TreeNode* node, Parcel p, bool& added) {
        if (node == NULL) {
            TreeNode* newNode = new TreeNode;
            newNode->data = p;
            newNode->left = NULL;
            newNode->right = NULL;
            added = true;
            return newNode;
        }
        if (p.id < node->data.id) {
            node->left = insertHelper(node->left, p, added);
        }
        else if (p.id > node->data.id) {
            node->right = insertHelper(node->right, p, added);
        }
        return node;
    }

    void destroy(TreeNode* node) {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // node with the smallest ID (left-most)
    TreeNode* minNode(TreeNode* node) {
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }

    TreeNode* removeHelper(TreeNode* node, int id, bool& removed) {
        if (node == NULL) return NULL;

        if (id < node->data.id) {
            node->left = removeHelper(node->left, id, removed);
        }
        else if (id > node->data.id) {
            node->right = removeHelper(node->right, id, removed);
        }
        else {
            removed = true;
            // zero or one child
            if (node->left == NULL) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == NULL) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            // two children: use the inorder successor
            TreeNode* successor = minNode(node->right);
            node->data = successor->data;
            bool dummy = false;
            node->right = removeHelper(node->right, successor->data.id, dummy);
        }
        return node;
    }

    void inorderHelper(TreeNode* node, int& shown, int limit) {
        if (node == NULL || shown >= limit) return;
        inorderHelper(node->left, shown, limit);
        if (shown < limit) {
            printParcel(node->data);
            shown++;
        }
        inorderHelper(node->right, shown, limit);
    }

public:
    BST() {
        root = NULL;
        size = 0;
    }

    ~BST() {
        destroy(root);
    }

    // INSERT: O(log n) average
    bool insert(Parcel p) {
        bool added = false;
        root = insertHelper(root, p, added);
        if (added) size++;
        return added;
    }

    // SEARCH: O(log n) average
    TreeNode* search(int id) {
        TreeNode* current = root;
        while (current != NULL) {
            if (id == current->data.id) {
                return current;
            }
            else if (id < current->data.id) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }
        return NULL;
    }

    // DELETE: O(log n) average
    bool remove(int id) {
        bool removed = false;
        root = removeHelper(root, id, removed);
        if (removed) size--;
        return removed;
    }

    // UPDATE: O(log n) average
    bool update(int id, Parcel newData) {
        TreeNode* node = search(id);
        if (node == NULL) {
            return false;
        }
        node->data.sender = newData.sender;
        node->data.receiver = newData.receiver;
        node->data.city = newData.city;
        node->data.weight = newData.weight;
        return true;
    }

    void display(int limit) {
        int shown = 0;
        inorderHelper(root, shown, limit);
    }

    int count() {
        return size;
    }

    long memoryUsed() {
        return sizeof(BST) + (long)size * sizeof(TreeNode);
    }
};

// ===== MENU PROGRAM =====
DynamicArray* arr = NULL;
LinkedList* ll = NULL;
BST* tree = NULL;
Parcel* all = NULL;
int total = 0;

double readNumber(string msg) {
    double x;
    cout << msg;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return x;
}

void chooseDataset() {
    int sizes[4] = { 10000, 25000, 50000, 100000 };
    string files[4] = { "data/parcels_10000.txt", "data/parcels_25000.txt",
                       "data/parcels_50000.txt", "data/parcels_100000.txt" };
    cout << "\n1) 10000  2) 25000  3) 50000  4) 100000" << endl;
    int c = readNumber("Choose dataset: ");
    while (c < 1 || c > 4) c = readNumber("Enter 1 to 4: ");

    delete arr; delete ll; delete tree; delete[] all;
    arr = new DynamicArray;
    ll = new LinkedList;
    tree = new BST;
    all = new Parcel[sizes[c - 1]];
    total = 0;

    ifstream file(files[c - 1]);
    cout << "Loading..." << endl;
    while (total < sizes[c - 1] &&
        file >> all[total].id >> all[total].sender >> all[total].receiver
        >> all[total].city >> all[total].weight) {
        arr->insert(all[total]);
        ll->insert(all[total]);
        tree->insert(all[total]);
        total++;
    }
    if (total == 0) cout << "Data file not found." << endl;
    else cout << total << " records loaded. Sample IDs: " << all[0].id
        << ", " << all[total / 2].id << endl;
}

Parcel readParcel(int id) {
    Parcel p;
    p.id = id;
    cout << "Sender (one word): ";
    cin >> p.sender;
    cout << "Receiver: ";
    cin >> p.receiver;
    cout << "City: ";
    cin >> p.city;
    p.weight = readNumber("Weight (kg): ");
    return p;
}

// which: 1 = Array, 2 = Linked List, 3 = BST
bool searchIn(int which, int id) {
    if (which == 1) return arr->search(id) != -1;
    if (which == 2) return ll->search(id) != NULL;
    return tree->search(id) != NULL;
}

void updateIn(int which, Parcel p) {
    if (which == 1) arr->update(p.id, p);
    else if (which == 2) ll->update(p.id, p);
    else tree->update(p.id, p);
}

void insertIn(int which, Parcel p) {
    if (which == 1) arr->insert(p);
    else if (which == 2) ll->insert(p);
    else tree->insert(p);
}

void removeIn(int which, int id) {
    if (which == 1) arr->remove(id);
    else if (which == 2) ll->remove(id);
    else tree->remove(id);
}

// 10000 mixed operations: search, update, insert, delete
double mixedTest(int which) {
    int found = 0;
    clock_t start = clock();
    for (int i = 0; i < 10000; i++) {
        if (i % 4 == 0) {
            if (searchIn(which, all[(i * 13) % total].id)) found++;
        }
        else if (i % 4 == 1) {
            updateIn(which, all[(i * 11) % total]);
        }
        else if (i % 4 == 2) {
            Parcel p = all[i % total];
            p.id = 2000000 + i;      // new ID
            insertIn(which, p);
        }
        else {
            removeIn(which, all[(i * 7) % total].id);
        }
    }
    double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    cout << "found " << found << " | ";
    return ms;
}

int main() {
    cout << "===== PARCEL RECORD SYSTEM =====" << endl;
    chooseDataset();

    while (true) {
        cout << "\n1) Insert\n2) Search\n3) Update\n4) Delete\n5) Display\n"
            << "6) Count and memory\n7) Mixed benchmark (10000 ops)\n"
            << "8) Change / reload dataset\n0) Exit" << endl;
        int choice = readNumber("Choice: ");

        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            Parcel p = readParcel(readNumber("Tracking ID: "));
            if (searchIn(3, p.id)) {
                cout << "ID already exists." << endl;
            }
            else {
                for (int w = 1; w <= 3; w++) insertIn(w, p);
                cout << "Inserted." << endl;
            }
        }
        else if (choice == 2) {
            int id = readNumber("Tracking ID: ");
            TreeNode* node = tree->search(id);
            if (node != NULL) printParcel(node->data);
            else cout << "Parcel not found." << endl;
        }
        else if (choice == 3) {
            int id = readNumber("Tracking ID: ");
            if (!searchIn(3, id)) {
                cout << "Parcel not found." << endl;
            }
            else {
                Parcel p = readParcel(id);
                for (int w = 1; w <= 3; w++) updateIn(w, p);
                cout << "Updated." << endl;
            }
        }
        else if (choice == 4) {
            int id = readNumber("Tracking ID: ");
            if (!searchIn(3, id)) {
                cout << "Parcel not found." << endl;
            }
            else {
                for (int w = 1; w <= 3; w++) removeIn(w, id);
                cout << "Deleted." << endl;
            }
        }
        else if (choice == 5) {
            cout << "--- Array ---" << endl;
            arr->display(5);
            cout << "--- Linked List ---" << endl;
            ll->display(5);
            cout << "--- BST (sorted) ---" << endl;
            tree->display(5);
        }
        else if (choice == 6) {
            cout << "Records: " << tree->count() << endl;
            cout << "Array: " << arr->memoryUsed() / 1048576.0 << " MB" << endl;
            cout << "LinkedList: " << ll->memoryUsed() / 1048576.0 << " MB" << endl;
            cout << "BST: " << tree->memoryUsed() / 1048576.0 << " MB" << endl;
        }
        else if (choice == 7) {
            if (total == 0) continue;
            string names[3] = { "Array", "LinkedList", "BST" };
            ofstream out("benchmarks/mixed_results.csv", ios::app);
            for (int w = 1; w <= 3; w++) {
                double ms = mixedTest(w);
                cout << names[w - 1] << ": " << ms << " ms" << endl;
                out << total << "," << names[w - 1] << "," << ms << "," << (w == 1 ? arr->memoryUsed() : w == 2 ? ll->memoryUsed() : tree->memoryUsed()) / 1048576.0 << endl;
            }
            cout << "Saved. Use option 8 to reload before testing again." << endl;
        }
        else if (choice == 8) {
            chooseDataset();
        }
        else {
            cout << "Invalid choice." << endl;
        }
    }

    delete arr; delete ll; delete tree; delete[] all;
    return 0;
}
