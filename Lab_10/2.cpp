#include <iostream>
#include <vector>

bool hasRepeatedDigits(int number)
{
    while (number > 0)
    {
        int digit = number % 10;
        int remaining = number / 10;

        while (remaining > 0)
        {
            if (remaining % 10 == digit)
            {
                return true;
            }

            remaining /= 10;
        }

        number /= 10;
    }

    return false;
}

bool hasFive(int number)
{
    while (number > 0)
    {
        int digit = number % 10;

        if (digit == 5)
        {
            return true;
        }

        number /= 10;
    }

    return false;
}

int main()
{
    int n;

    std::cout << "Enter number of elements: ";
    std::cin >> n;

    if (n < 0 || n > 10000)
    {
        return 1;
    }

    std::vector<int> numbers(2 * n);

    std::cout << "Enter numbers:\n";

    for (int i = 0; i < n; i++)
    {
        std::cin >> numbers[i];
    }

    int size = 0;

    for (int i = 0; i < n; i++)
    {
        if (!hasRepeatedDigits(numbers[i]))
        {
            numbers[size] = numbers[i];
            size++;
        }
    }

    int newSize = size;

    for (int i = 0; i < size; i++)
    {
        if (hasFive(numbers[i]))
        {
            newSize++;
        }
    }

    int j = newSize - 1;

    for (int i = size - 1; i >= 0; i--)
    {
        numbers[j] = numbers[i];
        j--;

        if (hasFive(numbers[i]))
        {
            numbers[j] = numbers[i];
            j--;
        }
    }

    std::cout << "Result: ";

    for (int i = 0; i < newSize; i++)
    {
        std::cout << numbers[i] << " ";
    }

    std::cout << '\n';

    return 0;
}