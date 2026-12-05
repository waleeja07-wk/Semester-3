#include <iostream>
#include <string>
using namespace std;

class LinkedList
{
public:
    struct Student
    {
        string name;
        int age;
        float CGPA;

        bool operator==(const Student &other) const
        {
            return name == other.name &&
                   age == other.age &&
                   CGPA == other.CGPA;
        }
    };

    struct Node
    {
        string key;
        Student value;

        Node *next;
        Node(string k, Student v) : key(k), value(v), next(nullptr) {}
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

    Node *getHead()
    {
        return head;
    }

    // Insert an element at the head of the list without allowing duplicate keys
    bool add(string key, Student value)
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

    // Remove the node containing the specified key
    bool remove(string key)
    {
        if (head == nullptr)
        {
            return false;
        }

        Node *removalNode = nullptr;

        if (head->key == key)
        {
            removalNode = head;
            head = head->next;
        }
        else
        {
            Node *temp = head;

            while (temp->next)
            {
                if (temp->next->key == key)
                {
                    removalNode = temp->next;
                    temp->next = removalNode->next;
                    break;
                }

                temp = temp->next;
            }
        }

        // If no matching node was found, nothing is removed
        if (removalNode == nullptr)
        {
            return false;
        }

        // Free the memory occupied by the removed node
        delete removalNode;

        return true;
    }

    // Return the value corresponding to the specified key
    Student get(string key)
    {
        if (head == nullptr)
        {
            return Student{};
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

        return Student{}; // Sentinel value to indicate not found
    }

    // Display all key-value pairs in the linked list
    void display()
    {
        Node *temp = head;

        cout << "[";
        while (temp)
        {
            cout << "(" << temp->key << " : ";
            cout << "{" << temp->value.name << ", " << temp->value.age << ", " << temp->value.CGPA << "}" << ")";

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
    void insert(string key, LinkedList::Student value);
    void remove(string key);
    LinkedList::Student get(string key);
    void display();
};

int main()
{
    HashTable hashmap;

    hashmap.insert("25P-0005", {"Waleeja", 19, 3.3});
    hashmap.insert("25P-0014", {"Areej", 19, 3.0});
    hashmap.insert("25P-0056", {"Areeba", 21, 2.8});
    hashmap.insert("25P-0064", {"Easha", 19, 2.9});
    hashmap.insert("25P-3015", {"Hasnain", 21, 3.0});
    hashmap.insert("25P-0011", {"Awais", 19, 2.7});

    // Collision insertions
    hashmap.insert("25P-0027", {"Talha", 19, 2.7});   // Collision at index 5
    hashmap.insert("25P-0063", {"Ahmed", 22, 3.5});   // Collision at index 5
    hashmap.insert("25P-0567", {"Ayesha", 20, 2.67}); // Collision at index 5
    hashmap.insert("25P-0545", {"Momin", 21, 3.7});   // Collision at index 8
    hashmap.insert("25P-0523", {"Ali", 19, 2.8});     // Collision at index 8

    hashmap.display();

    // Search example
    LinkedList::Student value = hashmap.get("25P-0005");
    cout << "{" << value.name << ", " << value.age << ", " << value.CGPA << "}";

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
void HashTable::insert(string key, LinkedList::Student value)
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

// Remove the key-value pair containing the specified key
void HashTable::remove(string key)
{
    if (isEmpty())
    {
        cout << "Table is empty." << endl;
        return;
    }

    int hashedIndex = hash(key);

    int success = (table + hashedIndex)->remove(key);

    if (success == false)
    {
        cout << "Given key does not exist." << endl;
        return;
    }

    size--;
}

// Search for a key and return its value
LinkedList::Student HashTable::get(string key)
{
    if (isEmpty())
    {
        cout << "Table is empty." << endl;
        return LinkedList::Student{};
    }

    int hashedIndex = hash(key);

    LinkedList::Student value = (table + hashedIndex)->get(key);

    if (value == LinkedList::Student{})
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