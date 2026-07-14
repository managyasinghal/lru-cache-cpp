/*
 * LRU Cache — In-Memory Cache Engine (from scratch)
 * ---------------------------------------------------
 * Core idea: combine a hash map (O(1) lookup) with a doubly linked list
 * (O(1) reordering) so that BOTH get() and put() run in O(1) time.
 * A hash map alone can't tell you what's "least recently used" without
 * scanning everything; a linked list alone can't look up a key in O(1).
 * Together, they solve both problems at once.
 *
 * List ordering convention:
 *   head <-> [most recently used] <-> ... <-> [least recently used] <-> tail
 * head and tail are DUMMY sentinel nodes (hold no real data). This removes
 * every "is the list empty / is this the only node" edge case from the
 * insert/remove logic.
 *
 * Build:  g++ -std=c++17 -O2 -o lru_cache lru_cache.cpp
 * Run:    ./lru_cache [capacity]      (capacity defaults to 3)
 */

#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <iomanip>

using namespace std;

struct Node {
    string key;
    string value;
    Node* prev;
    Node* next;
    Node(string k, string v) : key(move(k)), value(move(v)), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    unordered_map<string, Node*> table;   // key -> Node*  (O(1) lookup)
    Node* head;                            // dummy: most-recently-used side
    Node* tail;                            // dummy: least-recently-used side

    long long hits = 0;
    long long misses = 0;

    // Insert node right after head (marks it as most recently used)
    void addToFront(Node* node) {
        node->prev = head;
        node->next = head->next;
        head->next->prev = node;
        head->next = node;
    }

    // Unlink a node from wherever it currently sits in the list
    void unlink(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void moveToFront(Node* node) {
        unlink(node);
        addToFront(node);
    }

    // Remove and return the node right before tail (the actual LRU victim)
    Node* evictVictim() {
        Node* victim = tail->prev;
        unlink(victim);
        return victim;
    }

public:
    explicit LRUCache(int cap) : capacity(cap) {
        head = new Node("", "");
        tail = new Node("", "");
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }

    // Returns true + fills value on hit, returns false on miss
    bool get(const string& key, string& value) {
        auto it = table.find(key);
        if (it == table.end()) {
            misses++;
            return false;
        }
        hits++;
        Node* node = it->second;
        moveToFront(node);
        value = node->value;
        return true;
    }

    void put(const string& key, const string& value) {
        auto it = table.find(key);
        if (it != table.end()) {
            // Key already exists: update value, mark as most recently used
            it->second->value = value;
            moveToFront(it->second);
            return;
        }

        Node* node = new Node(key, value);
        addToFront(node);
        table[key] = node;

        if ((int)table.size() > capacity) {
            Node* victim = evictVictim();
            cout << "  (evicted \"" << victim->key << "\" -- least recently used)\n";
            table.erase(victim->key);
            delete victim;
        }
    }

    void printCache() const {
        cout << "Cache [MRU -> LRU], capacity " << capacity << "/" << table.size() << " used: ";
        Node* curr = head->next;
        if (curr == tail) cout << "(empty)";
        while (curr != tail) {
            cout << "[" << curr->key << ":" << curr->value << "] ";
            curr = curr->next;
        }
        cout << "\n";
    }

    void printStats() const {
        long long total = hits + misses;
        double rate = total == 0 ? 0.0 : (100.0 * (double)hits / (double)total);
        cout << "Hits: " << hits << "  Misses: " << misses
             << "  Hit rate: " << fixed << setprecision(1) << rate << "%\n";
    }
};

void printHelp() {
    cout << "\nCommands:\n"
         << "  put <key> <value>   Insert or update a key (single-word key/value)\n"
         << "  get <key>           Look up a key (counts as a hit or a miss)\n"
         << "  view                Show current cache contents, MRU -> LRU\n"
         << "  stats               Show hit/miss counts and hit rate\n"
         << "  help                Show this message\n"
         << "  exit                Quit\n\n";
}

int main(int argc, char* argv[]) {
    int capacity = 3;
    if (argc > 1) {
        try {
            capacity = stoi(argv[1]);
        } catch (...) {
            cout << "Invalid capacity argument, defaulting to 3.\n";
            capacity = 3;
        }
    }
    if (capacity <= 0) {
        cout << "Capacity must be a positive integer, defaulting to 3.\n";
        capacity = 3;
    }

    LRUCache cache(capacity);
    cout << "LRU Cache CLI (capacity = " << capacity << "). Type 'help' for commands.\n";

    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) break;

        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd.empty()) continue;

        if (cmd == "put") {
            string key, value;
            iss >> key >> value;
            if (key.empty() || value.empty()) {
                cout << "Usage: put <key> <value>\n";
                continue;
            }
            cache.put(key, value);
            cache.printCache();
        } else if (cmd == "get") {
            string key;
            iss >> key;
            if (key.empty()) {
                cout << "Usage: get <key>\n";
                continue;
            }
            string value;
            if (cache.get(key, value)) {
                cout << "HIT: " << value << "\n";
            } else {
                cout << "MISS\n";
            }
            cache.printCache();
        } else if (cmd == "view") {
            cache.printCache();
        } else if (cmd == "stats") {
            cache.printStats();
        } else if (cmd == "help") {
            printHelp();
        } else if (cmd == "exit" || cmd == "quit") {
            break;
        } else {
            cout << "Unknown command. Type 'help'.\n";
        }
    }

    return 0;
}
