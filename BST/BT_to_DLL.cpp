#include <bits/stdc++.h>
using namespace std;

//////////////////////////////////////////////////////////
// Node Definition
//////////////////////////////////////////////////////////

struct Node {
    int data;
    Node* left;   // prev in DLL / left in tree
    Node* right;  // next in DLL / right in tree

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

//////////////////////////////////////////////////////////
// STEP 1: Convert Binary Tree → DLL (Inorder)
//////////////////////////////////////////////////////////

pair<Node*, Node*> convertToDLL(Node* root) {
    if (!root)
        return {NULL, NULL};

    auto leftPart = convertToDLL(root->left);
    auto rightPart = convertToDLL(root->right);

    root->left = root->right = NULL;

    // Connect left tail with root
    if (leftPart.second) {
        leftPart.second->right = root;
        root->left = leftPart.second;
    }

    // Connect root with right head
    if (rightPart.first) {
        root->right = rightPart.first;
        rightPart.first->left = root;
    }

    Node* head = leftPart.first ? leftPart.first : root;
    Node* tail = rightPart.second ? rightPart.second : root;

    return {head, tail};
}

//////////////////////////////////////////////////////////
// STEP 2: Merge Sort on DLL (Divide & Conquer)
//////////////////////////////////////////////////////////

Node* split(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast->right && fast->right->right) {
        slow = slow->right;
        fast = fast->right->right;
    }

    Node* second = slow->right;
    slow->right = NULL;
    if (second)
        second->left = NULL;

    return second;
}

Node* mergeDLL(Node* first, Node* second) {
    if (!first) return second;
    if (!second) return first;

    if (first->data < second->data) {
        first->right = mergeDLL(first->right, second);
        if (first->right)
            first->right->left = first;
        first->left = NULL;
        return first;
    } else {
        second->right = mergeDLL(first, second->right);
        if (second->right)
            second->right->left = second;
        second->left = NULL;
        return second;
    }
}

Node* mergeSortDLL(Node* head) {
    if (!head || !head->right)
        return head;

    Node* second = split(head);

    head = mergeSortDLL(head);
    second = mergeSortDLL(second);

    return mergeDLL(head, second);
}

//////////////////////////////////////////////////////////
// STEP 3: Sorted DLL → Balanced BST (O(n))
//////////////////////////////////////////////////////////

int countNodes(Node* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->right;
    }
    return count;
}

// rather than here finding middle at each node and then building BBST fro left and right. ==> TC = o(nlogn)
// We skip the upper logic by building first left subtree and this automatically moves our head to point to
// middle element and throught which head->right can be used alawys to build right subtree ==> TC = o(n)
Node* sortedDLLToBST(Node*& head, int n) {
    if (n <= 0)
        return NULL;

    // Build left subtree
    Node* left = sortedDLLToBST(head, n / 2);

    // Current node becomes root
    Node* root = head;
    root->left = left;

    // Move forward in DLL
    head = head->right;

    // Build right subtree
    root->right = sortedDLLToBST(head, n - n / 2 - 1);

    return root;
}

//////////////////////////////////////////////////////////
// Utility: Inorder Print
//////////////////////////////////////////////////////////

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

//////////////////////////////////////////////////////////
// MAIN
//////////////////////////////////////////////////////////

int main() {

    // Example Binary Tree (NOT BST)
    Node* root = new Node(10);
    root->left = new Node(30);
    root->right = new Node(15);
    root->left->left = new Node(20);
    root->right->right = new Node(5);

    // STEP 1: BT → DLL
    auto dll = convertToDLL(root);
    Node* head = dll.first;

    // STEP 2: Sort DLL
    head = mergeSortDLL(head);

    // STEP 3: DLL → Balanced BST
    int n = countNodes(head);
    Node* balancedRoot = sortedDLLToBST(head, n);

    // Verify
    cout << "Inorder of Balanced BST:\n";
    inorder(balancedRoot);

    return 0;
}