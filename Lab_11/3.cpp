#include <iostream>
#include <fstream>
#include <string>

// Проверяет, является ли символ английской буквой
bool isEnglishLetter(char symbol)
{
    return (symbol >= 'a' && symbol <= 'z') ||
           (symbol >= 'A' && symbol <= 'Z');
}

// Переводит заглавную английскую букву в строчную
char toLowerEnglish(char symbol)
{
    if (symbol >= 'A' && symbol <= 'Z')
    {
        return symbol + ('a' - 'A');
    }

    return symbol;
}

// Переводит строчную английскую букву в заглавную
char toUpperEnglish(char symbol)
{
    if (symbol >= 'a' && symbol <= 'z')
    {
        return symbol - ('a' - 'A');
    }

    return symbol;
}

// Считывает всё содержимое файла и возвращает его в виде строки
std::string readFile(const std::string& fileName)
{
    std::ifstream inputFile(fileName);

    std::string text = "";
    char symbol;

    while (inputFile.get(symbol))
    {
        text += symbol;
    }

    inputFile.close();

    return text;
}

// Подсчитывает, сколько раз определённая буква встречается в тексте
int countLetterInText(const std::string& text, char letter)
{
    int count = 0;

    for (int i = 0; i < text.length(); i++)
    {
        if (toLowerEnglish(text[i]) == letter)
        {
            count++;
        }
    }

    return count;
}

// Проверяет, была ли буква уже добавлена в массив выбранных букв
bool isAlreadySelected(char letter, char selectedLetters[], int count)
{
    for (int i = 0; i < count; i++)
    {
        if (selectedLetters[i] == letter)
        {
            return true;
        }
    }

    return false;
}

// Находит десять наиболее часто встречающихся букв в тексте
void findTopTenLetters(const std::string& text, char topLetters[])
{
    int topCount = 0;

    for (int i = 0; i < 10; i++)
    {
        int maxCount = 0;
        char maxLetter = 0;

        for (char letter = 'a'; letter <= 'z'; letter++)
        {
            if (!isAlreadySelected(letter, topLetters, topCount))
            {
                int currentCount = countLetterInText(text, letter);

                if (currentCount > maxCount)
                {
                    maxCount = currentCount;
                    maxLetter = letter;
                }
            }
        }

        if (maxCount == 0)
        {
            break;
        }

        topLetters[topCount] = maxLetter;
        topCount++;
    }
}

char findOnlyOneTopLetter(std::string word, char topLetters[])
{
    bool isTopLetter[26] = {};

    // Отмечаем буквы из топ-10
    for (int i = 0; i < 10; i++)
    {
        isTopLetter[topLetters[i] - 'a'] = true;
    }

    char foundLetter = 0;

    // Проверяем буквы слова
    for (int i = 0; i < word.length(); i++)
    {
        char currentLetter = toLowerEnglish(word[i]);

        if (isEnglishLetter(currentLetter) &&
            isTopLetter[currentLetter - 'a'])
        {
            if (foundLetter == 0)
            {
                foundLetter = currentLetter;
            }
            else if (foundLetter != currentLetter)
            {
                return 0;
            }
        }
    }

    return foundLetter;
}

int main()
{
    // Считываем весь текст из файла text1.txt
    std::string text = readFile("text1.txt");

    // Создаём массив для хранения десяти наиболее частых букв
    char topLetters[10] = {};

    // Находим десять наиболее часто встречающихся букв
    findTopTenLetters(text, topLetters);

    // Открываем файл для записи результата
    std::ofstream outputFile("output.txt");

    int i = 0;

    // Перебираем весь исходный текст
    while (i < text.length())
    {
        // Если текущий символ является английской буквой,
        // начинаем собирать слово
        if (isEnglishLetter(text[i]))
        {
            std::string word = "";

            // Собираем слово, включая дефисы и апострофы внутри него
            while (i < text.length())
            {
                if (isEnglishLetter(text[i]))
                {
                    word += text[i];
                    i++;
                }
                else if ((text[i] == '-' || text[i] == '\'') &&
                         i + 1 < text.length() &&
                         isEnglishLetter(text[i + 1]))
                {
                    word += text[i];
                    i++;
                }
                else
                {
                    break;
                }
            }

            // Проверяем, содержит ли слово ровно одну
            // различную букву из топ-10
            char foundLetter = findOnlyOneTopLetter(word, topLetters);

            // Если такая буква найдена
            if (foundLetter != 0)
            {
                // Выводим всё слово заглавными буквами
                for (int j = 0; j < word.length(); j++)
                {
                    outputFile << toUpperEnglish(word[j]);
                }

                // После слова выводим найденную букву в скобках
                outputFile << "(" << toUpperEnglish(foundLetter) << ")";
            }
            else
            {
                // Если условие не выполнено, записываем слово без изменений
                outputFile << word;
            }
        }
        else
        {
            // Сохраняем пробелы, знаки препинания и переносы строк
            outputFile << text[i];
            i++;
        }
    }

    // Выводим список десяти наиболее частых букв
    outputFile << std::endl << std::endl;

    for (int i = 0; i < 10; ++i)
    {
        outputFile << "Top letter " << (i + 1) << ": "
                   << toUpperEnglish(topLetters[i]) << std::endl;
    }

    // Закрываем файл с результатом
    outputFile.close();

    std::cout << "Result saved to output.txt" << std::endl;

    return 0;
}