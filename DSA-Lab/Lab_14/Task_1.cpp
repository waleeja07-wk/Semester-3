#include <iostream>
#include <string>
using namespace std;

class LinkedList
{
public:
    struct Node
    {
        int key;
        string value;

        Node *next;
        Node(int k, string v) : key(k), value(v), next(nullptr) {}
    };

    Node *head;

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
    bool add(int key, string value)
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

bool isPrime(int n)
{
    if (n >= 1 && n <= 3)
    {
        return true;
    }

    for (int i = 2; i < n; i++)
    {
        if (n % i == 0)
        {
            return false;
        }
    }
    return true;
}

class HashTable
{
private:
    LinkedList *table;
    int size;
    int capacity;

    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }

    // Calculate a valid array index through hashing
    int hash(int key) { return key % capacity; }

public:
    HashTable();
    ~HashTable();
    void insert(int key, string value);
    void remove(int key);
    string get(int key);
    void reHash();
    void display();
};

int main()
{
    HashTable hashmap;

    hashmap.insert(500, "Ahmad");
    hashmap.insert(52, "Basit");
    hashmap.insert(273, "Ali");
    hashmap.insert(77, "Muneeb");
    hashmap.insert(102, "Noman");
    hashmap.insert(123, "Omar");
    cout << "BEFORE REHASH:" << endl;
    hashmap.display();

    // Collision insertions
    hashmap.insert(49, "Usman");  // Collision at index 5
    hashmap.insert(60, "Hamza");  // Collision at index 5
    hashmap.insert(71, "Hassan"); // Collision at index 5
    hashmap.insert(63, "Zain");   // Collision at index 8
    hashmap.insert(74, "Saad");   // Collision at index 8

    cout << "AFTER REHASH:" << endl;
    hashmap.display();

    return 0;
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

void HashTable::reHash()
{
    int oldCapcity = capacity;
    capacity *= 2;

    while (!isPrime(capacity))
    {
        capacity++;
    }

    LinkedList *newTable = new LinkedList[capacity];

    for (int i = 0; i < oldCapcity; i++)
    {
        LinkedList::Node *curr = (table + i)->head;

        while (curr)
        {
            int index = hash(curr->key);
            (newTable + index)->add(curr->key, curr->value);
            curr = curr->next;
        }
    }

    delete[] table;
    table = newTable;
}

// Insert a key-value pair into the hash table
void HashTable::insert(int key, string value)
{
    float loadFactor = (float)size / capacity;

    if (loadFactor > 0.7)
    {
        reHash();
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
