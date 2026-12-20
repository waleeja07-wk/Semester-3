class Node
{
public:
    int val;
    Node *left;
    Node *right;

    Node(int v)
    {
        val = v;
        left = nullptr;
        right = nullptr;
    }
};

class BST
{
private:
    bool hasOneChild(Node *node)
    {
        if (!node)
            return true;
        if (node->left && node->right) // two children: violation
            return false;
        return hasOneChild(node->left) && hasOneChild(node->right);
    }
};
