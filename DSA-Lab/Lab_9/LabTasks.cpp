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

    Node *pop(Node *root, int val)
    {
        if (!root)
            return nullptr;

        if (root->val > val)
        {
            root->left = pop(root->left, val);
        }
        else if (root->val < val)
        {
            root->right = pop(root->right, val);
        }
        else
        {
            if (!root->left)
            {
                Node *ret = root->right;
                delete root;
                return ret;
            }

            if (!root->right)
            {
                Node *ret = root->left;
                delete root;
                return ret;
            }

            Node *s = successor(root); // two children
            root->val = s->val;
            root->right = pop(root->right, s->val);
        }
        return root;
    }

    /*1. Basic BST Operations */
    void inOrder(Node *root)
    {
        if (!root)
            return;

        inOrder(root->left);
        cout << root->val << " ";
        inOrder(root->right);
    }

    void preOrder(Node *root)
    {
        if (!root)
            return;

        cout << root->val << " ";
        preOrder(root->left);
        preOrder(root->right);
    }

    void postOrder(Node *root)
    {
        if (!root)
            return;

        postOrder(root->left);
        postOrder(root->right);
        cout << root->val << " ";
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

    /*2. Find Minimum and Maximum*/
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

    /*3. Search for an Element*/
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

    /*4. Count Nodes*/
    int countNodes(Node *root)
    {
        if (!root)
            return 0;
        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    /*5. Calculate Tree Height*/
    int height(Node *root)
    {
        if (!root)
            return -1;
        return 1 + max(height(root->left), height(root->right));
    }

    /*6. Validate a BST*/
    bool checkInOrder(Node *root, const Node *&p)
    {
        if (!root)
            return true;

        if (!checkInOrder(root->left, p))
            return false;

        if (p != nullptr && root->val <= p->val)
        {
            return false;
        }
        p = root;

        return checkInOrder(root->right, p);
    }

    bool isBST(Node *root)
    {
        if (!root)
        {
            return true;
        }

        const Node *prev = nullptr;
        return checkInOrder(root, prev);
    }

    /*7. Find the Kth Smallest Element*/
    int kthSmallest(Node *root, int k)
    {
        Node *temp = root;
        while (temp)
        {
            if (k <= countNodes(temp->left))
            {
                temp = temp->left;
            }

            else if (k == countNodes(temp->left) + 1)
            {
                return temp->val;
            }

            else
            {
                k -= countNodes(temp->left) + 1;
                temp = temp->right;
            }
        }
        return -1;
    }

    /*8. Find Values Within a Range*/
    void inRange(Node *root, int low, int high)
    {
        if (!root)
            return;

        if (root->val > low)
        {
            inRange(root->left, low, high);
        }

        if (root->val >= low && root->val <= high)
        {
            cout << root->val << " ";
        }

        if (root->val < high)
        {
            inRange(root->right, low, high);
        }
    }
};

int main()
{
    BST b1;
    b1.root = b1.push(b1.root, 2);
    b1.root = b1.push(b1.root, 2);
    b1.root = b1.push(b1.root, 9);
    b1.root = b1.push(b1.root, 5);
    b1.root = b1.push(b1.root, 4);
    b1.root = b1.push(b1.root, 7);
    b1.root = b1.pop(b1.root, 5);

    cout << "IN ORDER: ";
    b1.inOrder(b1.root);
    cout << endl;

    cout << "PRE ORDER: ";
    b1.preOrder(b1.root);
    cout << endl;

    cout << "POST ORDER: ";
    b1.postOrder(b1.root);
    cout << endl;

    cout << "LEVEL ORDER: ";
    b1.levelOrder(b1.root);
    cout << endl;

    cout << "MIN VAL:" << b1.getMin(b1.root) << endl;
    cout << "MAX VAL:" << b1.getMax(b1.root) << endl;

    cout << "SEARCH VAL 9 (1->YES, 0->NO): " << b1.search(b1.root, 9) << endl;
    cout << "SEARCH VAL 88 (1->YES, 0->NO): " << b1.search(b1.root, 88) << endl;

    cout << "NUMBER OF NODES IN TREE: " << b1.countNodes(b1.root) << endl;
    cout << "Height of tree: " << b1.height(b1.root) << endl;

    cout << "Third smallest elememt: " << b1.kthSmallest(b1.root, 3) << endl;
    cout << "IS BST? (1->YES, 0->NO) " << b1.isBST(b1.root) << endl;

    cout << "ELEMETS IN RANGE: ";
    b1.inRange(b1.root, 2, 10);
}