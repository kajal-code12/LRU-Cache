# LRU Cache Implementation in C++

A high-performance Least Recently Used (LRU) Cache implementation with **O(1)** time complexity for both `get` and `put` operations.

## Features

- ✅ **O(1) Time Complexity** for all operations
- ✅ **Custom Doubly Linked List** implementation (no STL `list`)
- ✅ **Hash Map** for fast key lookups
- ✅ **Automatic Eviction** of least recently used items
- ✅ **Edge Case Handling** (capacity = 1, duplicate keys, updates)
- ✅ **Comprehensive Test Suite**

## Data Structure

The implementation uses two main components:

1. **Doubly Linked List**: Maintains access order
   - Head → Most Recently Used (MRU)
   - Tail → Least Recently Used (LRU)
   
2. **Hash Map** (`unordered_map`): Provides O(1) key lookup
   - Maps keys to node pointers in the linked list

## Architecture

```
┌─────────────────────────────────────────┐
│           LRUCache                      │
├─────────────────────────────────────────┤
│  unordered_map<int, Node*> cache        │
│  Node* head (dummy)                     │
│  Node* tail (dummy)                     │
│  int capacity                           │
└─────────────────────────────────────────┘
            │
            │ contains pointers to
            ▼
┌─────────────────────────────────────────┐
│   Doubly Linked List (Custom Nodes)    │
├─────────────────────────────────────────┤
│  [Head] ⇄ [Node1] ⇄ [Node2] ⇄ [Tail]   │
│   (MRU)                         (LRU)   │
└─────────────────────────────────────────┘
```

## API

### Constructor
```cpp
LRUCache(int capacity)
```
Creates a cache with the specified capacity.

### Methods

#### `int get(int key)`
- Returns the value associated with the key
- Returns `-1` if key not found
- Moves accessed item to front (MRU position)
- **Time Complexity**: O(1)

#### `void put(int key, int value)`
- Inserts or updates key-value pair
- If key exists, updates value and moves to front
- If cache is full, evicts LRU item before insertion
- **Time Complexity**: O(1)

## Building and Running

### Compilation
```bash
# Compile
g++ -std=c++11 -I./include src/LRUCache.cpp -o lru_cache

# Run tests
./lru_cache
```

### Expected Output
```
Running LRU Cache Tests...

Test 1: Basic get/put operations
✓ Passed

Test 2: Edge case - capacity = 1
✓ Passed

Test 3: Update existing key
✓ Passed

Test 4: Access pattern affects eviction
✓ Passed

Test 5: Larger capacity
✓ Passed

All tests passed! ✓
```

## Usage Example

```cpp
#include "LRUCache.h"

int main() {
    LRUCache cache(2);  // Capacity of 2
    
    cache.put(1, 100);   // Cache: {1=100}
    cache.put(2, 200);   // Cache: {2=200, 1=100}
    
    cache.get(1);        // Returns 100, Cache: {1=100, 2=200}
    
    cache.put(3, 300);   // Evicts key 2, Cache: {3=300, 1=100}
    
    cache.get(2);        // Returns -1 (not found)
    cache.get(3);        // Returns 300
    
    return 0;
}
```

## Implementation Details

### Key Operations

**Adding to Front (MRU Position)**
```
Before: [Head] ⇄ [A] ⇄ [B] ⇄ [Tail]
After:  [Head] ⇄ [New] ⇄ [A] ⇄ [B] ⇄ [Tail]
```

**Removing LRU Item**
```
Before: [Head] ⇄ [A] ⇄ [B] ⇄ [Tail]
After:  [Head] ⇄ [A] ⇄ [Tail]  (B removed)
```

**Moving to Front (on access)**
```
Before: [Head] ⇄ [A] ⇄ [B] ⇄ [Tail]
Get B:  [Head] ⇄ [B] ⇄ [A] ⇄ [Tail]
```

### Edge Cases Handled

1. **Capacity = 1**: Single item cache with immediate eviction
2. **Duplicate Keys**: Updates value and refreshes position
3. **Empty Cache**: Returns -1 for all gets
4. **Full Cache**: Automatic LRU eviction before insertion
5. **Invalid Capacity**: Throws exception for capacity ≤ 0

## Time & Space Complexity

| Operation | Time | Space |
|-----------|------|-------|
| `get(key)` | O(1) | - |
| `put(key, value)` | O(1) | - |
| **Total Space** | - | **O(n)** where n = capacity |

## Why This Design?

### Doubly Linked List
- **O(1) removal**: Can remove any node without traversal
- **O(1) insertion**: Can add to front instantly
- Dummy head/tail simplify edge cases

### Hash Map
- **O(1) key lookup**: Direct access to any node
- No need to traverse the list for searches

### Combined Approach
- Best of both data structures
- Achieves O(1) for all operations
- Clean separation of concerns

## License

MIT License - Feel free to use in your projects!

## Author

LRU Cache implementation demonstrating custom data structure design and algorithm optimization.