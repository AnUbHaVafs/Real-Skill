#include <bits/stdc++.h>
#include <cstdint>
using namespace std;

// Theory: https://adi22maurya.medium.com/xor-linked-list-7c540e08d986

struct Node {
    int data;
    Node* xnode;   // XOR of prev and next
};

class XORLinkedList {
private:
    Node* head;
    Node* tail;

    // XOR helper
    Node* Xor(Node* a, Node* b) {
        return reinterpret_cast<Node*>(
            reinterpret_cast<uintptr_t>(a) ^
            reinterpret_cast<uintptr_t>(b)
        );
    }

public:
    XORLinkedList() {
        head = nullptr;
        tail = nullptr;
    }

    // Insert at end
    void insert(int value) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->xnode = nullptr;

        if (!head) {
            head = tail = newNode;
        } else {
            newNode->xnode = tail;
            tail->xnode = Xor(tail->xnode, newNode);
            tail = newNode;
        }
    }

    // Print forward
    void printForward() {
        Node* curr = head;
        Node* prev = nullptr;
        Node* next;

        cout << "Forward: ";
        while (curr) {
            cout << curr->data << " ";
            next = Xor(prev, curr->xnode);
            prev = curr;
            curr = next;
        }
        cout << endl;
    }

    // Print backward
    void printBackward() {
        Node* curr = tail;
        Node* next = nullptr;
        Node* prev;

        cout << "Backward: ";
        while (curr) {
            cout << curr->data << " ";
            prev = Xor(next, curr->xnode);
            next = curr;
            curr = prev;
        }
        cout << endl;
    }

    // Slice operation (copy version)
    XORLinkedList slice(int l, int r) {
        XORLinkedList result;

        if (l > r || !head) return result;

        Node* curr = head;
        Node* prev = nullptr;
        Node* next;

        int index = 0;

        while (curr && index <= r) {
            if (index >= l) {
                result.insert(curr->data);
            }

            next = Xor(prev, curr->xnode);
            prev = curr;
            curr = next;
            index++;
        }

        return result;
    }

    // 🔥 Reverse slice in-place [l, r]
    void reverseSlice(int l, int r) {
        if (l >= r || !head) return;

        Node* curr = head;
        Node* prev = nullptr;
        Node* next;

        Node* beforeL = nullptr;
        Node* start = nullptr;
        Node* end = nullptr;
        Node* afterR = nullptr;

        int index = 0;

        // Step 1: Locate boundary nodes
        while (curr) {
            next = Xor(prev, curr->xnode);

            if (index == l - 1) beforeL = curr;
            if (index == l) start = curr;
            if (index == r) end = curr;
            if (index == r + 1) {
                afterR = curr;
                break;
            }

            prev = curr;
            curr = next;
            index++;
        }

        if (!start || !end) return;

        // Step 2: Update head and tail if needed
        if (l == 0)
            head = end;

        if (!afterR)
            tail = start;

        // Step 3: Fix beforeL link
        if (beforeL) {
            Node* prevOfBeforeL = Xor(beforeL->xnode, start);
            beforeL->xnode = Xor(prevOfBeforeL, end);
        }

        // Step 4: Fix afterR link
        if (afterR) {
            Node* nextOfAfterR = Xor(afterR->xnode, end);
            afterR->xnode = Xor(nextOfAfterR, start);
        }

        // Step 5: Fix start & end connections
        start->xnode = Xor(afterR, Xor(start->xnode, beforeL));
        end->xnode = Xor(beforeL, Xor(end->xnode, afterR));
    }
};

int main() {
    XORLinkedList list;

    list.insert(10);
    list.insert(20);
    list.insert(30);
    list.insert(40);
    list.insert(50);

    list.printForward();

    cout << "\nReverse slice from index 1 to 3\n";
    list.reverseSlice(1, 3);

    list.printForward();
    list.printBackward();

    return 0;
}