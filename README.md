# LRU Cache in C++

## Description
Implemented a Least Recently Used (LRU) Cache using a combination of a hash map and a doubly linked list to achieve O(1) time complexity for get and put operations.

## Data Structures Used
- `unordered_map` for fast key lookups
- Doubly linked list to track usage order

## Complexity Analysis
- Time: O(1) for get and put
- Space: O(capacity)

## Key Learnings
- Efficient data structure design
- Pointer manipulation in doubly linked lists
- Handling edge cases in cache eviction