#include <iostream>
#include <vector>

int main()
{
    int n = 0;
    int m = 0;

    std::cout << "n (rows), m (columns) = ";
    std::cin >> n >> m;

    if (n <= 0 || m <= 0 || n > 100 || m > 100)
    {
        return 1;
    }

    std::vector<std::vector<int>> matrix;

    std::cout << "Enter matrix elements:\n";

    for (int i = 0; i < n; ++i)
    {
        std::vector<int> row;

        for (int j = 0; j < m; ++j)
        {
            int value = 0;
            std::cin >> value;

            row.push_back(value);
        }

        matrix.push_back(row);
    }

    int minElement = matrix[0][0];
    int minColumn = 0;

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (matrix[i][j] < minElement)
            {
                minElement = matrix[i][j];
                minColumn = j;
            }
        }
    }

    for (int i = 0; i < n; ++i)
    {
        if (matrix[i][minColumn] < 0)
        {
            matrix[i][minColumn] = 0;
        }
    }

    std::cout << "\nResult:\n";

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            std::cout << matrix[i][j] << "\t";
        }

        std::cout << '\n';
    }

    matrix.clear();

    return 0;
}