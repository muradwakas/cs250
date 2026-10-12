#include <iostream>
using namespace std;

const int SIZE = 100;

// 1. ARRAY STACK
class ArrayStack {
    int a[SIZE], top = -1;

public:
    bool push(int x) {
        if (top == SIZE - 1) return false;
        a[++top] = x;
        return true;
    }

    bool pop() {
        if (top == -1) return false;
        top--;
        return true;
    }

    void show() {
        if (top == -1) { cout << "(empty)\n"; return; }
        for (int i = top; i >= 0; i--) cout << a[i] << " ";
        cout << endl;
    }
};

// 2. LINKED-LIST STACK
class LinkedStack {
    struct Node {
        int data;
        Node* next;
        Node(int x) : data(x), next(nullptr) {}
    };
    Node* top = nullptr;

public:
    bool push(int x) {
        Node* n = new Node(x);
        n->next = top;
        top = n;
        return true;
    }

    bool pop() {
        if (!top) return false;
        Node* temp = top;
        top = top->next;
        delete temp;
        return true;
    }

    void show() {
        if (!top) { cout << "(empty)\n"; return; }
        for (Node* p = top; p; p = p->next) cout << p->data << " ";
        cout << endl;
    }

    ~LinkedStack() { while (pop()); }
};

// 3. ARRAY QUEUE
class ArrayQueue {
    int a[SIZE], front = 0, count = 0;

public:
    bool enqueue(int x) {
        if (count == SIZE) return false;
        a[(front + count) % SIZE] = x;
        count++;
        return true;
    }

    bool dequeue() {
        if (count == 0) return false;
        front = (front + 1) % SIZE;
        count--;
        return true;
    }

    void show() {
        if (count == 0) { cout << "(empty)\n"; return; }
        for (int i = 0; i < count; i++) cout << a[(front + i) % SIZE] << " ";
        cout << endl;
    }
};

// 4. LINKED-LIST QUEUE
class LinkedQueue {
    struct Node {
        int data;
        Node* next;
        Node(int x) : data(x), next(nullptr) {}
    };
    Node *front = nullptr, *rear = nullptr;

public:
    bool enqueue(int x) {
        Node* n = new Node(x);
        if (!rear) front = rear = n;
        else { rear->next = n; rear = n; }
        return true;
    }

    bool dequeue() {
        if (!front) return false;
        Node* temp = front;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return true;
    }

    void show() {
        if (!front) { cout << "(empty)\n"; return; }
        for (Node* p = front; p; p = p->next) cout << p->data << " ";
        cout << endl;
    }

    ~LinkedQueue() { while (dequeue()); }
};

// 5. ARRAY DEQUE
class ArrayDeque {
    int a[SIZE], front = 0, count = 0;

public:
    bool pushFront(int x) {
        if (count == SIZE) return false;
        front = (front - 1 + SIZE) % SIZE;
        a[front] = x;
        count++;
        return true;
    }

    bool pushBack(int x) {
        if (count == SIZE) return false;
        a[(front + count) % SIZE] = x;
        count++;
        return true;
    }

    bool popFront() {
        if (count == 0) return false;
        front = (front + 1) % SIZE;
        count--;
        return true;
    }

    bool popBack() {
        if (count == 0) return false;
        count--;
        return true;
    }

    void show() {
        if (count == 0) { cout << "(empty)\n"; return; }
        for (int i = 0; i < count; i++) cout << a[(front + i) % SIZE] << " ";
        cout << endl;
    }
};

// 6. LINKED-LIST DEQUE
class LinkedDeque {
    struct Node {
        int data;
        Node *prev, *next;
        Node(int x) : data(x), prev(nullptr), next(nullptr) {}
    };
    Node *front = nullptr, *rear = nullptr;

public:
    bool pushFront(int x) {
        Node* n = new Node(x);
        n->next = front;
        if (front) front->prev = n;
        else rear = n;
        front = n;
        return true;
    }

    bool pushBack(int x) {
        Node* n = new Node(x);
        n->prev = rear;
        if (rear) rear->next = n;
        else front = n;
        rear = n;
        return true;
    }

    bool popFront() {
        if (!front) return false;
        Node* temp = front;
        front = front->next;
        if (front) front->prev = nullptr;
        else rear = nullptr;
        delete temp;
        return true;
    }

    bool popBack() {
        if (!rear) return false;
        Node* temp = rear;
        rear = rear->prev;
        if (rear) rear->next = nullptr;
        else front = nullptr;
        delete temp;
        return true;
    }

