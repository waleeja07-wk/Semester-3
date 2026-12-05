#include <iostream>
#include "TreePrinter.hpp"
using namespace std;

class MaxBinaryHeap
{
private:
    int *arr;
    int size;
    int capacity;

    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }
    bool isValidIndex(int index) { return (index >= 0 && index < size); }

    int getParentIndex(int index);
    int getLeftChildIndex(int index);
    int getRightChildIndex(int index);
    int getLargerChildIndex(int leftChildIndex, int rightChildIndex);
    void swapValues(int *val1, int *val2);
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxBinaryHeap();
    ~MaxBinaryHeap();
    void insert(int value);
    void removeMax();
    int getMax();
    int getSize();
    void display() { TreePrinter<int>::print(arr, size); }
};

int main()
{
    MaxBinaryHeap priorityQueue;

    priorityQueue.insert(10);
    priorityQueue.insert(20);
    priorityQueue.insert(30);
    priorityQueue.display();

    priorityQueue.removeMax();
    priorityQueue.display();

    cout << "Size: " << priorityQueue.getSize() << endl;
}

// Default constructor
MaxBinaryHeap::MaxBinaryHeap()
{
    capacity = 10;
    arr = new int[capacity];
    size = 0;
}

// Destructor
MaxBinaryHeap::~MaxBinaryHeap()
{
    delete[] arr;
}

// Insert an element at the end of the array and restore heap order
void MaxBinaryHeap::insert(int value)
{
    if (isFull())
    {
        cout << "Heap is full." << endl;
        return;
    }

    *(arr + size) = value;
    size++;

    heapifyUp(size - 1);
}

// Remove the root (maximum element) and restore heap order
void MaxBinaryHeap::removeMax()
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return;
    }

    swapValues(arr, arr + size - 1);

    size--;

    heapifyDown(0);
}

int MaxBinaryHeap::getParentIndex(int index)
{
    if (!isValidIndex(index) || index == 0)
    {
        return -1;
    }

    return (index - 1) / 2;
}

int MaxBinaryHeap::getLeftChildIndex(int index)
{
    int leftChildIndex = (2 * index) + 1;

    if (!isValidIndex(index) || !isValidIndex(leftChildIndex))
    {
        return -1;
    }

    return leftChildIndex;
}

int MaxBinaryHeap::getRightChildIndex(int index)
{
    int rightChildIndex = (2 * index) + 2;

    if (!isValidIndex(index) || !isValidIndex(rightChildIndex))
    {
        return -1;
    }

    return rightChildIndex;
}

int MaxBinaryHeap::getLargerChildIndex(int leftChildIndex, int rightChildIndex)
{
    // Only right child exists
    if (!isValidIndex(leftChildIndex))
    {
        return rightChildIndex;
    }

    // Only left child exists
    if (!isValidIndex(rightChildIndex))
    {
        return leftChildIndex;
    }

    int *leftChild = arr + leftChildIndex;
    int *rightChild = arr + rightChildIndex;

    return (*leftChild > *rightChild) ? leftChildIndex : rightChildIndex;
}

void MaxBinaryHeap::swapValues(int *val1, int *val2)
{
    int temp = *val1;
    *val1 = *val2;
    *val2 = temp;
}

void MaxBinaryHeap::heapifyUp(int index)
{
    int parentIndex = getParentIndex(index);

    if (!isValidIndex(index) || !isValidIndex(parentIndex))
    {
        return;
    }

    int *parent = arr + parentIndex;
    int *child = arr + index;

    if (*child > *parent)
    {
        swapValues(child, parent);
        heapifyUp(parentIndex);
    }
}

void MaxBinaryHeap::heapifyDown(int index)
{
    int leftChildIndex = getLeftChildIndex(index);
    int rightChildIndex = getRightChildIndex(index);

    if (!isValidIndex(index) || (!isValidIndex(leftChildIndex) && !isValidIndex(rightChildIndex)))
    {
        return;
    }

    int *parent = arr + index;

    int largerChildIndex = getLargerChildIndex(leftChildIndex, rightChildIndex);
    int *largerChild = arr + largerChildIndex;

    if (*parent < *largerChild)
    {
        swapValues(parent, largerChild);
        heapifyDown(largerChildIndex);
    }
}

// Return the maximum element at the root
int MaxBinaryHeap::getMax()
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return -1;
    }

    return *arr;
}

// Return the current number of elements
int MaxBinaryHeap::getSize()
{
    return size;
}