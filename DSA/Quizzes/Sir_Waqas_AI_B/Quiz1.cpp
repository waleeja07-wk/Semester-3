#include <iostream>
using namespace std;

class ArrayList
{
private:
    int *arr;
    int *curr;
    int size;
    int cap;

public:
    void insert(int val, int pos)
    {
        if (size == cap)
        {
            cout << "List is full..." << endl;
        }

        if (pos < 1 || pos > size + 1)
        {
            cout << "Invalid Position." << endl;
        }

        curr = curr + size + 1;

        for (int i = size; i >= pos; i--)
        {
            *(curr + 1) = *(curr);
            curr--;
        }

        *(curr + 1) = val;
        size++;
    }
};