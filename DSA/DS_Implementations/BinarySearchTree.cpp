#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
    Node(int val) : data(val), left(NULL), right(NULL) {}
};

class BST
{
private:
    Node *root;

    // ============== Helper fxns =====================
    void insert(Node *&node, int val)
    {
        if (!node)
        {
            node = new Node(val);
            return;
        }
        if (node->data == val)
            return;
        if (val < node->data)
            insert(node->left, val);
        else
            insert(node->right, val);
    }

    void remove(Node *&node, int val)
    {
        if (!node)
            return;

        if (val < node->data)
            remove(node->left, val);
        else if (val > node->data)
            remove(node->right, val);
        else
        {
            if (!node->left) // leaf or only right child
            {
                Node *t = node;
                node = node->right;
                delete t;
            }
            else if (!node->right) // only left child
            {
                Node *t = node;
                node = node->left;
                delete t;
            }
            else // two children
            {
                Node *succ = node->right;
                while (succ->left)
                    succ = succ->left;
                node->data = succ->data;
                remove(node->right, succ->data); // deletes the successor
            }
        }
    }

    void inorder(Node *node)
    {
        if (!node)
            return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node *node)
    {
        if (!node)
            return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node *node)
    {
        if (!node)
            return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    void levelOrder(Node *node)
    {
        if (!node)
            return;
        queue<Node *> q;
        q.push(node);
        while (!q.empty())
        {
            Node *cur = q.front();
            q.pop();
            cout << cur->data << " ";
            if (cur->left)
                q.push(cur->left);
            if (cur->right)
                q.push(cur->right);
        }
    }

    int height(Node *node)
    {
        if (!node)
            return 0;
        return 1 + max(height(node->left), height(node->right));
    }

    int countNodes(Node *node)
    {
        if (!node)
            return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    int countNodesByLevel(Node *node, int lvl)
    {
        if (!node)
            return 0;
        if (lvl == 0)
            return 1;
        return countNodesByLevel(node->left, lvl - 1) + countNodesByLevel(node->right, lvl - 1);
    }

    int countLeaves(Node *node)
    {
        if (!node)
            return 0;
        if (!node->left && !node->right)
            return 1;
        return countLeaves(node->left) + countLeaves(node->right);
    }

    int sumNodes(Node *node)
    {
        if (!node)
            return 0;
        return node->data + sumNodes(node->left) + sumNodes(node->right);
    }

    void mirror(Node *node)
    {
        if (!node)
            return;
        swap(node->left, node->right);
        mirror(node->left);
        mirror(node->right);
    }

    bool isSame(Node *a, Node *b)
    {
        if (!a && !b)
            return true;
        if (!a || !b)
            return false;
        return a->data == b->data && isSame(a->left, b->left) && isSame(a->right, b->right);
    }

    bool isBalanced(Node *node)
    {
        if (!node)
            return true;
        int diff = abs(height(node->left) - height(node->right));
        return diff <= 1 && isBalanced(node->left) && isBalanced(node->right);
    }

    void destroy(Node *node)
    {
        if (!node)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() { root = nullptr; }
    ~BST() { destroy(root); }

    void insert(int val) { insert(root, val); }
    void remove(int val) { remove(root, val); }

    void inorder()
    {
        inorder(root);
        cout << endl;
    }
    void preorder()
    {
        preorder(root);
        cout << endl;
    }
    void postorder()
    {
        postorder(root);
        cout << endl;
    }
    void levelOrder()
    {
        levelOrder(root);
        cout << endl;
    }

    int height() { return height(root); }
    int countNodes() { return countNodes(root); }
    int countLeaves() { return countLeaves(root); }
    int sumNodes() { return sumNodes(root); }

    void mirror() { mirror(root); }
    bool isBalanced() { return isBalanced(root); }
    bool isSame(BST &other) { return isSame(root, other.root); }
};

int main()
{
    BST t;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : vals)
        t.insert(v);

    t.inorder();
    t.remove(30);
    t.inorder();
    t.remove(20);
    t.remove(70);
    t.inorder();

    cout << "Height: " << t.height() << endl;    // 3
    cout << "Nodes: " << t.countNodes() << endl; // 4
}