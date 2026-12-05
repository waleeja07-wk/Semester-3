#include <iostream>
#include "TreePrinter.hpp"
using namespace std;

class MinBinaryHeap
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
    MinBinaryHeap();
    ~MinBinaryHeap();
    void insert(int value);
    void removeMin();
    int getMin();
    int getSize();
    void buildHeap(int *values, int size);
    void resize();
    void PreOrder(int index);
    void PostOrder(int index);
    void InOrder(int index);
    void LevelOrder(int index);
    void display() { TreePrinter<int>::print(arr, size); }
};

int main()
{
    cout << "MIN HEAP" << endl;
    MinBinaryHeap priorityQueue1;
    priorityQueue1.insert(10);
    priorityQueue1.insert(20);
    priorityQueue1.display();
    cout << "Size: " << priorityQueue1.getSize() << endl;

    priorityQueue1.insert(30);
    priorityQueue1.display();

    cout << "Size: " << priorityQueue1.getSize() << endl;

    priorityQueue1.removeMin();
    priorityQueue1.display();

    // cout << "MIN HEAP FROM AN ARRAY" << endl;
    // MinBinaryHeap priorityQueue2;
    // int arr[] = {4, 3, 5, 1};
    // int size = 4;
    // priorityQueue2.buildHeap(arr, size);
    // priorityQueue2.display();
    // cout << "PRE OREDR: ";
    // priorityQueue2.PreOrder(0);
    // cout << endl;
    // cout << "POST OREDR: ";
    // priorityQueue2.PostOrder(0);
    // cout << endl;
    // cout << "IN OREDR: ";
    // priorityQueue2.InOrder(0);
    // cout << endl;
    // cout << "LEVEL OREDR: ";
    // priorityQueue2.LevelOrder(0);
}

// Default constructor
MinBinaryHeap::MinBinaryHeap()
{
    capacity = 2;
    arr = new int[capacity];
    size = 0;
}

// Destructor
MinBinaryHeap::~MinBinaryHeap()
{
    delete[] arr;
}

void MinBinaryHeap::PreOrder(int index)
{
    if (isEmpty())
    {
        cout << "TREE IS EMPTY!" << endl;
        return;
    }

    if (!isValidIndex(index))
        return;
    int leftIdx = getLeftChildIndex(index);
    int rightIdx = getRightChildIndex(index);

    cout << *(arr + index) << " ";
    PreOrder(leftIdx);
    PreOrder(rightIdx);
}

void MinBinaryHeap::PostOrder(int index)
{
    if (isEmpty())
    {
        cout << "TREE IS EMPTY!" << endl;
        return;
    }

    if (!isValidIndex(index))
        return;

    int left = getLeftChildIndex(index);
    int right = getRightChildIndex(index);

    PostOrder(left);
    PostOrder(right);
    cout << *(arr + index) << " ";
}

void MinBinaryHeap::InOrder(int index)
{
    if (isEmpty())
    {
        cout << "TREE IS EMPTY!" << endl;
        return;
    }

    if (!isValidIndex(index))
        return;

    int left = getLeftChildIndex(index);
    int right = getRightChildIndex(index);

    PostOrder(left);
    cout << *(arr + index) << " ";
    PostOrder(right);
}

void MinBinaryHeap::LevelOrder(int index)
{
    for (int i = index; i < size; i++)
    {
        cout << *(arr + i) << " ";
    }
}

void MinBinaryHeap::resize()
{
    int oldCapacity = capacity;
    capacity *= 2;
    int *newArr = new int[capacity];

    for (int i = 0; i < oldCapacity; i++)
    {
        *(newArr + i) = *(arr + i);
    }

    delete[] arr;
    arr = newArr;
}

void MinBinaryHeap::buildHeap(int *values, int size)
{
    for (int i = 0; i < size; i++)
    {
        insert(values[i]);
    }
}
// Insert an element at the end of the array and restore heap order
void MinBinaryHeap::insert(int value)
{
    if (isFull())
    {
        cout << "Heap is full - Resizing..." << endl;
        resize();
    }

    *(arr + size) = value;
    size++;

    heapifyUp(size - 1);
}

// Remove the root (Minimum element) and restore heap order
void MinBinaryHeap::removeMin()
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

int MinBinaryHeap::getParentIndex(int index)
{
    if (!isValidIndex(index) || index == 0)
    {
        return -1;
    }

    return (index - 1) / 2;
}

int MinBinaryHeap::getLeftChildIndex(int index)
{
    int leftChildIndex = (2 * index) + 1;

    if (!isValidIndex(index) || !isValidIndex(leftChildIndex))
    {
        return -1;
    }

    return leftChildIndex;
}

int MinBinaryHeap::getRightChildIndex(int index)
{
    int rightChildIndex = (2 * index) + 2;

    if (!isValidIndex(index) || !isValidIndex(rightChildIndex))
    {
        return -1;
    }

    return rightChildIndex;
}

int MinBinaryHeap::getLargerChildIndex(int leftChildIndex, int rightChildIndex)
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

    return (*leftChild < *rightChild) ? leftChildIndex : rightChildIndex;
}

void MinBinaryHeap::swapValues(int *val1, int *val2)
{
    int temp = *val1;
    *val1 = *val2;
    *val2 = temp;
}

void MinBinaryHeap::heapifyUp(int index)
{
    int parentIndex = getParentIndex(index);

    if (!isValidIndex(index) || !isValidIndex(parentIndex))
    {
        return;
    }

    int *parent = arr + parentIndex;
    int *child = arr + index;

    if (*child < *parent)
    {
        swapValues(child, parent);
        heapifyUp(parentIndex);
    }
}

void MinBinaryHeap::heapifyDown(int index)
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

    if (*parent > *largerChild)
    {
        swapValues(parent, largerChild);
        heapifyDown(largerChildIndex);
    }
}

// Return the Minimum element at the root
int MinBinaryHeap::getMin()
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return -1;
    }

    return *arr;
}

// Return the current number of elements
int MinBinaryHeap::getSize()
{
    return size;
}