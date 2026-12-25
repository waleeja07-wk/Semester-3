#include <iostream>

// **********************Q1**********************
void insert(Node *head, int value)
{
    Node *newNode = new Node(value);

    // Empty list or insertion at the beginning
    if (!head || value < head->data)
    {
        newNode->next = head;

        if (head)
        {
            head->prev = newNode;
        }

        head = newNode;
        return;
    }

    // Find the correct insertion position
    Node *temp = head;

    while (temp->next && temp->next->data <= value)
    {
        temp = temp->next;
    }

    // Insert after temp
    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next)
    {
        temp->next->prev = newNode;
    }

    temp->next = newNode;
}

// **********************Q2**********************
int minOperations(int *logs, int size)
{
    Stack stack(0); // Dummy push due to parameterized constructor
    stack.pop();    // Clear the stack

    for (int i = 0; i < size; i++)
    {
        int operation = *(logs + i);

        if (operation == -1)
        {
            if (stack.getSize() > 0)
            {
                stack.pop();
            }
        }
        else if (operation == 0)
        {
            continue; // Stay in the current folder
        }
        else
        {
            stack.push(operation); // Enter a child folder
        }
    }

    return stack.getSize();
}

// **********************Q3**********************
int Queue::dequeue()
{
    if (isEmpty())
    {
        std::cout << "Queue is empty" << std::endl;
        return -1;
    }

    int minIndex = front;
    int minTime = *(arr + front);

    // Find the minimum boarding time
    int i = front;
    while (i != rear)
    {
        i++;

        if (i == capacity)
        {
            i = 0;
        }

        if (*(arr + i) < minTime)
        {
            minTime = *(arr + i);
            minIndex = i;
        }
    }

    // Bring minimum to front and shift elements toward the rear
    i = minIndex;
    while (i != front)
    {
        int previous = (i == 0) ? capacity - 1 : i - 1;

        *(arr + i) = *(arr + previous);

        i = previous;
    }

    *(arr + front) = minTime;

    // Dequeue the front element
    front++;

    if (front == capacity)
    {
        front = 0;
    }

    size--;

    return minTime;
}