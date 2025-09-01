#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <fstream>
#include "HashMap.cpp"
#include "TreeNode.cpp"
#include "FileVersionTree.cpp"
#include <functional>
#include <vector>
using namespace std;

// ---------------- Heap Storage ----------------
class HeapStorage {
private:
    vector<FileVersionTree*> data;
    function<bool(FileVersionTree*, FileVersionTree*)> compare;

    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (compare(data[parent], data[idx])) {
                swap(data[parent], data[idx]);
                idx = parent;
            } else break;
        }
    }

    void heapifyDown(int idx) {
        int size = data.size();
        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int largest = idx;
            if (left < size && compare(data[largest], data[left])) largest = left;
            if (right < size && compare(data[largest], data[right])) largest = right;
            if (largest != idx) {
                swap(data[idx], data[largest]);
                idx = largest;
            } else break;
        }
    }

public:
    HeapStorage(function<bool(FileVersionTree*, FileVersionTree*)> cmp) { compare = cmp; }

    void push(FileVersionTree* node) {
        data.push_back(node);
        heapifyUp(data.size() - 1);
    }

    FileVersionTree* top() {
        if (data.empty()) return nullptr;
        return data[0];
    }

    void heapify() {
        for (int i = data.size() / 2 - 1; i >= 0; i--) heapifyDown(i);
    }

    void printHeap() {
        for (auto f : data) {
            cout << f->getFilename() << " (v=" << f->getTotalVersions()
                 << ", acc=" << f->getAccessCount()
                 << ", mod=" << f->getLastModified() << ")" << endl;
        }
    }
};

