#include <iostream>
#include <string>

// **********************Q1**********************
void deleteByValue(Node *head, int value)
{
    if (head == nullptr)
    {
        std::cout << "List is empty." << std::endl;
        return;
    }

    Node *removalNode = head;

    // Search for the value
    do
    {
        if (removalNode->data == value)
        {
            break;
        }

        removalNode = removalNode->next;

    } while (removalNode != head);

    // Value not found
    if (removalNode->data != value)
    {
        std::cout << "Value not found." << std::endl;
        return;
    }

    // If list has only one node
    if (removalNode->next == head && removalNode->prev == head)
    {
        head = nullptr;
    }
    else
    {
        // Connect previous and next nodes
        removalNode->prev->next = removalNode->next;
        removalNode->next->prev = removalNode->prev;

        // If head is being deleted
        if (removalNode == head)
        {
            head = removalNode->next;
        }
    }

    delete removalNode;
}

// **********************Q2**********************
bool isPalindrome(Stack &st)
{
    if (st.getSize() == 0)
    {
        std::cout << "Stack is empty" << std::endl;
        return false;
    }

    int top = st.peek();
    Stack originalOrder(st.getSize(), top);
    Stack reversedOrder(st.getSize(), top);
    st.pop();

    // Copy all remaining elements into both temporary stacks
    while (st.getSize() > 0)
    {
        top = st.pop();
        originalOrder.push(top);
        reversedOrder.push(top);
    }

    // Restore the original stack
    while (originalOrder.getSize() > 0)
    {
        st.push(originalOrder.pop());
    }

    // Compare the first half with the reversed sequence
    int elementCount = st.getSize();
    while (st.getSize() > elementCount / 2)
    {
        if (st.pop() != reversedOrder.pop())
        {
            return false;
        }
    }

    return true;
}

// **********************Q3**********************
struct Student
{
    std::string name;
    float cgpa;
    char grade;
};

Student getMedianGPAStudent(Node *head)
{
    if (head == nullptr)
    {
        std::cout << "No student record found" << std::endl;
        return Student();
    }

    // Count the total number of students
    int studentCount = 0;
    Node *temp = head;
    while (temp)
    {
        temp = temp->next;
        studentCount++;
    }

    // Find the middle student(s)
    Node *leftMiddle = head;
    Node *rightMiddle = head;
    for (int i = 0; i < (studentCount / 2); i++)
    {
        leftMiddle = rightMiddle;
        rightMiddle = rightMiddle->next;
    }

    // If the number of students is odd, return the middle student
    if (studentCount % 2 != 0)
    {
        return rightMiddle->data;
    }

    // If even, calculate the average CGPA of the two middle students
    float median = (leftMiddle->data.cgpa + rightMiddle->data.cgpa) / 2;

    // Update the earlier middle student's CGPA
    leftMiddle->data.cgpa = median;

    return leftMiddle->data;
}