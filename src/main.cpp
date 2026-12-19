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

// ===== STRUCTURE 3: BINARY SEARCH TREE =====
struct TreeNode {
    Parcel data;
    TreeNode* left;     // chhota ID yahan
    TreeNode* right;    // bada ID yahan
};

class BST {
    TreeNode* root;
    int size;

    // insert helper (recursion)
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
        // barabar ho to duplicate hai, added false rahega
        return node;
    }

    // saare nodes delete karna (destructor ke liye)
    void destroy(TreeNode* node) {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // sab se chhota ID wala node dhoondo (left-most)
    TreeNode* minNode(TreeNode* node) {
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }

    // delete helper (recursion)
    TreeNode* removeHelper(TreeNode* node, int id, bool& removed) {
        if (node == NULL) return NULL;

        if (id < node->data.id) {
            node->left = removeHelper(node->left, id, removed);
        } else if (id > node->data.id) {
            node->right = removeHelper(node->right, id, removed);
        } else {
            removed = true;
            // Case 1 aur 2: 0 ya 1 child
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
            // Case 3: 2 children -> inorder successor (right ka sab se chhota)
            TreeNode* successor = minNode(node->right);
            node->data = successor->data;
            bool dummy = false;
            node->right = removeHelper(node->right, successor->data.id, dummy);
        }
        return node;
    }

    // inorder display helper: left, node, right (sorted order)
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

    // INSERT: root se shuru, chhota left, bada right -> O(log n) average
    bool insert(Parcel p) {
        bool added = false;
        root = insertHelper(root, p, added);
        if (added) size++;
        return added;
    }

    // SEARCH: har step par aadha hissa chhod do -> O(log n) average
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

    // DELETE: 3 cases (0, 1, 2 children) -> O(log n) average
    bool remove(int id) {
        bool removed = false;
        root = removeHelper(root, id, removed);
        if (removed) size--;
        return removed;
    }

    // UPDATE: node dhoondo, data badal do -> O(log n) average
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

    // DISPLAY: sorted order (inorder) mein pehle 'limit' parcels
    void display(int limit) {
        int shown = 0;
        inorderHelper(root, shown, limit);
    }

    int count() {
        return size;
    }

    // memory (bytes): object + har node (2 pointers)
    long memoryUsed() {
        return sizeof(BST) + (long)size * sizeof(TreeNode);
    }
};

int main() {
    BST tree;

    tree.insert({1005, "Ali", "Sara", "Lahore", 2.5});
    tree.insert({1002, "Ahmed", "Hira", "Karachi", 4.0});
    tree.insert({1008, "Bilal", "Zainab", "Multan", 1.2});
    tree.insert({1001, "Usman", "Fatima", "Quetta", 3.3});
    tree.insert({1003, "Hassan", "Ayesha", "Peshawar", 5.1});

    cout << "--- After insert (sorted by ID) ---" << endl;
    tree.display(10);

    tree.update(1002, {1002, "Zainab", "Bilal", "Faisalabad", 9.9});
    cout << "--- After update 1002 ---" << endl;
    tree.display(10);

    tree.remove(1001);   // leaf (0 child)
    cout << "--- After delete 1001 (leaf) ---" << endl;
    tree.display(10);

    tree.remove(1002);   // 1 child
    cout << "--- After delete 1002 (1 child) ---" << endl;
    tree.display(10);

    tree.remove(1005);   // root, 2 children
    cout << "--- After delete 1005 (root, 2 children) ---" << endl;
    tree.display(10);

    cout << "Count: " << tree.count() << endl;
    cout << "Memory: " << tree.memoryUsed() << " bytes" << endl;
    return 0;
}