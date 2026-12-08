#include <iostream>
#include "TreePrinter.hpp"

using namespace std;

class AVLTree
{
private:
    struct Node
    {
        int data;
        int height;
        Node *left;
        Node *right;

        // A newly created node is a leaf, so its height is 0
        Node(int val) : data(val), height(0), left(nullptr), right(nullptr) {}
    };

    Node *root;

    Node *insert(Node *tree, int val);
    Node *remove(Node *tree, int val);
    Node *findMin(Node *tree);
    Node *clear(Node *tree);

    int getHeight(Node *tree);
    void updateHeight(Node *tree);
    int calcBalanceFactor(Node *tree);
    Node *balanceTree(Node *tree);
    Node *rotateRight(Node *tree);
    Node *rotateLeft(Node *tree);

public:
    AVLTree() { root = nullptr; }
    ~AVLTree() { root = clear(root); }
    void insert(int val) { root = insert(root, val); }
    void remove(int val) { root = remove(root, val); }
    void clear() { root = clear(root); }
    void display() { TreePrinter<Node>::print(root); }
};

int main()
{
    // AVLTree avl1;
    AVLTree avl2;

    // // Fully skewed insertion sequence (a "linked list") for comparison
    // for (int v : {1, 2, 3, 4, 5, 6, 7, 8, 9, 10})
    // {
    //     avl1.insert(v);
    // }

    // Lopsided: nodes with only a left or only a right child
    for (int v : {50, 30, 20, 10, 5, 60, 70, 80, 90, 100})
    {
        avl2.insert(v);
    }

    avl2.display();

    // Test AVL rebalancing after deletion
    avl2.remove(100);
    avl2.remove(90);
    avl2.remove(30);

    avl2.display();
}

AVLTree::Node *AVLTree::insert(Node *tree, int val)
{
    if (tree == nullptr)
    {
        return new Node(val);
    }

    if (val == tree->data)
    {
        cout << "Duplicates not allowed" << endl;
        return tree;
    }

    // Perform ordinary BST insertion
    if (val < tree->data)
    {
        tree->left = insert(tree->left, val);
    }
    else
    {
        tree->right = insert(tree->right, val);
    }

    // Update the height because the subtree may have grown
    updateHeight(tree);

    // Restore the AVL balance property. The returned pointer may refer to a new subtree root after rotation
    tree = balanceTree(tree);

    return tree;
}

AVLTree::Node *AVLTree::remove(Node *tree, int val)
{
    if (tree == nullptr)
    {
        return tree;
    }

    // Perform ordinary BST deletion
    if (val < tree->data)
    {
        tree->left = remove(tree->left, val);
    }
    else if (val > tree->data)
    {
        tree->right = remove(tree->right, val);
    }
    else
    {
        // Node with zero or one child
        if (!tree->left || !tree->right)
        {
            Node *onlyChild = (tree->left) ? tree->left : tree->right;

            // No child
            if (onlyChild == nullptr)
            {
                delete tree;
                return nullptr;
            }

            // One child
            Node *removalNode = tree;
            tree = onlyChild;
            delete removalNode;
        }
        else
        {
            Node *successor = findMin(tree->right);
            tree->data = successor->data;

            tree->right = remove(tree->right, successor->data);
        }
    }

    // Update the height because deletion may have reduced a subtree's height
    updateHeight(tree);

    // Restore AVL balance. Deletion can require rebalancing at multiple ancestors
    tree = balanceTree(tree);

    return tree;
}

AVLTree::Node *AVLTree::findMin(Node *tree)
{
    while (tree->left)
    {
        tree = tree->left;
    }

    return tree;
}

int AVLTree::getHeight(Node *tree)
{
    // Treat an empty subtree as having height -1
    if (tree == nullptr)
    {
        return -1;
    }

    return tree->height;
}

void AVLTree::updateHeight(Node *tree)
{
    // Recalculate the height using the stored heights of the children
    int leftHeight = getHeight(tree->left);
    int rightHeight = getHeight(tree->right);

    int maxChildHeight = (leftHeight > rightHeight) ? leftHeight : rightHeight;

    // Height = 1 + the greater of the two child heights.
    tree->height = 1 + maxChildHeight;
}

int AVLTree::calcBalanceFactor(Node *tree)
{
    if (tree == nullptr)
    {
        return 0;
    }

    // Balance factor = left subtree height - right subtree height
    return getHeight(tree->left) - getHeight(tree->right);
}

AVLTree::Node *AVLTree::balanceTree(Node *tree)
{
    // A node is unbalanced when its balance factor is +2 or -2
    int balanceFactor = calcBalanceFactor(tree);

    if (balanceFactor == 2) // Left-heavy subtree
    {
        int leftChildBalanceFactor = calcBalanceFactor(tree->left);

        // A child balance factor of 0 can occur during deletion only
        if (leftChildBalanceFactor == 1 || leftChildBalanceFactor == 0)
        {
            // Left-Left case: a single right rotation
            tree = rotateRight(tree);
        }
        else if (leftChildBalanceFactor == -1)
        {
            // Left-Right case: rotate the left child left then rotate the unbalanced node right
            tree->left = rotateLeft(tree->left);
            tree = rotateRight(tree);
        }
    }
    else if (balanceFactor == -2) // Right-heavy subtree
    {
        int rightChildBalanceFactor = calcBalanceFactor(tree->right);

        // A child balance factor of 0 can occur during deletion only
        if (rightChildBalanceFactor == -1 || rightChildBalanceFactor == 0)
        {
            // Right-Right case: a single left rotation
            tree = rotateLeft(tree);
        }
        else if (rightChildBalanceFactor == 1)
        {
            // Right-Left case: rotate the right child right then rotate the unbalanced node left
            tree->right = rotateRight(tree->right);
            tree = rotateLeft(tree);
        }
    }

    return tree;
}

AVLTree::Node *AVLTree::rotateRight(Node *tree)
{
    Node *parent = tree;

    // Promote the left child and move its right subtree to become the old root's left subtree
    tree = parent->left;
    parent->left = tree->right;
    tree->right = parent;

    // Update the old root first because the new root depends on its height
    updateHeight(parent);
    updateHeight(tree);

    return tree;
}

AVLTree::Node *AVLTree::rotateLeft(Node *tree)
{
    Node *parent = tree;

    // Promote the right child and move its left subtree to become the old root's right subtree
    tree = parent->right;
    parent->right = tree->left;
    tree->left = parent;

    // Update the old root first because the new root depends on its height
    updateHeight(parent);
    updateHeight(tree);

    return tree;
}

AVLTree::Node *AVLTree::clear(Node *tree)
{
    if (tree == nullptr)
    {
        return tree;
    }

    clear(tree->left);
    clear(tree->right);

    delete tree;
    return nullptr;
}