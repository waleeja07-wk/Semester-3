#include <iostream>
using namespace std;

struct timeStamp
{
    int year, month, date, hour, min, sec;
};

int compare(timeStamp t1, timeStamp t2)
{
    if (t1.year != t2.year)
        return t1.year - t2.year;
    if (t1.month != t2.month)
        return t1.month - t2.month;
    if (t1.date != t2.date)
        return t1.date - t2.date;
    if (t1.hour != t2.hour)
        return t1.hour - t2.hour;
    if (t1.min != t2.min)
        return t1.min - t2.min;

    return t1.sec - t2.sec;
}

struct message
{
    string text;
    int priority;
    timeStamp dateTime;
    message()
    {
        text = "";
        dateTime = {0, 0, 0, 0, 0, 0};
        priority = 0;
    }
    message(string t, int p, timeStamp s)
    {
        text = t;
        dateTime = s;
        priority = p;
    }
};

class Heap
{
private:
    message *arr;
    int size;
    int cap;

    bool isFull() { return size == cap; }
    bool isEmpty() { return size == 0; }
    bool isValidIndex(int index) { return index > 0 && index <= size; }

    int getParentIndex(int index)
    {
        if (!isValidIndex(index) || index == 1)
        {
            return -1;
        }
        return index / 2;
    }

    int getLeftChildIndex(int index)
    {
        int lci = 2 * index;
        if (!isValidIndex(index) || !isValidIndex(lci))
        {
            return -1;
        }
        return lci;
    }

    int getRightChildIndex(int index)
    {
        int rci = (2 * index) + 1;
        if (!isValidIndex(index) || !isValidIndex(rci))
        {
            return -1;
        }
        return rci;
    }

    int getHighPriorityIndex(int leftIdx, int rightIdx)
    {
        if (!isValidIndex(leftIdx))
        {
            return rightIdx;
        }

        if (!isValidIndex(rightIdx))
        {
            return leftIdx;
        }

        message *leftVal = arr + leftIdx;
        message *rightVal = arr + rightIdx;

        if (leftVal->priority > rightVal->priority)
        {
            return leftIdx;
        }
        return rightIdx;
    }

    message getLesserTimeMsg(message leftVal, message rightVal)
    {
        int val = compare(leftVal.dateTime, rightVal.dateTime);
        if (val <= 0)
        {
            return leftVal;
        }
        else
        {
            return rightVal;
        }
    }

public:
    Heap()
    {
        cap = 11;
        arr = new message[cap + 1];
        size = 0;
    }

    ~Heap()
    {
        delete[] arr;
    }

    void buffer(message m)
    {
        if (isFull())
        {
            cout << "Message Buffer is Full" << endl;
            return;
        }

        *(arr + size) = m;
        size++;

        for (int i = size / 2; i > 0; i--)
        {
            heapifyDown(i);
        }
    }

    message deliver()
    {
        message temp = *(arr);

        heapifyDown(1);

        return temp;
    }

    void heapifyDown(int index)
    {
        if (!isValidIndex(index))
        {
            return;
        }

        int leftIdx = getLeftChildIndex(index);
        int rightIdx = getLeftChildIndex(index);

        message *leftIdxVal = arr + leftIdx;
        message *rightIdxVal = arr + rightIdx;

        message *parent = arr + index;
        int highPriorityIdx = getHighPriorityIndex(leftIdx, rightIdx);
        message *highPriorityChild = arr + highPriorityIdx;

        if (parent->priority < highPriorityChild->priority)
        {
            swap(parent, highPriorityChild);
            heapifyDown(highPriorityIdx);
        }

        message lessTime = getLesserTimeMsg(*leftIdxVal, *rightIdxVal);

        int res = compare(parent->dateTime, lessTime.dateTime);
        if (res < 0)
        {
            swap(*parent, lessTime);
            // heapifyDown()
        }
    }
};

int main()
{
    message m1("xx", 2, {2026, 10, 16, 12, 30, 33});
    message m2("yy", 7, {2026, 9, 10, 12, 33, 00});

    Heap h1;
    h1.buffer(m1);
    h1.buffer(m2);
}
