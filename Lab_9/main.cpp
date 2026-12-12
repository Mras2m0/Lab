#include <iostream>

struct Node {
    int data;
    Node* next;
};

void Add(Node*& head, Node*& tail, int x) {
    Node* p = new Node{x, nullptr};

    if (head == nullptr) {
        head = p;
        tail = p;
    }
    else {
        tail->next = p;
        tail = p;
    }
}
int count(int x) {
    int count = 0;

    while (x > 0) {
        count++;
        x /= 10;
    }

    return count;
}

int first_digit(int x) {
    while (x >= 10) {
        x /= 10;
    }
    return x;
}

bool isSuitable(int number) {
    if (number < 100 || number > 999)
    {
        return false;
    }

    while (number > 0)
    {
        int digit = number % 10;
        if (digit % 2 != 0)
        {
            return false;
        }
        number /= 10;
    }
    return true;
}

bool hasSuitable(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        if (isSuitable(current->data)) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void sort(Node* head)
{
    bool changed;

    do
    {
        changed = false;
        Node* current = head;

        while (current != nullptr && current->next != nullptr)
        {
            if (first_digit(current->data) > first_digit(current->next->data))
            {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;

                changed = true;
            }

            current = current->next;
        }
    }
    while (changed);
}

void removeElements(Node*& head)
{
    Node dummy{0, head};
    Node* previous = &dummy;

    while (previous->next != nullptr)
    {
        Node* current = previous->next;

        if (count(current->data) % 2 == 0)
        {
            previous->next = current->next;
            delete current;
        }
        else
        {
            previous = previous->next;
        }
    }

    head = dummy.next;
}

void duplicateElements(Node* head)
{
    Node* current = head;

    while (current != nullptr)
    {
        Node* copy = new Node{current->data, current->next};

        current->next = copy;
        current = copy->next;
    }
}

void printList(Node* head)
{
    Node* current = head;

    while (current != nullptr)
    {
        std::cout << current->data << " ";
        current = current->next;
    }

    std::cout << '\n';
}

// Освобождение памяти
void clearList(Node*& head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    Node* head = nullptr;
    Node* tail = nullptr;

    int n;

    std::cout << "Enter number of elements: ";
    std::cin >> n;

    if (n < 0)
    {
        return 1;
    }

    std::cout << "Enter numbers:\n";

    for (int i = 0; i < n; i++)
    {
        int number;
        std::cin >> number;

        Add(head, tail, number);
    }

    if (hasSuitable(head))
    {
        sort(head);
    }
    else
    {
        removeElements(head);
        duplicateElements(head);
    }

    std::cout << "Result: ";
    printList(head);

    clearList(head);

    return 0;
}