#include <iostream>
#include "TreeNode.cpp"
#include "FileVersionTree.cpp"
#include "HeapStorage.cpp"

using namespace std;

int main() {
    HeapStorage versionsHeap([](FileVersionTree* a, FileVersionTree* b) {
        return a->getTotalVersions() < b->getTotalVersions();
    });
    HeapStorage modifiedHeap([](FileVersionTree* a, FileVersionTree* b) {
        return a->getLastModified() < b->getLastModified();
    });
    HeapStorage accessHeap([](FileVersionTree* a, FileVersionTree* b) {
        return a->getAccessCount() < b->getAccessCount();
    });

    FileVersionTree* file1 = new FileVersionTree("file1.txt");
    FileVersionTree* file2 = new FileVersionTree("file2.txt");
    FileVersionTree* file3 = new FileVersionTree("file3.txt");

    versionsHeap.push(file1);
    versionsHeap.push(file2);
    versionsHeap.push(file3);

    modifiedHeap.push(file1);
    modifiedHeap.push(file2);
    modifiedHeap.push(file3);

    accessHeap.push(file1);
    accessHeap.push(file2);
    accessHeap.push(file3);

    cout << "\n--- File 1 Operations ---\n";
    file1->insert("Hello ");
    file1->insert("World!");
    file1->snapshot("Snapshot after greeting");
    file1->update("Hello Modified World!");
    file1->read();
    file1->read();

    cout << "\n--- File 2 Operations ---\n";
    file2->insert("Second file content");
    file2->snapshot("Initial commit");
    file2->read();

    cout << "\n--- File 3 Operations ---\n";
    file3->insert("Third file");
    file3->update("Third file updated");
    file3->snapshot("Stable release");
    file3->read();

    versionsHeap.heapify();
    modifiedHeap.heapify();
    accessHeap.heapify();

    cout << "\n=== Heap Results ===\n";
    cout << "Most versions: " << versionsHeap.top()->getFilename()
         << " (" << versionsHeap.top()->getTotalVersions() << " versions)\n";
    cout << "Most recently modified: " << modifiedHeap.top()->getFilename()
         << " (timestamp: " << modifiedHeap.top()->getLastModified() << ")\n";
    cout << "Most accessed: " << accessHeap.top()->getFilename()
         << " (" << accessHeap.top()->getAccessCount() << " reads)\n";

    cout << "\n--- Rollback Demo ---\n";
    file1->rollback(0);
    file1->read();

    cout << "\n=== File Histories ===\n";
    cout << "History of " << file1->getFilename() << ":\n";
    file1->printHistory();
    cout << "\nHistory of " << file2->getFilename() << ":\n";
    file2->printHistory();
    cout << "\nHistory of " << file3->getFilename() << ":\n";
    file3->printHistory();

    cout << "\n=== Heap States ===\n";
    cout << "By versions:\n"; versionsHeap.printHeap();
    cout << "By last modified:\n"; modifiedHeap.printHeap();
    cout << "By access count:\n"; accessHeap.printHeap();
    return 0;
}

/*
--- File 1 Operations ---
[Insert] file1.txt content updated: Hello 
[Insert] file1.txt content updated: Hello World!
[Snapshot] Created snapshot: Snapshot after greeting
[Update] file1.txt updated: Hello Modified World!
[Read] file1.txt content: Hello Modified World!
[Read] file1.txt content: Hello Modified World!

--- File 2 Operations ---
[Insert] file2.txt content updated: Second file content
[Snapshot] Created snapshot: Initial commit
[Read] file2.txt content: Second file content

--- File 3 Operations ---
[Insert] file3.txt content updated: Third file
[Update] file3.txt updated: Third file updated
[Snapshot] Created snapshot: Stable release
[Read] file3.txt content: Third file updated

=== Heap Results ===
Most versions: file1.txt (3 versions)
Most recently modified: file3.txt (timestamp: TIMESTAMP3)
Most accessed: file1.txt (3 reads)

--- Rollback Demo ---
[Rollback] Rolled back file1.txt to version 0
[Read] file1.txt content: Hello 

=== File Histories ===
History of file1.txt:
Version 0: "Hello " | Snapshot: (none) | Timestamp: TIMESTAMP1
Version 1: "Hello World!" | Snapshot: Snapshot after greeting | Timestamp: TIMESTAMP2
Version 2: "Hello Modified World!" | Snapshot: (none) | Timestamp: TIMESTAMP3

History of file2.txt:
Version 0: "Second file content" | Snapshot: Initial commit | Timestamp: TIMESTAMP4

History of file3.txt:
Version 0: "Third file" | Snapshot: (none) | Timestamp: TIMESTAMP5
Version 1: "Third file updated" | Snapshot: Stable release | Timestamp: TIMESTAMP6

=== Heap States ===
By versions:
file1.txt (3 versions)
file3.txt (2 versions)
file2.txt (1 versions)

By last modified:
file3.txt (timestamp: TIMESTAMP6)
file2.txt (timestamp: TIMESTAMP4)
file1.txt (timestamp: TIMESTAMP3)

By access count:
file1.txt (3 reads)
file2.txt (1 reads)
file3.txt (1 reads)
*/
