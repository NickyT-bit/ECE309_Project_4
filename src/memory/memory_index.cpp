// src/memory/memory_index.cpp — YOU IMPLEMENT. Spec §4.3.

#include "memory/memory_index.h"

MemoryIndex::~MemoryIndex() {
clear(); // free all nodes
}

bool MemoryIndex::insert(MemoryRecord rec) {
    Node* n = root_;
    Node* parent = nullptr; //create pointer for connecting new node to a parent
    while (n != nullptr) { //keep going until nullptr is hit
        if(n->rec.id == rec.id){ //no duplicates
            return false;
        }
        parent = n; //set parent to n before moving the node
        if(n->rec.id < rec.id){ //compare current n to created id, move right if less and move left if greater
            n = n->right;
        }
        else{
            n = n->left;
        }
    }
    Node* new_node = new Node{rec, nullptr, nullptr}; //actually creating the new node
    if(parent == nullptr){ //if tree is empty
        root_ = new_node;
    }
    else if (rec.id < parent->rec.id) { //if the value is less than parent, make the node on the left of the parent. otherwise make it on the right
        parent->left = new_node;
    }
    else {
        parent->right = new_node;
    }
    count_++;
    return true;
}

const MemoryRecord* MemoryIndex::find(std::uint64_t id) const {
    Node* n = root_; //creates pointer at root node
    while(n != nullptr) { //keeps going until through all necessary nodes
        if(n->rec.id == id){ //returns address of memory record if its found
            return &n->rec;
        }
        else if(n->rec.id < id) { //moves to right child if id greater than current id
            n = n->right;
        }
        else{ //moves to left child if id less than current id
            n = n->left;
        }
    }
    return nullptr; //return nullptr if node isn't found
}

bool MemoryIndex::remove(std::uint64_t id) {
    bool removed = false; //declare removed
root_ = remove_node(root_, id, &removed); //run the helper command to remove node right below
if (removed){
    count_--; //decrement the count
}
return removed; //return the removed
}

MemoryIndex::Node* MemoryIndex::remove_node(Node* n, std::uint64_t id, bool* removed) {
if(n == nullptr){ //if empty return nullptr
    return nullptr;
}
if(id < n->rec.id){ //search left
    n->left = remove_node(n->left, id, removed);
}
else if (id > n-> rec.id){ //search right
    n->right = remove_node(n->right, id, removed);
}
else{ //actually at the correct node
    *removed = true;
    if(n->left == nullptr){ //if no left child
        Node* right = n->right;
        delete n;
        return right;
    }
    if(n->right == nullptr){ //if no right child
        Node* left = n->left;
        delete n;
        return left;
    }
    Node* successor = n->right;  //finds next successor node, going to the left of the right child
    while(successor->left != nullptr){
        successor = successor->left;
    }
    n->rec = successor->rec;
    n->right = remove_node(n->right, successor->rec.id, removed); //remove the successor node
}
return n;
}

void MemoryIndex::destroy(Node* n) {
    if(n == nullptr){
        return;
    }
    destroy(n->left);
    destroy(n->right);
    delete n;
}

std::size_t MemoryIndex::size() const noexcept { return count_; }

std::size_t MemoryIndex::height() const {
    std::size_t result = height_of(root_); //use helper function created
    return result; //return the result

}
    std::size_t MemoryIndex::height_of(const Node* n) {
        if(n == nullptr){ //return 0 if no nodes
            return 0;
        }
        std::size_t left_height = height_of(n->left);
        std::size_t right_height = height_of(n->right);
        if (left_height > right_height){ //find height of left and right direction, and return the greater value of the two + 1
            return 1 + left_height;
        }
        else {
            return 1 + right_height;
        }
    }

void MemoryIndex::for_each_in_order(const std::function<void(const MemoryRecord&)>& fn) const {
in_order(root_, fn); //gets order from root to fn
}
void MemoryIndex::in_order(const Node* n,
    const std::function<void(const MemoryRecord&)>& fn) {
        if (n == nullptr){ //if nothing left of branch, return
            return;
        }
        in_order(n->left, fn); //visit smaller IDs
        fn(n->rec); //process current record
        in_order(n->right, fn); // visit larger IDs
}

void MemoryIndex::clear() {
destroy(root_); //destroy all nodes
root_ = nullptr; //set root = to nullptr
count_ = 0; //reset count
}
