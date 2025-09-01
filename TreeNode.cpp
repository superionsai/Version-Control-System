#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <ctime>
#include <fstream>
using namespace std;

time_t getTimeStamp() {
    return chrono::system_clock::to_time_t(chrono::system_clock::now());
}

// Tree Node 
class TreeNode {
private:
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;

public:
    TreeNode* parent;
    vector<TreeNode*> children;
    bool snapshot;
    TreeNode(int version_id = 0) {
        this->version_id = version_id;
        snapshot = false;
        message = "";
        content = "";
        created_timestamp = getTimeStamp();
        snapshot_timestamp = 0;
        parent = nullptr;
    }
    string Read() { return content; }
    string Insert(string added_content) {
        if (!snapshot) {
            content += added_content;
            message = "Insert";
        } else return "Error - snapshot";
        return "Inserted";
    }
    string Update(string updated_content) {
        if (!snapshot) {
            content = updated_content;
            message = "Update";
        } else return "Error - snapshot";
        return "Updated";
    }
    string Snapshot(string msg) {
        this->message = msg;
        snapshot_timestamp = getTimeStamp();
        snapshot = true;
        return msg;
    }
    int getVersionID() { return version_id; }
    string getMessage() { return message; }
    bool isSnapshot() { return snapshot; }
};

