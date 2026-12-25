#include <iostream>
#include <string>

// **********************Q1**********************
Node *reverseList(Node *head)
{
    // Initialize pointers for reversing the links
    Node *prev = nullptr;
    Node *temp = head;

    // Traverse the entire linked list
    while (temp != nullptr)
    {
        // Save the next node before modifying the current link
        Node *nextNode = temp->next;

        // Reverse the current node's link to point to the previous node
        temp->next = prev;

        // Move prev and temp one node forward
        prev = temp;
        temp = nextNode;
    }

    // Return the new head of the reversed linked list
    return prev;
}

// **********************Q2**********************
int countNodesAtLevel(Node *root, int level, int currentLevel = 0)
{
    // Base case: If the current node is NULL, no node exists at this level
    if (root == nullptr)
        return 0;

    // If the target level is reached, count the current node
    if (currentLevel == level)
        return 1;

    // Recursively count nodes in the left subtree
    int leftCount = countNodesAtLevel(root->left, level, currentLevel + 1);

    // Recursively count nodes in the right subtree
    int rightCount = countNodesAtLevel(root->right, level, currentLevel + 1);

    // Return the total number of nodes found at the target level
    return leftCount + rightCount;
}

// **********************Q3**********************
// Part (A)
// Search for a student in the BST using their roll number
TreeNode *searchBST(TreeNode *root, int rollnumber)
{
    // Base case: The tree is empty or the student does not exist
    if (root == nullptr)
    {
        return nullptr;
    }

    // If the roll number matches, return the current node
    if (root->rollnumber == rollnumber)
    {
        return root;
    }

    // If the target roll number is smaller, search the left subtree
    if (rollnumber < root->rollnumber)
    {
        return searchBST(root->left, rollnumber);
    }

    // Otherwise, search the right subtree
    return searchBST(root->right, rollnumber);
}

bool verifyMigration(TreeNode *root, ListNode *head)
{
    // Traverse the linked list to verify each student record
    ListNode *temp = head;

    while (temp != nullptr)
    {
        // Search for the current student in the BST using their roll number
        TreeNode *student = searchBST(root, temp->rollnumber);

        // Return false if the student does not exist in the BST
        if (student == nullptr)
        {
            return false;
        }

        // Verify that both the roll number and CGPA match the original record
        if (student->rollnumber != temp->rollnumber || student->cgpa != temp->cgpa)
        {
            return false;
        }

        // Move to the next student in the linked list
        temp = temp->next;
    }

    // All student records have been successfully verified
    return true;
}

// Part (B)
/*
    Yes, a hash table would be more efficient for searching student records
    because it ideally provides constant-time searching,
    compared to a balanced BST, which has logarithmic search time.
*/

// **********************Q4**********************
/*
    Below solution uses a combination of two heaps:
        A Min Heap to prioritize messages by timestamp (earliest first).
        A Max Heap within each timestamp group to prioritize messages by priority (highest first).
*/
#include <iostream>
#include <string>
using namespace std;

struct Message
{
    // Default values
    string text = "";
    int timestamp = -1;
    int priority = 0;
};

// Reusable non-member functions for a heap
bool isValidIndex(int index, int size)
{
    return (index >= 0 && index < size);
}

int getParentIndex(int index, int size)
{
    if (!isValidIndex(index, size) || index == 0)
    {
        return -1;
    }

    return (index - 1) / 2;
}

int getLeftChildIndex(int index, int size)
{
    int leftChildIndex = (2 * index) + 1;

    if (!isValidIndex(index, size) || !isValidIndex(leftChildIndex, size))
    {
        return -1;
    }

    return leftChildIndex;
}

int getRightChildIndex(int index, int size)
{
    int rightChildIndex = (2 * index) + 2;

    if (!isValidIndex(index, size) || !isValidIndex(rightChildIndex, size))
    {
        return -1;
    }

    return rightChildIndex;
}

