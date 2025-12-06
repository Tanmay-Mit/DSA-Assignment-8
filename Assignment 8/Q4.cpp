/*
    4. Write a program to determine whether a given binary tree is a BST or not.
*/

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// Simple tree creation (recursive)
Node *createTree()
{
    int value;
    cout << "Enter node value (-1 for no node): ";
    cin >> value;

    if (value == -1)
        return nullptr;

    Node *root = new Node(value);
    cout << "Enter left child of " << value << endl;
    root->left = createTree();
    cout << "Enter right child of " << value << endl;
    root->right = createTree();

    return root;
}

// Helper to check BST using inorder traversal
bool isBSTUtil(Node *root, int &prev, bool &first)
{
    if (!root)
        return true;

    if (!isBSTUtil(root->left, prev, first))
        return false;

    if (!first && root->data <= prev)
        return false;

    prev = root->data;
    first = false;

    return isBSTUtil(root->right, prev, first);
}

bool isBST(Node *root)
{
    int prev = 0;
    bool first = true;
    return isBSTUtil(root, prev, first);
}

int main()
{
    cout << "Create the binary tree:\n";
    Node *root = createTree();

    if (isBST(root))
        cout << "\nThe given tree IS a Binary Search Tree.\n";
    else
        cout << "\nThe given tree is NOT a Binary Search Tree.\n";

    return 0;
}
