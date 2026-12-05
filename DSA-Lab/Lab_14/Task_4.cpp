#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class LinkedList
{
private:
    struct Node
    {
        string key;
        float value;

        Node *next;
        Node(string k, float v) : key(k), value(v), next(nullptr) {}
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
    bool add(string key, float value)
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
    float get(string key)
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
    int hash(string key)
    {
        int ascii = 0;
        for (int i = 0; i < key.size(); i++)
        {
            ascii += (int)key[i];
        }

        return ascii % capacity;
    }

public:
    HashTable();
    ~HashTable();
    void insert(string key, float value);
    float get(string key);
    void display();
};

double currencyConverter(double amount, string fromCurrency, string toCurrency)
{
    static HashTable hashmap;
    static bool ready = false;
    if (!ready)
    {
        hashmap.insert("PKR", 1.00);
        hashmap.insert("USD", 277.20);
        hashmap.insert("GBP", 359.52);
        hashmap.insert("EUR", 300.26);
        ready = true;
    }

    double fromRate = hashmap.get(fromCurrency);
    double toRate = hashmap.get(toCurrency);

    if (fromRate == -1 || toRate == -1)
    {
        cout << "Unsupported Currency" << endl;
        return -1;
    }

    return (double)(amount * fromRate) / toRate;
}

int main()
{
    double pkr = currencyConverter(100, "USD", "PKR"); // pkr = 27719.58
    cout << pkr << endl;
    double gbp = currencyConverter(100000, "PKR", "GBP"); // gbp = 278.15
    cout << fixed << setprecision(2) << gbp << endl;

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

// Insert a key-value pair into the hash table
void HashTable::insert(string key, float value)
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
float HashTable::get(string key)
{
    if (isEmpty())
    {
        cout << "Table is empty." << endl;
        return -1;
    }

    int hashedIndex = hash(key);

    float value = (table + hashedIndex)->get(key);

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
