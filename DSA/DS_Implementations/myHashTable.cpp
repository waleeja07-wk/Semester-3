#include <iostream>
using namespace std;

class HashTable
{
private:
    int *arr;
    int size;
    int cap;
    bool isFull() { return size == cap; }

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

        while (arr[pos] != -1 && arr[pos] != -2)
        {
            pos++;
            if (pos == cap)
                pos = 0;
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

        int count = 0;
        while (arr[pos] != key)
        {
            pos++;
            count++;
            if (pos == cap)
                pos = 0;

            if (arr[pos] == -1)
            {
                cout << "key not in table" << endl;
                return false;
            }

            if (count == cap)
            {
                cout << "key not in table" << endl;
                return false;
            }
        }
        return true;
    }

    void removeKey(int key)
    {
        int pos = hash(key);

        if (arr[pos] == -1)
        {
            cout << "key not in table" << endl;
            return;
        }

        int count = 0;
        while (arr[pos] != key)
        {
            pos++;
            count++;
            if (pos == cap)
                pos = 0;
            if (arr[pos] == -1)
            {
                cout << "key not in table" << endl;
                return;
            }
            if (count == cap)
            {
                cout << "key not in table" << endl;
                return;
            }
        }

        arr[pos] = -2;
        size--;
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