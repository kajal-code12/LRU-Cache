 #include"LRUCache.h"


LRUCache::LRUCache(int capacity) : capacity(capacity) {
    if (capacity <= 0) {
        throw std::invalid_argument("Capacity must be positive");
    }
    
    // Create dummy head and tail nodes
    head = new Node(0, 0);
    tail = new Node(0, 0);
    head->next = tail;
    tail->prev = head;
}

LRUCache::~LRUCache() {
    // Clean up all nodes
    Node* curr = head;
    while (curr != nullptr) {
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

void LRUCache::addToFront(Node* node) {
    // Insert node right after head (most recently used position)
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

void LRUCache::removeNode(Node* node) {
    // Remove node from its current position
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void LRUCache::moveToFront(Node* node) {
    // Remove from current position and add to front
    removeNode(node);
    addToFront(node);
}

LRUCache::Node* LRUCache::removeLRU() {
    // Remove the node right before tail (least recently used)
    Node* lru = tail->prev;
    if (lru == head) {
        return nullptr; // Cache is empty
    }
    removeNode(lru);
    return lru;
}

int LRUCache::get(int key) {
    // Check if key exists in cache
    auto it = cache.find(key);
    
    if (it == cache.end()) {
        // Cache miss
        return -1;
    }
    
    // Cache hit: move accessed node to front (most recently used)
    Node* node = it->second;
    moveToFront(node);
    
    return node->value;
}

void LRUCache::put(int key, int value) {
    auto it = cache.find(key);
    
    if (it != cache.end()) {
        // Key already exists: update value and move to front
        Node* node = it->second;
        node->value = value;
        moveToFront(node);
        return;
    }
    
    // Key doesn't exist: create new node
    Node* newNode = new Node(key, value);
    
    // Check if cache is at capacity
    if (cache.size() >= static_cast<size_t>(capacity)) {
        // Evict least recently used item
        Node* lru = removeLRU();
        if (lru != nullptr) {
            cache.erase(lru->key);
            delete lru;
        }
    }
    
    // Add new node to front and to cache map
    addToFront(newNode);
    cache[key] = newNode;
}

// Example usage and test cases
#include <iostream>
#include <cassert>

void runTests() {
    std::cout << "Running LRU Cache Tests...\n\n";
    
    // Test 1: Basic operations
    std::cout << "Test 1: Basic get/put operations\n";
    {
        LRUCache cache(2);
        cache.put(1, 1);
        cache.put(2, 2);
        assert(cache.get(1) == 1);
        cache.put(3, 3); // Evicts key 2
        assert(cache.get(2) == -1); // Cache miss
        cache.put(4, 4); // Evicts key 1
        assert(cache.get(1) == -1); // Cache miss
        assert(cache.get(3) == 3);
        assert(cache.get(4) == 4);
        std::cout << "✓ Passed\n\n";
    }
    
    // Test 2: Capacity = 1
    std::cout << "Test 2: Edge case - capacity = 1\n";
    {
        LRUCache cache(1);
        cache.put(1, 1);
        assert(cache.get(1) == 1);
        cache.put(2, 2);
        assert(cache.get(1) == -1);
        assert(cache.get(2) == 2);
        std::cout << "✓ Passed\n\n";
    }
    
    // Test 3: Update existing key
    std::cout << "Test 3: Update existing key\n";
    {
        LRUCache cache(2);
        cache.put(1, 1);
        cache.put(2, 2);
        cache.put(1, 10); // Update key 1
        assert(cache.get(1) == 10);
        cache.put(3, 3); // Should evict key 2 (not key 1)
        assert(cache.get(2) == -1);
        assert(cache.get(1) == 10);
        std::cout << "✓ Passed\n\n";
    }
    
    // Test 4: Access pattern changes LRU order
    std::cout << "Test 4: Access pattern affects eviction\n";
    {
        LRUCache cache(2);
        cache.put(1, 1);
        cache.put(2, 2);
        cache.get(1); // Access key 1, making key 2 LRU
        cache.put(3, 3); // Should evict key 2
        assert(cache.get(2) == -1);
        assert(cache.get(1) == 1);
        assert(cache.get(3) == 3);
        std::cout << "✓ Passed\n\n";
    }
    
    // Test 5: Large capacity
    std::cout << "Test 5: Larger capacity\n";
    {
        LRUCache cache(5);
        for (int i = 1; i <= 5; i++) {
            cache.put(i, i * 10);
        }
        assert(cache.size() == 5);
        cache.put(6, 60); // Evicts key 1
        assert(cache.get(1) == -1);
        assert(cache.get(2) == 20);
        std::cout << "✓ Passed\n\n";
    }
    
    std::cout << "All tests passed! ✓\n";
}

int main() {
    runTests();
    return 0;
}