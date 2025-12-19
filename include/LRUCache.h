#ifndef LRUCACHE_H
#define LRUCACHE_H

#include <unordered_map>
#include <stdexcept>

class LRUCache {
private:
    // Custom doubly linked list node
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;
        
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };
    
    int capacity;
    std::unordered_map<int, Node*> cache; // key -> node pointer
    Node* head; // Most recently used (dummy head)
    Node* tail; // Least recently used (dummy tail)
    
    // Helper functions
    void addToFront(Node* node);
    void removeNode(Node* node);
    void moveToFront(Node* node);
    Node* removeLRU();
    
public:
    LRUCache(int capacity);
    ~LRUCache();
    
    int get(int key);
    void put(int key, int value);
    
    // Utility function for testing
    int size() const { return cache.size(); }
};

#endif // LRUCACHE_H