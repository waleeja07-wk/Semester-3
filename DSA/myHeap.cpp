#include <iostream>
using namespace std;

class heap
{
private:
    int *arr;
    int size;
    int cap;

    int parent(int c) { return c / 2; }
    int leftChild(int p) { return 2 * p; }
    int rightChild(int p) { return (2 * p) + 1; }

public:
    heap(int c);
    heap(int *ar, int c, int s);
    ~heap();
    int getSize() { return size; }
    void insert(int val);
    int getMin();
    void heapify(int pos);
    void deleteMin();
    void buildHeap();
    void print();
};

heap::heap(int c)
{
    cap = c;
    size = 0;
    arr = new int[cap + 1];
}

heap::heap(int *ar, int c, int s)
{
    cap = c;
    size = s;
    arr = ar;
}

heap::~heap()
{
    delete[] arr;
}

void heap::insert(int val)
{
    if (size == cap)
    {
        cout << "Heap is Full!" << endl;
        return;
    }
    else
    {
        size++;
        *(arr + size) = val;
    }

    for (int i = size; i > 1; i = i / 2)
    {
        int child = i;
        int par = parent(child);
        if (*(arr + child) < *(arr + par))
        {
            swap(*(arr + child), *(arr + par));
        }
        else
            break;
    }
}

void heap::deleteMin()
{
    if (size == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }

    *(arr + 1) = *(arr + size);
    size--;
    heapify(1);
}

int heap::getMin()
{
    if (size == 0)
    {
        cout << "Heap is empty" << endl;
        return -1;
    }
    int min = *(arr + 1);
    return min;
}

void heap::buildHeap()
{
    if (size == 0)
    {
        cout << "Heap is empty" << endl;
        return;
    }

    int n = size / 2;
    for (int i = n; i > 0; i--)
    {
        heapify(i);
    }
}

void heap::heapify(int pos)
{
    int smallest = pos;
    int l = leftChild(pos);
    int r = rightChild(pos);

    if (l <= size && arr[l] < arr[smallest])
    {
        smallest = l;
    }

    if (r <= size && arr[r] < arr[smallest])
    {
        smallest = r;
    }

    if (smallest != pos)
    {
        swap(arr[smallest], arr[pos]);
        heapify(smallest);
    }
}

void heap::print()
{
    for (int i = 1; i <= size; i++)
    {
        cout << *(arr + i) << " ";
    }
    cout << endl;
}

int main()
{
    heap h(10);
    h.insert(3);
    h.insert(5);
    h.insert(8);
    h.insert(1);
    cout << h.getSize() << endl;
    h.print();
    cout << h.getMin() << endl;
    h.deleteMin();
    h.print();

    int arr[] = {0, 3, 6, 5, 8, 5, 4, 10};
    int size = sizeof(arr) / sizeof(int);

    heap h2(arr, size, size - 1);
    h2.print();
    h2.buildHeap();
    h2.print();
}