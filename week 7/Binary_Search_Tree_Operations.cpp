#include <iostream>
#include <algorithm>
using namespace std;

// Create a node
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

class BinarySearchTree {
private:
    Node* root;

    // Insert a value
    Node* insert(Node* node, int value) {
        if (node == nullptr) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insert(node->left, value);
        }
        else if (value > node->data) {
            node->right = insert(node->right, value);
        }

        return node;
    }

    // Search for a value
    bool search(Node* node, int value) {
        if (node == nullptr) {
            return false;
        }

        if (node->data == value) {
            return true;
        }

        if (value < node->data) {
            return search(node->left, value);
        }

        return search(node->right, value);
    }

    // Find the smallest value
    Node* findMin(Node* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Remove a value
    Node* remove(Node* node, int value) {
        if (node == nullptr) {
            return nullptr;
        }

        if (value < node->data) {
            node->left = remove(node->left, value);
        }
        else if (value > node->data) {
            node->right = remove(node->right, value);
        }
        else {
            // No children
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }

            // One child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Two children
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data);
        }

        return node;
    }

    // Inorder: Left, Root, Right
    void inorder(Node* node) {
        if (node == nullptr) return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    // Preorder: Root, Left, Right
    void preorder(Node* node) {
        if (node == nullptr) return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    // Postorder: Left, Right, Root
    void postorder(Node* node) {
        if (node == nullptr) return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Find the height
    int height(Node* node) {
        if (node == nullptr) return -1;

        return 1 + max(height(node->left), height(node->right));
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    void insert(int value) {
        root = insert(root, value);
    }

    bool search(int value) {
        return search(root, value);
    }

    void remove(int value) {
        root = remove(root, value);
    }

    void inorder() {
        inorder(root);
        cout << endl;
    }

    void preorder() {
        preorder(root);
        cout << endl;
    }

    void postorder() {
        postorder(root);
        cout << endl;
    }

    int height() {
        return height(root);
    }
};

int main() {
    BinarySearchTree bst;

    // Insert 10 different integers
    int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};

    for (int value : values) {
        bst.insert(value);
    }

    cout << "Inorder: ";
    bst.inorder();

    cout << "Preorder: ";
    bst.preorder();

    cout << "Postorder: ";
    bst.postorder();

    cout << "Height: " << bst.height() << endl;

    // Search
    cout << "\nSearch for 40: ";
    cout << (bst.search(40) ? "Found" : "Not found") << endl;

    cout << "Search for 100: ";
    cout << (bst.search(100) ? "Found" : "Not found") << endl;

    // Remove a leaf node
    cout << "\nRemove 20 (leaf): ";
    bst.remove(20);
    bst.inorder();

    // Remove a node with one child
    cout << "Remove 60 (one child): ";
    bst.remove(60);
    bst.inorder();

    // Remove a node with two children
    cout << "Remove 70 (two children): ";
    bst.remove(70);
    bst.inorder();

    cout << "\nFinal height: " << bst.height() << endl;

    return 0;
}
