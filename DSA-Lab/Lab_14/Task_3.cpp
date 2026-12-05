#include <iostream>
#include <string>
using namespace std;

class LinkedList
{
private:
    struct Node
    {
        int key;
        int value;

        Node *next;
        Node(int k, int v) : key(k), value(v), next(nullptr) {}
    };

    Node *head;

public:
    LinkedList()
    {
        head = nullptr;
    }

    ~LinkedList()
    {
        while (head)
        {
            Node *removalNode = head;
            head = head->next;
            delete removalNode;
        }
    }

    // Insert an element at the head of the list without allowing duplicate keys
    bool add(int key, int value)
    {
        Node *temp = head;

        // Check whether the key already exists in the list
        while (temp)
        {
            if (temp->key == key)
            {
                return false; // Duplicate key
            }

            temp = temp->next;
        }

        Node *newNode = new Node(key, value);

        // Prepend the new node to the existing list
        newNode->next = head;
        head = newNode;

        return true; // Success
    }

    // Return the value corresponding to the specified key
    int get(int key)
    {
        if (head == nullptr)
        {
            return -1;
        }

        Node *searchNode = head;

        while (searchNode)
        {
            if (searchNode->key == key)
            {
                return searchNode->value;
            }

            searchNode = searchNode->next;
        }

        return -1; // Sentinel value to indicate not found
    }

    // Display all key-value pairs in the linked list
    void display()
    {
        Node *temp = head;

        cout << "[";
        while (temp)
        {
            cout << "(" << temp->key << ", " << temp->value << ")";

            if (temp->next)
            {
                cout << ", ";
            }

            temp = temp->next;
        }
        cout << "]";
    }
};

class HashTable
{
private:
    LinkedList *table;
    int size;
    int capacity;

    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }

    // Calculate a valid array index through hashing
    int hash(int key) { return ((key % capacity) + capacity) % capacity; }

public:
    HashTable();
    ~HashTable();
    void insert(int key, int value);
    int get(int key);
    void display();
};

int *findIndices(int *nums, int size, int target)
{
    HashTable hashmap;
    int *res = new int[2];
    int need = 0;

    for (int i = 0; i < size; i++)
    {
        need = target - nums[i];
        int x = hashmap.get(need);
        if (x == -1)
        {
            hashmap.insert(nums[i], i);
        }

        else
        {
            res[0] = x;
            res[1] = i;
            break;
        }
    }

    hashmap.display();
    return res;
}

int main()
{
    int arr[] = {-3, 4, 3};
    int *out = findIndices(arr, 3, 0);

    cout << out[0] << " " << out[1];
    delete[] out;
}

HashTable::HashTable()
{
    capacity = 11; // Prime number

    // Dynamically allocate an array of linked lists (buckets)
    table = new LinkedList[capacity];

    size = 0;
}

HashTable::~HashTable()
{
    // Deallocate the array of linked lists
    // Each LinkedList destructor automatically clears its own nodes
    delete[] table;
}

// Insert a key-value pair into the hash table
void HashTable::insert(int key, int value)
{
    if (isFull())
    {
        cout << "Table is full." << endl;
        return;
    }

    int hashedIndex = hash(key);

    // Insert into the linked list at the calculated index
    // If a collision occurs, the new node is prepended to that list
    int success = (table + hashedIndex)->add(key, value);

    if (success == false)
    {
        cout << "Duplicate keys not allowed." << endl;
        return;
    }

    size++;
}

// Search for a key and return its value
int HashTable::get(int key)
{
    if (isEmpty())
    {
        cout << "Table is empty." << endl;
        return -1;
    }

    int hashedIndex = hash(key);

    int value = (table + hashedIndex)->get(key);

    if (value == -1)
    {
        cout << "Given key does not exist." << endl;
    }

    return value;
}

// Display all buckets with their linked lists
void HashTable::display()
{
    cout << "[\n";

    for (int i = 0; i < capacity; i++)
    {
        cout << i << ": ";
        (table + i)->display();

        if (i < capacity - 1)
        {
            cout << ",";
        }

        cout << endl;
    }

    cout << "]\n";
}