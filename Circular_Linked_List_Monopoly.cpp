#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

struct Property {
    std::string name;
    int cost;
    std::string owner;
    Property* next;

    Property(std::string propName, int propCost) {
        name = propName;
        cost = propCost;
        owner = "None";
        next = nullptr;
    }
};

class MonopolyBoard {
private:
    Property* head;
    Property* tail;

public:
    MonopolyBoard() {
        head = nullptr;
        tail = nullptr;
    }

    void addProperty(std::string name, int cost) {
        Property* newProp = new Property(name, cost);
        if (!head) {
            head = newProp;
            tail = newProp;
            newProp->next = head;
        } else {
            tail->next = newProp;
            tail = newProp;
            tail->next = head;
        }
    }

    Property* searchProperty(std::string name) {
        if (!head) return nullptr;
        Property* curr = head;
        do {
            if (curr->name == name) return curr;
            curr = curr->next;
        } while (curr != head);
        return nullptr;
    }

    bool removeProperty(std::string name) {
        if (!head) return false;

        Property* curr = head;
        Property* prev = tail;

        do {
            if (curr->name == name) {
                if (curr == head && curr == tail) { 
                    head = nullptr;
                    tail = nullptr;
                } else {
                    prev->next = curr->next;
                    if (curr == head) head = curr->next;
                    if (curr == tail) tail = prev;
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);

        return false;
    }

    void printBoard() {
        if (!head) {
            std::cout << "The board is empty.\n";
            return;
        }
        Property* curr = head;
        std::cout << "\n================ MONOPOLY BOARD ================\n";
        do {
            std::cout << " - " << curr->name << " (Cost: $" << curr->cost 
                      << " | Owner: " << curr->owner << ")\n";
            curr = curr->next;
        } while (curr != head);
        std::cout << "================================================\n";
    }

    Property* getStartNode() {
        return head;
    }

    ~MonopolyBoard() {
        if (!head) return;
        Property* curr = head;
        tail->next = nullptr;
        while (curr) {
            Property* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }
};

struct Player {
    std::string name;
    int money;
    Property* currentPosition;

    Player(std::string pName, Property* startPos) {
        name = pName;
        money = 1500; // Starting Monopoly cash
        currentPosition = startPos;
    }
};

int main() {
    std::srand(std::time(0));

    MonopolyBoard board;
    board.addProperty("Mediterranean Avenue", 60);
    board.addProperty("Baltic Avenue", 60);
    board.addProperty("Reading Railroad", 200);
    board.addProperty("Oriental Avenue", 100);
    board.addProperty("Vermont Avenue", 100);
    board.addProperty("Connecticut Avenue", 120);
    board.addProperty("St. Charles Place", 140);
    board.addProperty("Electric Company", 150);
    board.addProperty("States Avenue", 140);
    board.addProperty("Virginia Avenue", 160);

    Property* startNode = board.getStartNode();
    if (!startNode) {
        std::cerr << "Board failed to initialize.\n";
        return 1;
    }
    
    Player p1("Alice", startNode);
    Player p2("Bob", startNode);

    std::cout << "Initial game board layout:\n";
    board.printBoard();

    std::cout << "\n--- STARTING 10-TURN SIMULATION ---\n";
    Player* players[2] = {&p1, &p2};

    for (int turn = 1; turn <= 10; ++turn) {
        std::cout << "\n------------ TURN " << turn << " ------------\n";
        
        for (int i = 0; i < 2; ++i) {
            Player* p = players[i];
            
            int diceRoll = (std::rand() % 6) + 1;
            std::cout << p->name << " rolled a " << diceRoll << ".\n";

            for (int step = 0; step < diceRoll; ++step) {
                p->currentPosition = p->currentPosition->next;
            }

            std::cout << p->name << " landed on " << p->currentPosition->name << ".\n";

            Property* prop = p->currentPosition;
            if (prop->owner == "None") {
                if (p->money >= prop->cost) {
                    p->money -= prop->cost;
                    prop->owner = p->name;
                    std::cout << p->name << " bought " << prop->name << " for $" << prop->cost 
                              << ". (Remaining Balance: $" << p->money << ")\n";
                } else {
                    std::cout << p->name << " didn't have enough money to buy " << prop->name << ".\n";
                }
            } else if (prop->owner == p->name) {
                std::cout << p->name << " already owns this property.\n";
            } else {
                std::cout << prop->name << " is owned by " << prop->owner << "! No purchase allowed.\n";
            }
        }
    }

    std::cout << "\n--- SIMULATION COMPLETE ---\n";
    std::cout << "\nFinal Player Balances:\n";
    std::cout << " - " << p1.name << ": $" << p1.money << "\n";
    std::cout << " - " << p2.name << ": $" << p2.money << "\n";
    board.printBoard();

    return 0;
}