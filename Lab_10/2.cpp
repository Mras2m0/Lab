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
        if (number % 10 == 5)
        {
            return true;
        }

        number /= 10;
    }

    return false;
}

int main()
{
    int n = 0;

    std::cout << "n = ";
    std::cin >> n;

    if (n < 0 || n > 10000)
    {
        return 1;
    }

    std::vector<int> numbers;

    for (int i = 0; i < n; ++i)
    {
        int value = 0;

        std::cout << "Number " << i + 1 << ": ";
        std::cin >> value;

        numbers.push_back(value);
    }

    for (int i = 0; i < numbers.size();)
    {
        if (hasRepeatedDigits(numbers[i]))
        {
            numbers.erase(numbers.begin() + i);
        }
        else
        {
            ++i;
        }
    }

    for (int i = 0; i < numbers.size();)
    {
        if (hasFive(numbers[i]))
        {
            numbers.insert(numbers.begin() + i + 1, numbers[i]);
            i += 2;
        }
        else
        {
            ++i;
        }
    }

    std::cout << "\nResult: ";

    for (int i = 0; i < numbers.size(); ++i)
    {
        std::cout << numbers[i] << " ";
    }

    std::cout << '\n';

    return 0;
}