    void show() {
        if (!front) { cout << "(empty)\n"; return; }
        for (Node* p = front; p; p = p->next) cout << p->data << " ";
        cout << endl;
    }

    ~LinkedDeque() { while (popFront()); }
};

int main() {
    // 1. ARRAY STACK TEST
    cout << "=== ARRAY STACK ===\n";
    ArrayStack s1;
    cout << "Initial empty pop handling: " << (s1.pop() ? "Success" : "Failed (Caught Empty)") << endl; // Op 1
    s1.push(10); // Op 2
    s1.push(20); // Op 3
    s1.push(30); // Op 4
    s1.push(40); // Op 5
    s1.push(50); // Op 6
    s1.pop();    // Op 7
    s1.push(60); // Op 8
    s1.push(70); // Op 9
    s1.pop();    // Op 10
    cout << "Contents after 10 operations: "; s1.show();

    // 2. LINKED STACK TEST
    cout << "\n=== LINKED STACK ===\n";
    LinkedStack s2;
    cout << "Initial empty pop handling: " << (s2.pop() ? "Success" : "Failed (Caught Empty)") << endl; // Op 1
    s2.push(11); // Op 2
    s2.push(22); // Op 3
    s2.push(33); // Op 4
    s2.push(44); // Op 5
    s2.push(55); // Op 6
    s2.pop();    // Op 7
    s2.push(66); // Op 8
    s2.push(77); // Op 9
    s2.pop();    // Op 10
    cout << "Contents after 10 operations: "; s2.show();

    // 3. ARRAY QUEUE TEST
    cout << "\n=== ARRAY QUEUE ===\n";
    ArrayQueue q1;
    cout << "Initial empty dequeue handling: " << (q1.dequeue() ? "Success" : "Failed (Caught Empty)") << endl; // Op 1
    q1.enqueue(5);  // Op 2
    q1.enqueue(10); // Op 3
    q1.enqueue(15); // Op 4
    q1.enqueue(20); // Op 5
    q1.dequeue();   // Op 6
    q1.enqueue(25); // Op 7
    q1.enqueue(30); // Op 8
    q1.dequeue();   // Op 9
    q1.enqueue(35); // Op 10
    cout << "Contents after 10 operations: "; q1.show();

    // 4. LINKED QUEUE TEST
    cout << "\n=== LINKED QUEUE ===\n";
    LinkedQueue q2;
    cout << "Initial empty dequeue handling: " << (q2.dequeue() ? "Success" : "Failed (Caught Empty)") << endl; // Op 1
    q2.enqueue(2);  // Op 2
    q2.enqueue(4);  // Op 3
    q2.enqueue(6);  // Op 4
    q2.enqueue(8);  // Op 5
    q2.dequeue();   // Op 6
    q2.enqueue(10); // Op 7
    q2.enqueue(12); // Op 8
    q2.dequeue();   // Op 9
    q2.enqueue(14); // Op 10
    cout << "Contents after 10 operations: "; q2.show();

    // 5. ARRAY DEQUE TEST
    cout << "\n=== ARRAY DEQUE ===\n";
    ArrayDeque d1;
    cout << "Initial empty popFront handling: " << (d1.popFront() ? "Success" : "Failed (Caught Empty)") << endl; // Op 1
    d1.pushFront(100); // Op 2
    d1.pushBack(200);  // Op 3
    d1.pushFront(50);  // Op 4
    d1.popBack();      // Op 5
    d1.pushBack(300);  // Op 6
    d1.popFront();     // Op 7
    d1.pushFront(25);  // Op 8
    d1.popBack();      // Op 9
    d1.pushBack(400);  // Op 10
    cout << "Contents after 10 operations: "; d1.show();

    // 6. LINKED DEQUE TEST
    cout << "\n=== LINKED DEQUE ===\n";
    LinkedDeque d2;
    cout << "Initial empty popBack handling: " << (d2.popBack() ? "Success" : "Failed (Caught Empty)") << endl; // Op 1
    d2.pushFront(1); // Op 2
    d2.pushBack(2);  // Op 3
    d2.pushFront(0); // Op 4
    d2.popBack();    // Op 5
    d2.pushBack(3);  // Op 6
    d2.popFront();   // Op 7
    d2.pushFront(9); // Op 8
    d2.popBack();    // Op 9
    d2.pushBack(4);  // Op 10
    cout << "Contents after 10 operations: "; d2.show();

    return 0;
}