// Max heap that stores messages having the same timestamp but different priorities
class PriorityMaxHeap
{
private:
    int getLargerChildIndex(int leftChildIndex, int rightChildIndex)
    {
        if (!isValidIndex(leftChildIndex, size))
        {
            return rightChildIndex;
        }

        if (!isValidIndex(rightChildIndex, size))
        {
            return leftChildIndex;
        }

        Message *leftChild = maxHeapRoot + leftChildIndex;
        Message *rightChild = maxHeapRoot + rightChildIndex;

        return (leftChild->priority > rightChild->priority) ? leftChildIndex : rightChildIndex;
    }

    void swapMessages(Message *first, Message *second)
    {
        Message temp = *first;
        *first = *second;
        *second = temp;
    }

    void heapifyUp(int index)
    {
        int parentIndex = getParentIndex(index, size);

        if (!isValidIndex(index, size) || !isValidIndex(parentIndex, size))
        {
            return;
        }

        Message *parent = maxHeapRoot + parentIndex;
        Message *child = maxHeapRoot + index;

        if (child->priority <= parent->priority)
        {
            return;
        }

        swapMessages(child, parent);
        heapifyUp(parentIndex);
    }

    void heapifyDown(int index)
    {
        int leftChildIndex = getLeftChildIndex(index, size);
        int rightChildIndex = getRightChildIndex(index, size);

        if (!isValidIndex(index, size) || (!isValidIndex(leftChildIndex, size) && !isValidIndex(rightChildIndex, size)))
        {
            return;
        }

        int largerChildIndex = getLargerChildIndex(leftChildIndex, rightChildIndex);

        Message *parent = maxHeapRoot + index;
        Message *largerChild = maxHeapRoot + largerChildIndex;

        if (parent->priority >= largerChild->priority)
        {
            return;
        }

        swapMessages(parent, largerChild);
        heapifyDown(largerChildIndex);
    }

public:
    Message *maxHeapRoot;
    int size;
    int capacity;

    PriorityMaxHeap()
    {
        capacity = 20;
        maxHeapRoot = new Message[capacity];
        size = 0;
    }

    ~PriorityMaxHeap()
    {
        delete[] maxHeapRoot;
    }

    void insert(Message value)
    {
        if (size == capacity)
        {
            cout << "Heap is full." << endl;
            return;
        }

        *(maxHeapRoot + size) = value;
        size++;

        heapifyUp(size - 1);
    }

    void remove()
    {
        if (size == 0)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        swapMessages(maxHeapRoot, maxHeapRoot + size - 1);
        size--;

        heapifyDown(0);
    }
};

// Min heap that stores priority heaps ordered by timestamp
class TimestampMinHeap
{
private:
    PriorityMaxHeap *minHeapRoot;
    int size;
    int capacity;

    int getSmallerChildIndex(int leftChildIndex, int rightChildIndex)
    {
        if (!isValidIndex(leftChildIndex, size))
        {
            return rightChildIndex;
        }

        if (!isValidIndex(rightChildIndex, size))
        {
            return leftChildIndex;
        }

        PriorityMaxHeap *leftChild = minHeapRoot + leftChildIndex;
        PriorityMaxHeap *rightChild = minHeapRoot + rightChildIndex;

        return (leftChild->maxHeapRoot->timestamp < rightChild->maxHeapRoot->timestamp) ? leftChildIndex : rightChildIndex;
    }

    // Swap heap ownership without copying dynamically allocated arrays
    void swapHeaps(PriorityMaxHeap *first, PriorityMaxHeap *second)
    {
        Message *tempRoot = first->maxHeapRoot;
        first->maxHeapRoot = second->maxHeapRoot;
        second->maxHeapRoot = tempRoot;

        int tempSize = first->size;
        first->size = second->size;
        second->size = tempSize;

        int tempCapacity = first->capacity;
        first->capacity = second->capacity;
        second->capacity = tempCapacity;
    }

    void heapifyUp(int index)
    {
        int parentIndex = getParentIndex(index, size);

        if (!isValidIndex(index, size) || !isValidIndex(parentIndex, size))
        {
            return;
        }

        PriorityMaxHeap *parent = minHeapRoot + parentIndex;
        PriorityMaxHeap *child = minHeapRoot + index;

        if (child->maxHeapRoot->timestamp >= parent->maxHeapRoot->timestamp)
        {
            return;
        }

        swapHeaps(child, parent);
        heapifyUp(parentIndex);
    }

