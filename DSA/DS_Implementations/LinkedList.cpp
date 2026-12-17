#include <iostream>
using namespace std;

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
    LinkedList()
    {
        head = nullptr;
        length = 0;
    }

    bool isValidPos(int pos) { return (pos > 0 && pos <= length + 1); }
    bool isEmpty() { return (length == 0); }

    void insert(int v, int pos)
    {
        if (pos < 1 || pos > length + 1)
            return;

        Node *n = new Node(v);
        if (pos == 1)
        {
            n->next = head;
            head = n;
        }
        else
        {
            Node *current = head;
            for (int i = 1; i < (pos - 1); i++)
            {
                current = current->next;
            }
            n->next = current->next;
            current->next = n;
        }

        length++;
    }

    void remove(int pos)
    {
        if (isEmpty())
        {
            return;
        }

        if (!isValidPos(pos))
        {
            return;
        }

        Node *current = head;
        if (pos == 1)
        {
            head = head->next;
            delete current;
        }

        else
        {
            for (int i = 1; i < (pos - 1); i++)
            {
                current = current->next;
            }
            Node *temp = current->next;
            current->next = temp->next;
            delete temp;
        }
        length--;
    }

    int get(int pos)
    {
        if (isEmpty())
        {
            return -1;
        }

        if (!isValidPos(pos))
        {
            return -1;
        }

        Node *current = head;
        for (int i = 1; i < pos; i++)
        {
            current = current->next;
        }
        return current->val;
    }

    void update(int v, int pos)
    {
        if (isEmpty())
        {
            return;
        }

        if (!isValidPos(pos))
        {
            return;
        }

        Node *current = head;
        for (int i = 1; i < pos; i++)
        {
            current = current->next;
        }

        current->val = v;
    }

    int find(int val)
    {
        if (isEmpty())
        {
            return -1;
        }

        Node *current = head;
        for (int i = 1; i <= length; i++)
        {
            if (current->val == val)
            {
                return i;
            }
            current = current->next;
        }
        return -1;
    }

    void removeByVal(int val)
    {
        int pos = find(val);
        if (pos != -1)
        {
            remove(pos);
        }
    }

    void clear()
    {
        while (head != nullptr)
        {
            remove(1);
        }
    }

    void copy(LinkedList &other)
    {
        clear();
        for (int i = 1; i < other.length; i++)
        {
            insert(other.get(i), i);
        }
    }

    Node *reverseKnodes(int k)
    {
        if (!head)
            return nullptr;
        if (k > length)
        {
            cout << "K is greater then list length" << endl;
            return head;
        }

        Node *curr = head;
        Node *prev = nullptr;
        Node *next = nullptr;

        for (int i = 0; i < k; i++)
        {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }

        head->next = next;
        head = prev;
        return prev;
    }

    void display()
    {

        Node *current = head;
        for (int i = 1; i <= length; i++)
        {
            cout << current->val << " ";
            current = current->next;
        }
        cout << endl;
    }
};

int main()
{
    LinkedList ll;

    ll.insert(1, 1);
    ll.insert(2, 2);
    ll.insert(8, 3);
    ll.insert(2, 4);
    ll.insert(1, 5);
    ll.display();

    ll.reverseKnodes(3);
    ll.display();

}