/*
    2. Implement following functions for Binary Search Trees
    (a) Search a given item (Recursive & Non-Recursive)
    (b) Maximum element of the BST
    (c) Minimum element of the BST
    (d) In-order successor of a given node the BST
    (e) In-order predecessor of a given node the BST
*/

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

// Create new node
Node *createNode(int value)
{
    Node *p = new Node;
    p->data = value;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

// Insert into BST
Node *insert(Node *root, int value)
{
    if (root == nullptr)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Recursive search
Node *searchRecursive(Node *root, int key)
{
    if (root == nullptr || root->data == key)
        return root;

    if (key < root->data)
        return searchRecursive(root->left, key);

    return searchRecursive(root->right, key);
}

// Iterative search
Node *searchIterative(Node *root, int key)
{
    Node *temp = root;

    while (temp != nullptr)
    {
        if (temp->data == key)
            return temp;
        if (key < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }
    return nullptr;
}

// Find minimum
Node *findMin(Node *root)
{
    if (root == nullptr)
        return nullptr;
    while (root->left != nullptr)
        root = root->left;
    return root;
}

// Find maximum
Node *findMax(Node *root)
{
    if (root == nullptr)
        return nullptr;
    while (root->right != nullptr)
        root = root->right;
    return root;
}

// Inorder successor (smallest value greater than node)
Node *inorderSuccessor(Node *root, Node *target)
{
    if (target == nullptr)
        return nullptr;

    // Case 1: right subtree exists
    if (target->right != nullptr)
        return findMin(target->right);

    // Case 2: no right subtree
    Node *succ = nullptr;
    Node *cur = root;

    while (cur != nullptr)
    {
        if (target->data < cur->data)
        {
            succ = cur;
            cur = cur->left;
        }
        else if (target->data > cur->data)
        {
            cur = cur->right;
        }
        else
        {
            break;
        }
    }
    return succ;
}

// Inorder predecessor (largest value smaller than node)
Node *inorderPredecessor(Node *root, Node *target)
{
    if (target == nullptr)
        return nullptr;

    // Case 1: left subtree exists
    if (target->left != nullptr)
        return findMax(target->left);

    // Case 2: no left subtree
    Node *pred = nullptr;
    Node *cur = root;

    while (cur != nullptr)
    {
        if (target->data > cur->data)
        {
            pred = cur;
            cur = cur->right;
        }
        else if (target->data < cur->data)
        {
            cur = cur->left;
        }
        else
        {
            break;
        }
    }
    return pred;
}

int main()
{
    Node *root = nullptr;

    int values[] = {20, 8, 22, 4, 12, 10, 14};
    for (int v : values)
        root = insert(root, v);

    cout << "BST created.\n";

    Node *x = searchRecursive(root, 12);
    cout << "Search recursive (12): " << (x ? "Found" : "Not found") << endl;

    x = searchIterative(root, 12);
    cout << "Search iterative (12): " << (x ? "Found" : "Not found") << endl;

    cout << "Minimum: " << findMin(root)->data << endl;
    cout << "Maximum: " << findMax(root)->data << endl;

    Node *node10 = searchIterative(root, 10);
    Node *succ = inorderSuccessor(root, node10);
    Node *pred = inorderPredecessor(root, node10);

    cout << "Successor of 10: " << (succ ? to_string(succ->data) : "None") << endl;
    cout << "Predecessor of 10: " << (pred ? to_string(pred->data) : "None") << endl;

    return 0;
}