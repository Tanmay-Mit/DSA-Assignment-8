/*
    3. Write a program for Binary Search Tree (BST) having functions for:
       (a) Insert an element (no duplicates allowed)
       (b) Delete an existing element
       (c) Maximum depth of BST
       (d) Minimum depth of BST
*/

#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

class BST
{
private:
    Node *root;

    Node *insertNode(Node *node, int value)
    {
        if (!node)
            return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);
        else
            cout << "Duplicate value not allowed.\n";

        return node;
    }

    Node *findMin(Node *node)
    {
        while (node && node->left)
            node = node->left;
        return node;
    }

    Node *deleteNode(Node *node, int value)
    {
        if (!node)
            return node;

        if (value < node->data)
            node->left = deleteNode(node->left, value);
        else if (value > node->data)
            node->right = deleteNode(node->right, value);
        else
        {
            if (!node->left && !node->right)
            {
                delete node;
                return nullptr;
            }
            else if (!node->left)
            {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right)
            {
                Node *temp = node->left;
                delete node;
                return temp;
            }

            Node *temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }
        return node;
    }

    int maxDepth(Node *node)
    {
        if (!node)
            return 0;
        int leftDepth = maxDepth(node->left);
        int rightDepth = maxDepth(node->right);
        return 1 + max(leftDepth, rightDepth);
    }

    int minDepth(Node *node)
    {
        if (!node)
            return 0;
        int leftDepth = minDepth(node->left);
        int rightDepth = minDepth(node->right);

        if (!node->left)
            return 1 + rightDepth;
        if (!node->right)
            return 1 + leftDepth;

        return 1 + min(leftDepth, rightDepth);
    }

    void inorder(Node *node)
    {
        if (!node)
            return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

public:
    BST() : root(nullptr) {}

    void insert(int value)
    {
        root = insertNode(root, value);
    }

    void deleteValue(int value)
    {
        root = deleteNode(root, value);
    }

    int getMaxDepth()
    {
        return maxDepth(root);
    }

    int getMinDepth()
    {
        return minDepth(root);
    }

    void display()
    {
        cout << "In-order Traversal: ";
        inorder(root);
        cout << endl;
    }
};

int main()
{
    BST tree;
    int choice, value;

    do
    {
        cout << "\nMenu:\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Display\n";
        cout << "4. Maximum Depth\n";
        cout << "5. Minimum Depth\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            tree.insert(value);
            break;

        case 2:
            cout << "Enter value to delete: ";
            cin >> value;
            tree.deleteValue(value);
            break;

        case 3:
            tree.display();
            break;

        case 4:
            cout << "Maximum Depth: " << tree.getMaxDepth() << endl;
            break;

        case 5:
            cout << "Minimum Depth: " << tree.getMinDepth() << endl;
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
