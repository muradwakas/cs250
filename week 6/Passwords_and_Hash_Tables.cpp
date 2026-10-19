#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
using namespace std;


uint64_t demoHash(const string& s) {
    uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : s)
        h = (h ^ c) * 1099511628211ULL;
    return h;
}

const string PEPPER = "classroomPepper";

struct User {
    string username;
    string salt;
    uint64_t passwordHash;
};

enum Strategy {
    CHAINING,
    LINEAR,
    QUADRATIC,
    DOUBLE_HASH
};

class HashTable {
    struct Slot {
        User user;
        int state = 0; 
    };

    vector<vector<User>> chains;
    vector<Slot> slots;
    size_t capacity;
    int count = 0;
    Strategy strategy;

    size_t hash1(const string& key) const {
        return demoHash(key) % capacity;
    }

    size_t position(const string& key, size_t i) const {
        size_t h = hash1(key);

        if (strategy == LINEAR)
            return (h + i) % capacity;

        if (strategy == QUADRATIC)
            return (h + i * (i + 1) / 2) % capacity;

        if (strategy == DOUBLE_HASH) {
            size_t step = (demoHash(key + "!") % capacity) | 1ULL;
            return (h + i * step) % capacity;
        }

        return h;
    }

    bool place(const User& u) {
        if (strategy == CHAINING) {
            chains[hash1(u.username)].push_back(u);
            return true;
        }

        for (size_t i = 0; i < capacity; i++) {
            size_t p = position(u.username, i);

            if (slots[p].state != 1) {
                slots[p].user = u;
                slots[p].state = 1;
                return true;
            }
        }

        return false;
    }

    void rehash() {
        vector<User> users;

        if (strategy == CHAINING) {
            for (auto& bucket : chains)
                for (auto& u : bucket)
                    users.push_back(u);
        } else {
            for (auto& slot : slots)
                if (slot.state == 1)
                    users.push_back(slot.user);
        }

        capacity *= 2;
        chains.assign(capacity, {});
        slots.assign(capacity, Slot{});

        for (const auto& u : users)
            place(u);

        cout << "[Rehash Event] New capacity: "
             << capacity << "\n";
    }

public:
    HashTable(Strategy s, size_t size = 8)
        : capacity(8), strategy(s) {
        while (capacity < size)
            capacity *= 2;

        chains.resize(capacity);
        slots.resize(capacity);
    }

    double loadFactor() const {
        return (double)count / capacity;
    }

    size_t getCapacity() const {
        return capacity;
    }

    bool insert(const User& u) {
        User* existing = find(u.username);
        if (existing != nullptr) {
            existing->salt = u.salt;
            existing->passwordHash = u.passwordHash;
            return true;
        }

        if (loadFactor() >= 0.7)
            rehash();

        if (!place(u)) {
            rehash();
            if (!place(u))
                return false;
        }

        count++;
        return true;
    }

    User* find(const string& key) {
        if (strategy == CHAINING) {
            for (auto& u : chains[hash1(key)])
                if (u.username == key)
                    return &u;

            return nullptr;
        }

        for (size_t i = 0; i < capacity; i++) {
            size_t p = position(key, i);

            if (slots[p].state == 0)
                return nullptr;

            if (slots[p].state == 1 &&
                slots[p].user.username == key)
                return &slots[p].user;
        }

        return nullptr;
    }

    bool remove(const string& key) {
        if (strategy == CHAINING) {
            auto& bucket = chains[hash1(key)];

            for (auto it = bucket.begin(); it != bucket.end(); ++it) {
                if (it->username == key) {
                    bucket.erase(it);
                    count--;
                    return true;
                }
            }

            return false;
        }

        for (size_t i = 0; i < capacity; i++) {
            size_t p = position(key, i);

            if (slots[p].state == 0)
                return false;

            if (slots[p].state == 1 &&
                slots[p].user.username == key) {
                slots[p].state = 2; // Tombstone
                count--;
                return true;
            }
        }

        return false;
    }

    string strategyName() const {
        switch (strategy) {
            case CHAINING: return "Separate chaining";
            case LINEAR: return "Linear probing";
            case QUADRATIC: return "Quadratic probing";
            default: return "Double hashing";
        }
    }
};

User makeUser(string name, string salt, string password) {
    return {name, salt, demoHash(salt + password + PEPPER)};
}

bool login(HashTable& table, string name, string password) {
    User* u = table.find(name);

    if (u == nullptr) {
        cout << "Login failed: unknown user " << name << "\n";
        return false;
    }

    uint64_t submittedHash =
        demoHash(u->salt + password + PEPPER);

    if (submittedHash == u->passwordHash) {
        cout << "Login successful: " << name << "\n";
        return true;
    }

    cout << "Login failed: incorrect password\n";
    return false;
}

int main() {
    HashTable table(CHAINING, 8);

    table.insert(makeUser("alice", "s1", "apple123"));
    table.insert(makeUser("bob", "s2", "blue456"));
    table.insert(makeUser("carol", "s3", "cat789"));
    table.insert(makeUser("david", "s4", "dog321"));
    table.insert(makeUser("erin", "s5", "eagle654"));

    cout << "Strategy: " << table.strategyName() << "\n";
    cout << "Initial load factor: "
         << table.loadFactor() << "\n\n";

    // Test login scenarios.
    login(table, "alice", "apple123");
    login(table, "alice", "wrongpassword");
    login(table, "nobody", "password");

    // Test removal.
    cout << "\nRemoving bob: "
         << (table.remove("bob") ? "success" : "not found")
         << "\n";

    cout << "Bob still exists: "
         << (table.find("bob") ? "yes" : "no") << "\n";

    // Insert more users to demonstrate rehashing.
    cout << "\nAdding more users:\n";

    for (int i = 0; i < 12; i++) {
        string name = "user" + to_string(i);
        string salt = "salt" + to_string(i);
        string password = "pass" + to_string(i);

        table.insert(makeUser(name, salt, password));
    }

    cout << "\nFinal load factor: " << table.loadFactor() << "\n";
    cout << "Final capacity: " << table.getCapacity() << "\n";

    return 0;
}
