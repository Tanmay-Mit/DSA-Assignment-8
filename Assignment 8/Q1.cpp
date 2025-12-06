/*
    1. Write program using functions for binary tree traversals: Pre-order, In-order and Post
    order using recursive approach.
*/

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int value)
    {
        data = value;
        left = right = nullptr;
    }
};

// Create a binary tree (recursive input)
Node *createTree()
{
    int value;
    cout << "Enter value (-1 for no node): ";
    cin >> value;

    if (value == -1)
        return nullptr;

    Node *newNode = new Node(value);

    cout << "Enter left child of " << value << endl;
    newNode->left = createTree();

    cout << "Enter right child of " << value << endl;
    newNode->right = createTree();

    return newNode;
}

// Pre-order traversal (Root, Left, Right)
void preorder(Node *root)
{
    if (root == nullptr)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// In-order traversal (Left, Root, Right)
void inorder(Node *root)
{
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Post-order traversal (Left, Right, Root)
void postorder(Node *root)
{
    if (root == nullptr)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int main()
{
    cout << "Create the binary tree:\n";
    Node *root = createTree();

    cout << "\nPre-order Traversal: ";
    preorder(root);

    cout << "\nIn-order Traversal: ";
    inorder(root);

    cout << "\nPost-order Traversal: ";
    postorder(root);

    cout << endl;
    return 0;
}
