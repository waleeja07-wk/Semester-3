#include <iostream>
using namespace std;

struct Node
{
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

/*1. Identical BSTs*/
bool isIdentical(Node *a, Node *b)
{
    if (!a && !b)
        return true;
    if (!a || !b)
        return false;
    if (a->val != b->val)
        return false;
    return isIdentical(a->left, b->left) && isIdentical(a->right, b->right);
}

/*3. Similar BSTs*/
bool search(Node *root, int v)
{
    if (!root)
    {
        return false;
    }

    if (root->val == v)
    {
        return true;
    }

    if (root->val > v)
    {
        return search(root->left, v);
    }
    else
    {
        return search(root->right, v);
    }
}

bool allPresentIn(Node *a, Node *b)
{
    if (!a)
        return true;
    if (!search(b, a->val))
        return false;
    return allPresentIn(a->left, b) && allPresentIn(a->right, b);
}

bool isSimilar(Node *a, Node *b)
{
    return allPresentIn(a, b) && allPresentIn(b, a);
}

class BST
{
public:
    Node *root;
    BST()
    {
        root = nullptr;
    }

    Node *push(Node *root, int v)
    {
        if (!root)
        {
            return new Node(v);
        }

        if (root->val > v)
        {
            root->left = push(root->left, v);
        }
        else if (root->val < v)
        {
            root->right = push(root->right, v);
        }
        return root;
    }

    void inOrder(Node *root)
    {
        if (!root)
            return;

        inOrder(root->left);
        cout << root->val << " ";
        inOrder(root->right);
    }

    int getMin(Node *root)
    {
        if (!root)
        {
            cout << "TREE IS EMPTY" << endl;
            return -1;
        }

        if (!root->left)
        {
            return root->val;
        }

        return getMin(root->left);
    }

    int getMax(Node *root)
    {
        if (!root)
        {
            cout << "TREE IS EMPTY" << endl;
            return -1;
        }

        if (!root->right)
        {
            return root->val;
        }

        return getMax(root->right);
    }

    int countNodes(Node *root)
    {
        if (!root)
            return 0;
        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    int height(Node *root)
    {
        if (!root)
            return -1;
        return 1 + max(height(root->left), height(root->right));
    }

    bool isValidBST(Node *root)
    {
        if (!root)
            return true;
        if (root->left && getMax(root->left) >= root->val)
            return false;
        if (root->right && getMin(root->right) <= root->val)
            return false;
        return isValidBST(root->left) && isValidBST(root->right);
    }

    /*2. Unbalanced BST*/
    Node *getUnbalancedNode(Node *root)
    {
        if (!root)
            return nullptr;

        Node *l = getUnbalancedNode(root->left); // check children first
        if (l)
            return l;
        Node *r = getUnbalancedNode(root->right);
        if (r)
            return r;

        if (abs(height(root->left) - height(root->right)) > 1)
            return root;
        return nullptr;
    }

    /*4. Find the Largest BST Subtree*/
    int largestBST(Node *root)
    {
        if (!root)
            return 0;
        if (isValidBST(root))
            return countNodes(root);
        return max(largestBST(root->left), largestBST(root->right));
    }
};

int main()
{
    BST b1;
    b1.root = b1.push(b1.root, 2);
    b1.root = b1.push(b1.root, 9);
    b1.root = b1.push(b1.root, 5);
    b1.root = b1.push(b1.root, 4);
    b1.root = b1.push(b1.root, 7);

    BST b2;
    b2.root = b2.push(b2.root, 2);
    b2.root = b2.push(b2.root, 9);
    b2.root = b2.push(b2.root, 5);
    b2.root = b2.push(b2.root, 4);
    b2.root = b2.push(b2.root, 7);

    cout << "IS IDENTICAL? " << isIdentical(b1.root, b2.root) << endl;
    cout << "ARE SIMILAR? " << isSimilar(b1.root, b2.root) << endl;
    Node *u = b1.getUnbalancedNode(b1.root);
    if (u)
        cout << "Unbalanced node: " << u->val << endl;
    else
        cout << "nullptr" << endl;
    cout << "Largest bst subtree: " << b1.largestBST(b1.root) << endl;
}