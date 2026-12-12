#include <iostream>
#include <vector>

int main()
{
    int n, m;

    std::cout << "Enter rows and columns: ";
    std::cin >> n >> m;

    if (n <= 0 || m <= 0 || n > 100 || m > 100)
    {
        return 1;
    }

    std::vector<std::vector<int>> matrix(n, std::vector<int>(m));

    std::cout << "Enter numbers:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            std::cin >> matrix[i][j];
        }
    }

    int minElement = matrix[0][0];
    int minColumn = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (matrix[i][j] < minElement)
            {
                minElement = matrix[i][j];
                minColumn = j;
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (matrix[i][minColumn] < 0)
        {
            matrix[i][minColumn] = 0;
        }
    }

    std::cout << "Result:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            std::cout << matrix[i][j] << " ";
        }

        std::cout << '\n';
    }

    return 0;
}