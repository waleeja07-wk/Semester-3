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
        if (!isValidPos(pos))
        {
            return;
        }

        Node *n = new Node(v);
        if (pos == 1)
        {
            if (head == nullptr)
            {
                head = n;
                head->next = head;
            }
            else
            {
                n->next = head;
                head = n;
            }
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

    void josephus(int n)
    {
        if (!head || n <= 0)
            return;
        Node *curr = head;
        Node *prev = head;

        while (prev->next != head)
        {
            prev = prev->next;
        }

        while (curr->next != curr)
        {
            for (int i = 0; i < n - 1; i++)
            {
                prev = curr;
                curr = curr->next;
            }

            cout << curr->val << " Out \n";
            prev->next = curr->next;
            delete curr;
            curr = prev->next;
            length--;
        }

        head = curr;
        cout << curr->val << " WINNER! " << endl;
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
    ll.insert(3, 3);
    ll.insert(4, 4);
    ll.insert(5, 5);

    ll.josephus(5);
}