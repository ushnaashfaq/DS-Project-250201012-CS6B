#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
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
                return i;
            }
        }
        return -1;
    }

    // INSERT: pehle duplicate check O(n), phir aakhir mein add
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

    // UPDATE: dhoondo, phir data badal do -> O(n)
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
    Node* next;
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

    // SEARCH: ek ek node dekho -> O(n)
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

    // DELETE: node dhoondo, pichle node ka next jod do -> O(n)
    bool remove(int id) {
        Node* current = head;
        Node* previous = NULL;
        while (current != NULL) {
            if (current->data.id == id) {
                if (previous == NULL) {
                    head = current->next;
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
    TreeNode* left;     // chhota ID yahan
    TreeNode* right;    // bada ID yahan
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
        } else if (p.id > node->data.id) {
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
        } else if (id > node->data.id) {
            node->right = removeHelper(node->right, id, removed);
        } else {
            removed = true;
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

    bool insert(Parcel p) {
        bool added = false;
        root = insertHelper(root, p, added);
        if (added) size++;
        return added;
    }

    TreeNode* search(int id) {
        TreeNode* current = root;
        while (current != NULL) {
            if (id == current->data.id) {
                return current;
            } else if (id < current->data.id) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return NULL;
    }

    bool remove(int id) {
        bool removed = false;
        root = removeHelper(root, id, removed);
        if (removed) size--;
        return removed;
    }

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

// ===== BENCHMARK =====

// file se parcels padh kar array mein rakhta hai, kitne padhe wo wapas karta hai
int loadData(string path, Parcel* all, int maxCount) {
    ifstream file(path);
    int n = 0;
    while (n < maxCount &&
           file >> all[n].id >> all[n].sender >> all[n].receiver >> all[n].city >> all[n].weight) {
        n++;
    }
    file.close();
    return n;
}

// stopwatch ka farq milliseconds mein
double elapsedMs(clock_t start, clock_t end) {
    return (end - start) * 1000.0 / CLOCKS_PER_SEC;
}

int main() {
    int sizes[4] = {10000, 25000, 50000, 100000};
    string files[4] = {"data/parcels_10000.txt", "data/parcels_25000.txt",
                       "data/parcels_50000.txt", "data/parcels_100000.txt"};

    ofstream out("benchmarks/results.csv");
    out << "N,Structure,Insert_ms,Search_ms,Update_ms,Delete_ms,Memory_MB" << endl;

    int ops = 1000;   // search/update/delete kitni baar

    for (int s = 0; s < 4; s++) {
        Parcel* all = new Parcel[sizes[s]];
        int n = loadData(files[s], all, sizes[s]);
        cout << "=== N = " << n << " ===" << endl;
        if (n == 0) {
            cout << "Data file nahi mili, pehle generate chalao" << endl;
            delete[] all;
            continue;
        }

        int step = n / ops;   // 1000 IDs poore data mein barabar faasle par

        for (int d = 0; d < 3; d++) {
            DynamicArray arr;
            LinkedList list;
            BST tree;
            string name;
            double tIns, tSea, tUpd, tDel, mem;
            clock_t start;

            // ---- INSERT ----
            start = clock();
            for (int i = 0; i < n; i++) {
                if (d == 0) arr.insert(all[i]);
                else if (d == 1) list.insert(all[i]);
                else tree.insert(all[i]);
            }
            tIns = elapsedMs(start, clock());

            if (d == 0) { name = "Array";      mem = arr.memoryUsed(); }
            else if (d == 1) { name = "LinkedList"; mem = list.memoryUsed(); }
            else { name = "BST";        mem = tree.memoryUsed(); }
            mem = mem / (1024.0 * 1024.0);

            // ---- SEARCH ----
            start = clock();
            for (int i = 0; i < ops; i++) {
                int id = all[i * step].id;
                if (d == 0) arr.search(id);
                else if (d == 1) list.search(id);
                else tree.search(id);
            }
            tSea = elapsedMs(start, clock());

            // ---- UPDATE ----
            start = clock();
            for (int i = 0; i < ops; i++) {
                Parcel p = all[i * step];
                if (d == 0) arr.update(p.id, p);
                else if (d == 1) list.update(p.id, p);
                else tree.update(p.id, p);
            }
            tUpd = elapsedMs(start, clock());

            // ---- DELETE ----
            start = clock();
            for (int i = 0; i < ops; i++) {
                int id = all[i * step].id;
                if (d == 0) arr.remove(id);
                else if (d == 1) list.remove(id);
                else tree.remove(id);
            }
            tDel = elapsedMs(start, clock());

            cout << name << " | insert " << tIns << " ms | search " << tSea
                 << " ms | update " << tUpd << " ms | delete " << tDel
                 << " ms | memory " << mem << " MB" << endl;
            out << n << "," << name << "," << tIns << "," << tSea << ","
                << tUpd << "," << tDel << "," << mem << endl;
        }
        delete[] all;
    }
    out.close();
    cout << "results.csv ban gayi" << endl;
    return 0;
}