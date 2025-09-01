#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <fstream>
#include "TreeNode.cpp"
using namespace std;

// HashMap (int -> TreeNode*) 
class HashMap {
private:
    struct HashNode {
        int key;
        TreeNode* value;
        HashNode* next;
        HashNode(int k, TreeNode* v) : key(k), value(v), next(nullptr) {}
    };

    vector<HashNode*> table;
    int capacity;
    int size;

    int hashFunc(int key) {
        return key % capacity;
    }

public:
    HashMap(int cap = 101) {
        capacity = cap;
        table.resize(capacity, nullptr);
        size = 0;
    }

    void put(int key, TreeNode* value) {
        int idx = hashFunc(key);
        HashNode* head = table[idx];
        while (head != nullptr) {
            if (head->key == key) {
                head->value = value; // update existing
                return;
            }
            head = head->next;
        }
        HashNode* newNode = new HashNode(key, value);
        newNode->next = table[idx];
        table[idx] = newNode;
        size++;
    }

    TreeNode* get(int key) {
        int idx = hashFunc(key);
        HashNode* head = table[idx];
        while (head != nullptr) {
            if (head->key == key) return head->value;
            head = head->next;
        }
        return nullptr; // not found
    }

    void remove(int key) {
        int idx = hashFunc(key);
        HashNode* head = table[idx];
        HashNode* prev = nullptr;
        while (head != nullptr) {
            if (head->key == key) {
                if (prev) prev->next = head->next;
                else table[idx] = head->next;
                delete head;
                size--;
                return;
            }
            prev = head;
            head = head->next;
        }
    }

    bool contains(int key) {
        return get(key) != nullptr;
    }

    int getSize() { return size; }
};
