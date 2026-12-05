#include <iostream>
using namespace std;

class HashTable
{
private:
    int *arr;
    int size;
    int cap;

    bool isFull() { return size == cap; }
    bool isEmpty() { return size == 0; }

public:
    HashTable(int c)
    {
        cap = c;
        arr = new int[cap];
        for (int i = 0; i < cap; i++)
        {
            *(arr + i) = -1;
        }
        size = 0;
    }
    ~HashTable()
    {
        delete[] arr;
    }

    int hash(int key)
    {
        return key % cap;
    }

    void insert(int key)
    {
        if (isFull())
        {
            cout << "Table is Full!" << endl;
            return;
        }

        int pos = hash(key);
        if (arr[pos] != -1)
        {
            int count = 0;

            while (arr[pos] != -1)
            {
                pos;
                count++;
                if (pos == cap)
                    pos = 0;
            }
        }
        arr[pos] = key;
        size++;
    }

    bool search(int key)
    {
        int pos = hash(key);

        if (arr[pos] == -1)
        {
            cout << "key not in table" << endl;
            return false;
        }

        if (arr[pos] == -2)
        {
            cout << "key is removed from table" << endl;
            return false;
        }

        if (arr[pos] != key)
        {
            int i = pos;
            int count = 0;
            while (arr[i] != key)
            {
                i++;
                count++;
                if (i == cap)
                    i = 0;
                if (count == cap)
                {
                    cout << "key not in table" << endl;
                    return false;
                }
            }
        }
        return true;
    }

    void removeKey(int key)
    {
        int pos = hash(key);

        if (pos == -1)
        {
            cout << "key not in table" << endl;
            return;
        }
        if (arr[pos] == -2)
        {
            cout << "key already removed from table" << endl;
            return;
        }

        int i = pos;
        if (arr[pos] != key)
        {
            int count = 0;
            while (arr[i] != key)
            {
                i++;
                count++;
                if (i == cap)
                    i = 0;
                if (count == cap)
                {
                    cout << "key not in table" << endl;
                    return;
                }
            }
        }

        arr[i] = -2;
    }

    void print()
    {
        for (int i = 0; i < cap; i++)
        {
            cout << *(arr + i) << " ";
        }
        cout << endl;
    }
};
int main()
{
    HashTable h1(10);
    h1.insert(8);
    h1.insert(5);
    h1.insert(89);
    h1.insert(100);
    h1.insert(76);
    h1.print();
    h1.removeKey(5);
    h1.removeKey(77);
    cout << h1.search(89) << endl;

    h1.print();
}