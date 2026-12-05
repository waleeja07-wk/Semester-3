#include <iostream>
using namespace std;

/*=========Task 1 -> Recursive Multiplication Table========*/
// void PrintTable(int m, int n)
// {
//     if (n == 0)
//     {
//         return;
//     }

//     PrintTable(m, n - 1);
//     cout << m << " x " << n << " = " << m * n << endl;
// }
// int main()
// {
//     int number = 2;
//     int limit = 10;
//     PrintTable(number, limit);
// }

/*========Task 2 - Recursive Power Calculator===========*/
// int pow(int b, int p)
// {
//     if (p == 1)
//     {
//         return b * p;
//     }
//     return b * pow(b, p - 1);
// }

// int main()
// {
//     int base = 2;
//     int exponent = 2;
//     cout << pow(base, exponent);
// }

/*==========Count Odd Values in a Linked List=============*/
class LinkedList
{
private:
    struct Node
    {
        int value;
        Node *next;
        Node(int v) : value(v), next(nullptr) {}
    };

    Node *head;
    int size;

public:
    LinkedList()
    {
        head = nullptr;
        size = 0;
    }

    bool isValidIndex(int index)
    {
        return (index > 0 && index <= size + 1);
    }

    bool isEmpty()
    {
        return size == 0;
    }

    Node *getHead()
    {
        return head;
    }

    void add(int val)
    {
        Node *n = new Node(val);
        if (isEmpty())
        {
            n->next = head;
            head = n;
        }

        else
        {
            Node *temp = head;
            while (temp->next)
            {
                temp = temp->next;
            }

            n->next = temp->next;
            temp->next = n;
        }

        size++;
    }

    int CountOdds(Node *start)
    {
        if (!start)
        {
            return 0;
        }

        if ((start->value % 2) != 0)
        {
            return 1 + CountOdds(start->next);
        }

        return CountOdds(start->next);
    }

    bool isPresent(Node *start, int val)
    {
        if (!start)
        {
            return false;
        }

        if (start->value == val)
        {
            return true;
        }

        return isPresent(start->next, val);
    }

    float CalcSum(Node *start)
    {
        if (!start)
        {
            return 0;
        }
        return start->value + CalcSum(start->next);
    }

    float CalcMean(Node *start)
    {
        if (!start)
        {
            return 0;
        }
        return CalcSum(start) / size;
    }

    void display()
    {
        Node *temp = head;

        while (temp)
        {
            cout << temp->value;
            if (temp->next)
            {
                cout << " -> ";
            }
            temp = temp->next;
        }
    }
};

int main()
{
    LinkedList ll;
    ll.add(1);
    ll.add(2);
    ll.add(3);
    ll.add(4);
    ll.display();
    cout << endl;
    cout << "Number of Odds: " << ll.CountOdds(ll.getHead()) << endl;
    cout << "Value Present Or No: " << ll.isPresent(ll.getHead(), 8) << endl;
    cout << "Value Present Or No: " << ll.isPresent(ll.getHead(), 2) << endl;
    cout << "Mean: " << ll.CalcMean(ll.getHead());
}