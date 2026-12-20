// Remove duplicates from a list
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
    void removeDuplicates()
    {
        if (!head)
            return;

        Node *temp = head;

        while (temp)
        {

            while (temp->next && temp->next->val == temp->val)
            {
                Node *val = temp->next;
                temp->next = val->next;
                delete val;
                length--;
            }

            temp = temp->next;
        }
    }
};