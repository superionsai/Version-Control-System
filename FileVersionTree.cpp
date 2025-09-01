#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <fstream>
#include "HashMap.cpp"
#include "TreeNode.cpp"

// File Version Tree 
class FileVersionTree {
private:
    TreeNode* root;
    string filename;
    TreeNode* active_version;
    HashMap versions;
    int total_versions;
    int access_count;
    time_t last_modified;

public:
    FileVersionTree(string fname) {
        filename = fname;
        root = new TreeNode(0);
        root->Insert("");
        total_versions = 1;
        active_version = root;
        versions.put(0, root);
        last_modified = getTimeStamp();
        access_count = 0;
    }

    string getFilename() const { return filename; }
    int getTotalVersions() const { return total_versions; }
    int getAccessCount() const { return access_count; }
    time_t getLastModified() const { return last_modified; }

    string read() {
        access_count++;
        cout << "[Read " << filename << "]: " << active_version->Read() << endl;
        return active_version->Read();
    }

    void insert(string content) {
        last_modified = getTimeStamp();
        if (active_version->isSnapshot()) {
            TreeNode* newNode = new TreeNode(total_versions);
            newNode->Update(active_version->Read());
            newNode->Insert(content);
            newNode->parent = active_version;
            active_version->children.push_back(newNode);
            versions.put(total_versions, newNode);
            total_versions++;
            active_version = newNode;
        } else {
            active_version->Insert(content);
        }
    }

    void update(string content) {
        last_modified = getTimeStamp();
        if (active_version->isSnapshot()) {
            TreeNode* newNode = new TreeNode(total_versions);
            newNode->Update(content);
            newNode->parent = active_version;
            active_version->children.push_back(newNode);
            versions.put(total_versions, newNode);
            total_versions++;
            active_version = newNode;
        } else {
            active_version->Update(content);
        }
    }

    void snapshot(string message) {
        last_modified = getTimeStamp();
        active_version->Snapshot(message);
    }

    void rollback(int version_id) {
        TreeNode* node = versions.get(version_id);
        if (node != nullptr) {
            active_version = node;
        } else {
            cout << "Error: version not found" << endl;
        }
    }

    void printHistory() {
        cout << "Total versions: " << total_versions << endl;
        for (int i = 0; i < total_versions; i++) {
            TreeNode* node = versions.get(i);
            if (node != nullptr) {
                if (node->isSnapshot())
                    cout << "Version " << i << " [snapshot] - message: " << node->getMessage() << endl;
                else
                    cout << "Version " << i << " - message: " << node->getMessage() << endl;
            }
        }
    }
};

