#include <iostream>
#include <string>
using namespace std;

// Contact information
struct Contact {
    int id;
    string name;
    string phone;
    string email;
};
// 1. LINKED LIST

struct Node {
    Contact data;
    Node* next;
};

class ContactList {
public:
    Node* head;

    ContactList() {
        head = nullptr;
    }

    void add(Contact c) {
        Node* newNode = new Node;
        newNode->data = c;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* current = head;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newNode;
        }
    }

    Node* search(int id) {
        Node* current = head;

        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    bool remove(int id, Contact& deleted) {
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->data.id == id) {
                deleted = current->data;

                if (previous == nullptr) {
                    head = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    void display() {
        Node* current = head;

        if (head == nullptr) {
            cout << "No contacts found.\n";
            return;
        }

        while (current != nullptr) {
            cout << "\nID: " << current->data.id;
            cout << "\nName: " << current->data.name;
            cout << "\nPhone: " << current->data.phone;
            cout << "\nEmail: " << current->data.email << "\n";

            current = current->next;
        }
    }
};

// 2. STACK (UNDO LAST ADD)

struct StackNode {
    Contact data;
    StackNode* next;
};

class UndoStack {
private:
    StackNode* top;

public:
    UndoStack() {
        top = nullptr;
    }

    void push(Contact c) {
        StackNode* newNode = new StackNode;
        newNode->data = c;
        newNode->next = top;
        top = newNode;
    }

    bool pop(Contact& c) {
        if (top == nullptr) {
            return false;
        }

        StackNode* temp = top;
        c = temp->data;
        top = top->next;

        delete temp;
        return true;
    }
};
// 3. HASH TABLE

class HashTable {
private:
    static const int SIZE = 100;
    int ids[SIZE];
    Node* contacts[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            ids[i] = -1;
            contacts[i] = nullptr;
        }
    }

    void insert(int id, Node* contact) {
        int index = id % SIZE;

        while (ids[index] != -1) {
            index = (index + 1) % SIZE;
        }

        ids[index] = id;
        contacts[index] = contact;
    }

    Node* search(int id) {
        int index = id % SIZE;
        int start = index;

        while (ids[index] != -1) {
            if (ids[index] == id) {
                return contacts[index];
            }

            index = (index + 1) % SIZE;

            if (index == start) {
                break;
            }
        }

        return nullptr;
    }

    void clear() {
        for (int i = 0; i < SIZE; i++) {
            ids[i] = -1;
            contacts[i] = nullptr;
        }
    }
};
// 4. BINARY SEARCH TREE

struct TreeNode {
    Contact data;
    TreeNode* left;
    TreeNode* right;
};

class ContactTree {
private:
    TreeNode* root;

    TreeNode* insert(TreeNode* node, Contact c) {
        if (node == nullptr) {
            TreeNode* newNode = new TreeNode;
            newNode->data = c;
            newNode->left = nullptr;
            newNode->right = nullptr;
            return newNode;
        }

        if (c.name < node->data.name ||
            (c.name == node->data.name && c.id < node->data.id)) {
            node->left = insert(node->left, c);
        }
        else {
            node->right = insert(node->right, c);
        }

        return node;
    }

    void inorder(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        inorder(node->left);

        cout << "\nID: " << node->data.id;
        cout << "\nName: " << node->data.name;
        cout << "\nPhone: " << node->data.phone;
        cout << "\nEmail: " << node->data.email << "\n";

        inorder(node->right);
    }

    void deleteTree(TreeNode* node) {
        if (node == nullptr) {
            return;
        }

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    ContactTree() {
        root = nullptr;
    }

    ~ContactTree() {
        deleteTree(root);
    }

    void clear() {
        deleteTree(root);
        root = nullptr;
    }

    void add(Contact c) {
        root = insert(root, c);
    }

    void displaySorted() {
        if (root == nullptr) {
            cout << "No contacts found.\n";
            return;
        }

        inorder(root);
    }
};
// 5. GRAPH

class ContactGraph {
private:
    static const int SIZE = 100;
    bool connections[SIZE][SIZE];

public:
    ContactGraph() {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                connections[i][j] = false;
            }
        }
    }

    void connect(int id1, int id2) {
        if (id1 < 1 || id2 < 1 || id1 >= SIZE || id2 >= SIZE) {
            cout << "Invalid contact IDs.\n";
            return;
        }

        if (id1 == id2) {
            cout << "A contact cannot connect to itself.\n";
            return;
        }

        connections[id1][id2] = true;
        connections[id2][id1] = true;

        cout << "Contacts connected successfully!\n";
    }

    void display() {
        cout << "\nContact Relationships:\n";

        bool found = false;

        for (int i = 1; i < SIZE; i++) {
            for (int j = i + 1; j < SIZE; j++) {
                if (connections[i][j]) {
                    cout << "Contact " << i
                         << " is connected to Contact " << j << "\n";
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "No relationships found.\n";
        }
    }

    void removeContact(int id) {
        if (id < 1 || id >= SIZE) {
            return;
        }

        for (int i = 0; i < SIZE; i++) {
            connections[id][i] = false;
            connections[i][id] = false;
        }
    }
};
// CONTACT MANAGEMENT SYSTEM

int main() {
    ContactList contacts;
    UndoStack undo;
    HashTable hashTable;
    ContactTree tree;
    ContactGraph graph;

    int nextID = 1;
    int choice;

    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Remove Contact\n";
        cout << "3. Search Contact\n";
        cout << "4. Display All Contacts\n";
        cout << "5. Update Contact\n";
        cout << "6. Sort Contacts\n";
        cout << "7. Connect Contacts\n";
        cout << "8. Display Relationships\n";
        cout << "9. Undo Last Add\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            Contact c;

            c.id = nextID++;

            cout << "Enter Name: ";
            getline(cin, c.name);

            cout << "Enter Phone Number: ";
            getline(cin, c.phone);

            cout << "Enter Email: ";
            getline(cin, c.email);

            if (c.name.empty()) {
                cout << "Name cannot be empty.\n";
                nextID--;
                continue;
            }

            contacts.add(c);
            undo.push(c);

            // Rebuild hash table and tree
            hashTable.clear();
            tree.clear();

            Node* current = contacts.head;

            while (current != nullptr) {
                hashTable.insert(current->data.id, current);
                tree.add(current->data);
                current = current->next;
            }

            cout << "Contact added successfully! ID: " << c.id << "\n";
        }

        else if (choice == 2) {
            int id;
            Contact deleted;

            cout << "Enter Contact ID to remove: ";
            cin >> id;

            if (contacts.remove(id, deleted)) {
                graph.removeContact(id);

                hashTable.clear();
                tree.clear();

                Node* current = contacts.head;

                while (current != nullptr) {
                    hashTable.insert(current->data.id, current);
                    tree.add(current->data);
                    current = current->next;
                }

                cout << "Contact removed successfully.\n";
            }
            else {
                cout << "Contact not found.\n";
            }
        }

        else if (choice == 3) {
            int id;

            cout << "Enter Contact ID to search: ";
            cin >> id;

            Node* result = hashTable.search(id);

            if (result != nullptr) {
                cout << "\nContact Found!\n";
                cout << "ID: " << result->data.id << "\n";
                cout << "Name: " << result->data.name << "\n";
                cout << "Phone: " << result->data.phone << "\n";
                cout << "Email: " << result->data.email << "\n";
            }
            else {
                cout << "Contact not found.\n";
            }
        }

        else if (choice == 4) {
            contacts.display();
        }

        else if (choice == 5) {
            int id;

            cout << "Enter Contact ID to update: ";
            cin >> id;
            cin.ignore();

            Node* result = hashTable.search(id);

            if (result != nullptr) {
                cout << "Enter New Name: ";
                getline(cin, result->data.name);

                cout << "Enter New Phone Number: ";
                getline(cin, result->data.phone);

                cout << "Enter New Email: ";
                getline(cin, result->data.email);

                hashTable.clear();
                tree.clear();

                Node* current = contacts.head;

                while (current != nullptr) {
                    hashTable.insert(current->data.id, current);
                    tree.add(current->data);
                    current = current->next;
                }

                cout << "Contact updated successfully.\n";
            }
            else {
                cout << "Contact not found.\n";
            }
        }

        else if (choice == 6) {
            cout << "\nContacts Sorted Alphabetically:\n";
            tree.displaySorted();
        }

        else if (choice == 7) {
            int id1, id2;

            cout << "Enter first Contact ID: ";
            cin >> id1;

            cout << "Enter second Contact ID: ";
            cin >> id2;

            if (hashTable.search(id1) != nullptr &&
                hashTable.search(id2) != nullptr) {
                graph.connect(id1, id2);
            }
            else {
                cout << "One or both contacts do not exist.\n";
            }
        }

        else if (choice == 8) {
            graph.display();
        }

        else if (choice == 9) {
            Contact lastAdded;

            if (undo.pop(lastAdded)) {
                Contact deleted;

                if (contacts.remove(lastAdded.id, deleted)) {
                    graph.removeContact(lastAdded.id);

                    hashTable.clear();
                    tree.clear();

                    Node* current = contacts.head;

                    while (current != nullptr) {
                        hashTable.insert(current->data.id, current);
                        tree.add(current->data);
                        current = current->next;
                    }

                    cout << "Last added contact undone.\n";
                }
                else {
                    cout << "That contact no longer exists.\n";
                }
            }
            else {
                cout << "Nothing to undo.\n";
            }
        }

        else if (choice == 10) {
            cout << "Program Ended\n";
        }

        else {
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 10);

    return 0;
}
