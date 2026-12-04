// include/util/lru_cache.h
//
// YOU IMPLEMENT (this whole file; it is a template). Spec §4.2.
//
// A fixed-capacity cache that evicts the Least Recently Used entry.
// Both get() and put() must be O(1) (expected), so it is built from two
// structures that point at the same nodes:
//
//   std::unordered_map<Key, Node*>   finds a key's node in O(1)
//   a doubly linked list of Nodes    keeps recency order:
//        head_ = most recently used ... tail_ = least recently used
//
// Rules for this file:
//   * Write the doubly linked list yourself (Node with prev/next pointers,
//     new/delete inside this class only). Do NOT use std::list, std::deque
//     or std::forward_list (don't even #include their headers), or a
//     std::vector you shift around (spec §7.3).
//   * std::unordered_map is allowed (and expected) for the key -> Node* index.
//   * No leaks, no double frees: ASan runs on every test.

#pragma once
#include <cstddef>
#include <functional>
#include <unordered_map>
#include <utility>
#include <vector>

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class LruCache {
public:
    struct Stats {
        std::size_t hits = 0;        // get() found the key
        std::size_t misses = 0;      // get() did not find the key
        std::size_t evictions = 0;   // put() removed the LRU entry to make room
    };

    // A cache holding at most `capacity` entries. Capacity 0 is legal: such a
    // cache never stores anything (every get() is a miss).
    explicit LruCache(std::size_t capacity) : capacity_(capacity) {}

    // Frees every node.
    ~LruCache() { clear(); }

    // Copying a cache of raw-pointer nodes is not needed; forbid it.
    LruCache(const LruCache&) = delete;
    LruCache& operator=(const LruCache&) = delete;

    // Hit: marks the entry most recently used, counts a hit, and returns a
    //      pointer to its value (valid until the next put/erase/clear).
    // Miss: counts a miss and returns nullptr.
    const Value* get(const Key& key) { 
        auto it = map_.find(key);
        if (it == map_.end()){  //if key doesnt exist, increment misses & return nullptr
            stats_.misses++;
            return nullptr;
        }
        else{
            stats_.hits++; // increment hits
            Node* n = it->second; //create pointer & set = to map pointer
            move_to_front(n);
            return &n->value; // return address of value
        }
    }

    // Key present: replaces its value and marks it most recently used (no
    //   eviction, no hit/miss counted).
    // Key absent: if the cache is full, evicts the least recently used entry
    //   (counting one eviction), then inserts the new entry as most recently
    //   used. With capacity 0, does nothing.
    void put(const Key& key, Value value) {
        if(capacity_ == 0){ //does nothing if capacity is 0
        return;
        }
        auto it = map_.find(key);
        if(it != map_.end()){ // if key exists, point to node and replace its value with value, then move it to front
            Node* n = it->second;
            n->value = value;
            move_to_front(n);
            return;
        }
        if(map_.size() >= capacity_){ //evicts if capacity is full
        Node* victim = tail_; //node that points to tail
        unlink(victim); //unlinks tail node
        map_.erase(victim->key); //removes its key from map
        delete victim; //frees the nodes memory
        stats_.evictions++; // increment evictions stat
        }

        Node* n = new Node{key, std::move(value), nullptr, nullptr}; //create new node
        map_[key] = n; //insert key and its pointer into map
        push_front(n); //push to front
    }

    // True if the key is cached. Does NOT change recency or stats.
    bool contains(const Key& key) const { //if key exists, true. otherwise false
        if (map_.find(key) != map_.end())
            return true;
        else{
            return false;
        }
    }

    // Removes the key if present (not an eviction). Returns whether it was.
    bool erase(const Key& key) {
        auto it = map_.find(key);
         if(it == map_.end()){ // if key doesn't exist, return false.
            return false;
        }
        else {
            Node* n = it->second; //gets pointer of node
            unlink(n); //unlinks node
            map_.erase(n->key); //erases key of node
            delete n; //frees the nodes memory
            return true;
        }
    }

    // Removes every entry. Stats are kept.
    void clear() {
        Node* n = head_;
        while(n != nullptr){ //while theres still a node
            Node* nextn = n->next;
            delete n; //delete all n
            n = nextn;
        }
        map_.clear(); //clear memory
        head_ = nullptr; //set head to null
        tail_ = nullptr; //set tail to null
    }

    std::size_t size() const noexcept { return map_.size(); }
    std::size_t capacity() const noexcept { return capacity_; }
    Stats       stats() const noexcept { return stats_; }

    // Keys from most to least recently used, by walking the list from head_.
    // Used by the tests to check your recency order.
    std::vector<Key> keys_mru_to_lru() const {
        std::vector<Key> out;
        for (Node* n = head_; n != nullptr; n = n->next) out.push_back(n->key);
        return out;
    }

private:
    struct Node {
        Key   key;
        Value value;
        Node* prev;
        Node* next;
    };

    void unlink(Node* n) { //unlinks node without deleting it
        if(n->prev != nullptr) { //if node has previous neighbor
            n->prev->next = n->next; // make previous node point to next node
        }
        else{
            head_ = n->next; //makes the next node the head if was previously head
        }
        if(n->next != nullptr) {
            n->next->prev = n->prev; // makes next node point to previous node
        }
        else {
            tail_ = n->prev; //makes previous node tail if was previously tail
        }
        n->prev = nullptr;
        n->next = nullptr;
    }

    void push_front(Node* n){ //puts unlinked node to front
        n->prev = nullptr; // previous points to null
        n->next = head_; //next points to old head
        if(head_ != nullptr){
            head_->prev = n; // points old head's previous to n
        }
        else {
            tail_ = n; //if first node, sets as tail as well
        }
        head_ = n; //sets n as new head
    }

    void move_to_front(Node* n) {
        if(n == head_){ //cannot move to front if already the front
            return;
        }
        else{ //unlinks and pushes node to front
            unlink(n); 
            push_front(n);
        }
    }

    // ===== YOUR HELPERS AND MEMBERS =====
    // Suggested helpers: unlink(Node*), push_front(Node*), move_to_front(Node*).
    // Clue for unlink(n): four cases. If n has a prev, prev->next skips n,
    // otherwise n was head_ and head_ moves to n->next. Likewise, if n has
    // a next, next->prev skips n, otherwise n was tail_ and tail_ moves to
    // n->prev. Unlinking the only node leaves head_ == tail_ == nullptr.
    // Spec Appendix B lists every pointer write.

    std::unordered_map<Key, Node*, Hash> map_;
    Node*       head_ = nullptr;
    Node*       tail_ = nullptr;
    std::size_t capacity_;
    Stats       stats_;
};
