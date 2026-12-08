#include <iostream>
using namespace std;

struct Node
{
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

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

    Node *successor(Node *root)
    {
        if (!root || !root->right)
            return nullptr;
        Node *rightSub = root->right;

        while (rightSub->left)
        {
            rightSub = rightSub->left;
        }

        return rightSub;
    }

    Node *predecessor(Node *root)
    {
        if (!root || !root->left)
            return nullptr;
        Node *leftSub = root->left;

        while (leftSub->right)
        {
            leftSub = leftSub->right;
        }

        return leftSub;
    }

    void printLevel(Node *root, int level)
    {
        if (!root)
            return;

        if (level == 0)
        {
            cout << root->val << " ";
        }
        else
        {
            printLevel(root->left, level - 1);
            printLevel(root->right, level - 1);
        }
    }

    void levelOrder(Node *root)
    {
        int h = height(root);

        for (int i = 0; i <= h; i++)
        {
            printLevel(root, i);
        }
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

    /*1. Minimum Absolute Difference in BST*/
    int minAbsDifference(Node *root)
    {
        if (!root)
            return INT_MAX;

        int res = INT_MAX;

        Node *pred = predecessor(root);
        Node *succ = successor(root);

        if (pred)
        {
            res = min(res, root->val - pred->val);
        }
        if (succ)
        {
            res = min(res, succ->val - root->val);
        }

        res = min(res, minAbsDifference(root->left));
        res = min(res, minAbsDifference(root->right));
        return res;
    }

    /*2. Perfect BST */
    bool isPerfect(Node *root)
    {
        if (!root)
            return true;
        if (height(root->left) != height(root->right))
            return false;
        return isPerfect(root->left) && isPerfect(root->right);
    }

    /*3. Sorted Array to BST */
    Node *arrayToBST(int *arr, int n)
    {
        if (n <= 0)
            return nullptr;
        int mid = n / 2;
        Node *root = new Node(arr[mid]);
        root->left = arrayToBST(arr, mid);
        root->right = arrayToBST(arr + mid + 1, n - mid - 1);
        return root;
    }

    /*4. Diameter of a BST */
    int diameter(Node *root)
    {
        if (!root)
            return 0;
        int deep = height(root->left) + height(root->right) + 2;
        return max(deep, max(diameter(root->left), diameter(root->right)));
    }
};

int main()
{
    int arr[] = {2, 3, 4, 5, 6};
    BST b1;
    b1.root = b1.push(b1.root, 4);
    b1.root = b1.push(b1.root, 2);
    b1.root = b1.push(b1.root, 6);
    b1.root = b1.push(b1.root, 1);
    b1.root = b1.push(b1.root, 3);

    b1.levelOrder(b1.root);
    cout << endl;

    cout << "MINIMUN ABSOLUTE DIFFERENCE: " << b1.minAbsDifference(b1.root) << endl;
    cout << "IS IT A PERFETC BST: " << b1.isPerfect(b1.root) << endl;
    cout << "Diameter of tree: " << b1.diameter(b1.root) << endl;

    BST b2;
    b2.root = b2.arrayToBST(arr, 5);
    b2.levelOrder(b2.root);
}