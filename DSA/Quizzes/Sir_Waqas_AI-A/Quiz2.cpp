// Insert in a sorted list at its correct position
class Node
{
public:
    int val;
    Node *next;

    Node(int v)
    {
        val = v;
        next = nullptr;
    }
};

class LinkedList
{
private:
    Node *head;
    int length;

public:
    void sortedList(int val)
    {
        Node *n = new Node(val);

        if (!head || head->val > val)
        {
            n->next = head;
            head = n;
            length++;
            return;
        }

        Node *temp = head;
        while (temp->next && temp->next->val < n->val)
        {
            temp = temp->next;
        }

        n->next = temp->next;
        temp->next = n;
        length++;
    }
};