    void heapifyDown(int index)
    {
        int leftChildIndex = getLeftChildIndex(index, size);
        int rightChildIndex = getRightChildIndex(index, size);

        if (!isValidIndex(index, size) || (!isValidIndex(leftChildIndex, size) && !isValidIndex(rightChildIndex, size)))
        {
            return;
        }

        int smallerChildIndex = getSmallerChildIndex(leftChildIndex, rightChildIndex);

        PriorityMaxHeap *parent = minHeapRoot + index;
        PriorityMaxHeap *smallerChild = minHeapRoot + smallerChildIndex;

        if (parent->maxHeapRoot->timestamp <= smallerChild->maxHeapRoot->timestamp)
        {
            return;
        }

        swapHeaps(parent, smallerChild);
        heapifyDown(smallerChildIndex);
    }

public:
    TimestampMinHeap()
    {
        capacity = 20;
        minHeapRoot = new PriorityMaxHeap[capacity];
        size = 0;
    }

    ~TimestampMinHeap()
    {
        delete[] minHeapRoot;
    }

    void insert(Message value)
    {
        // Add the message to an existing priority heap if its timestamp matches
        for (int i = 0; i < size; i++)
        {
            Message *temp = (minHeapRoot + i)->maxHeapRoot;

            if (temp->timestamp == value.timestamp)
            {
                (minHeapRoot + i)->insert(value);
                return;
            }
        }

        if (size == capacity)
        {
            cout << "Heap is full." << endl;
            return;
        }

        // Create a new entry if a distinct timestamp is given
        (minHeapRoot + size)->insert(value);
        size++;

        heapifyUp(size - 1);
    }

    void remove()
    {
        if (size == 0)
        {
            cout << "Heap is empty." << endl;
            return;
        }

        // Remove from the inner priority heap while it contains multiple messages
        if (minHeapRoot->size > 1)
        {
            minHeapRoot->remove();
            return;
        }

        // Remove the timestamp group when its last message is delivered
        swapHeaps(minHeapRoot, minHeapRoot + size - 1);
        size--;

        heapifyDown(0);
    }

    Message getRootValue()
    {
        if (size == 0)
        {
            cout << "Heap is empty." << endl;
            return Message();
        }

        return *(minHeapRoot->maxHeapRoot);
    }

    int getSize()
    {
        return size;
    }
};

int main()
{
    TimestampMinHeap messagesBuffer;

    Message inputMessages[5];

    (inputMessages + 0)->text = "I got robbed!";
    (inputMessages + 0)->timestamp = 1;
    (inputMessages + 0)->priority = 50;

    (inputMessages + 1)->text = "What's cookin', good lookin'?";
    (inputMessages + 1)->timestamp = 3;
    (inputMessages + 1)->priority = 10;

    (inputMessages + 2)->text = "Assignment is due tonight.";
    (inputMessages + 2)->timestamp = 2;
    (inputMessages + 2)->priority = 60;

    (inputMessages + 3)->text = "Cancel next week's plans.";
    (inputMessages + 3)->timestamp = 3;
    (inputMessages + 3)->priority = 40;

    (inputMessages + 4)->text = "Your house is on fire!";
    (inputMessages + 4)->timestamp = 1;
    (inputMessages + 4)->priority = 90;

    cout << "\n===Enter Message Text, Timestamp, Priority===\n";
    for (int i = 0; i < 5; i++)
    {
        cout << (inputMessages + i)->text << ", "
             << (inputMessages + i)->timestamp << ", "
             << (inputMessages + i)->priority << endl;

        messagesBuffer.insert(*(inputMessages + i));
    }

    cout << "\n===Messages Buffer===\n";
    while (messagesBuffer.getSize() > 0)
    {
        Message message = messagesBuffer.getRootValue();
        messagesBuffer.remove();

        cout << message.text << ", "
             << message.timestamp << ", "
             << message.priority << endl;
    }
}