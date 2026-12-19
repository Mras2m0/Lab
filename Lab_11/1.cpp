#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

// Проверяет, является ли символ английской буквой
bool isEnglishLetter(char symbol)
{
    return (symbol >= 'a' && symbol <= 'z') ||
           (symbol >= 'A' && symbol <= 'Z');
}

// Переводит заглавную английскую букву в строчную
// Нужно для сравнения слов без учёта регистра
char toLowerEnglish(char symbol)
{
    if (symbol >= 'A' && symbol <= 'Z')
    {
        return static_cast<char>(symbol - 'A' + 'a');
    }

    return symbol;
}

// Сравнивает два слова без учёта регистра
// Возвращает true, если слова одинаковые
bool sameIgnoreCase(const std::string& first, const std::string& second)
{
    // Если длины разные, слова точно не одинаковые
    if (first.length() != second.length())
    {
        return false;
    }

    // Сравниваем символы двух слов по очереди
    for (int i = 0; i < first.length(); ++i)
    {
        if (toLowerEnglish(first[i]) != toLowerEnglish(second[i]))
        {
            return false;
        }
    }

    // Если все символы совпали, слова одинаковые
    return true;
}

bool isSuitableWord(const std::string& baseWord, const std::string& word)
{
    // Массив для подсчёта количества каждой буквы
    int letterCount[26] = {};

    // Запоминаем буквы, которые есть в базовом слове
    bool baseLetters[26] = {};

    // Заполняем массив букв базового слова
    for (int i = 0; i < baseWord.length(); ++i)
    {
        char currentLetter = toLowerEnglish(baseWord[i]);

        if (isEnglishLetter(currentLetter))
        {
            baseLetters[currentLetter - 'a'] = true;
        }
    }

    // Подсчитываем количество каждой буквы проверяемого слова
    for (int i = 0; i < word.length(); ++i)
    {
        if (isEnglishLetter(word[i]))
        {
            char currentLetter = toLowerEnglish(word[i]);
            letterCount[currentLetter - 'a']++;
        }
    }

    // Проверяем дополнительные буквы
    int additionalCount = 0;

    for (int i = 0; i < 26; ++i)
    {
        if (letterCount[i] > 0 && !baseLetters[i])
        {
            additionalCount++;

            // Если разновидностей дополнительных букв больше одной
            if (additionalCount > 1)
            {
                return false;
            }
        }
    }

    // Подходит, если встретилась одна дополнительная буква
    return additionalCount == 1;
}
// Считывает слова из файла и записывает их в вектор
// Апострофы и дефисы внутри слова сохраняются
void extractWords(std::ifstream& inputFile, std::vector<std::string>& words)
{
    std::string currentWord;
    char symbol;

    // Читаем файл посимвольно
    while (inputFile.get(symbol))
    {
        // Если символ является английской буквой,
        // добавляем его к текущему слову
        if (isEnglishLetter(symbol))
        {
            currentWord += symbol;
        }
        // Если встретился апостроф или дефис внутри слова,
        // добавляем его к текущему слову
        else if ((symbol == '\'' || symbol == '-') && !currentWord.empty())
        {
            currentWord += symbol;
        }
        // Если встретился другой символ, завершаем слово
        else if (!currentWord.empty())
        {
            // Убираем апостроф или дефис в конце слова
            if (currentWord.back() == '\'' || currentWord.back() == '-')
            {
                currentWord.pop_back();
            }

            // Добавляем слово, если оно не пустое
            if (!currentWord.empty())
            {
                words.push_back(currentWord);
            }

            currentWord.clear();
        }
    }

    // Обрабатываем последнее слово в файле
    if (!currentWord.empty())
    {
        // Убираем апостроф или дефис в конце
        if (currentWord.back() == '\'' || currentWord.back() == '-')
        {
            currentWord.pop_back();
        }

        if (!currentWord.empty())
        {
            words.push_back(currentWord);
        }
    }
}


void sortByLength(std::vector<std::string>& words)
{
    for (int i = 0; i + 1 < words.size(); ++i)
    {
        for (int j = i + 1; j < words.size(); ++j)
        {
            if (words[i].length() < words[j].length())
            {
                std::string temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // Открываем файл с исходным текстом
    std::ifstream inputFile("text1.txt");

    std::vector<std::string> words;

    // Считываем все слова из файла в вектор
    extractWords(inputFile, words);
    inputFile.close();

    // Получаем от пользователя базовое слово
    std::string baseWord;
    std::cout << "Введите базовое слово: ";
    std::cin >> baseWord;

    // Получаем количество слов, которое нужно вывести
    int requestedCount;
    std::cout << "Сколько слов вывести? ";
    std::cin >> requestedCount;

    // Создаём вектор для слов, которые подходят под условие
    std::vector<std::string> foundWords;

    // Перебираем все слова из исходного текста
    for (int i = 0; i < words.size(); ++i)
    {
        // Проверяем, подходит ли текущее слово
        if (isSuitableWord(baseWord, words[i]))
        {
            // Считаем, что слово пока не является повтором
            bool isDuplicate = false;

            // Проверяем, есть ли такое слово среди уже найденных
            for (int j = 0; j < foundWords.size(); ++j)
            {
                // Сравниваем слова без учёта регистра
                if (sameIgnoreCase(foundWords[j], words[i]))
                {
                    isDuplicate = true;
                    break;
                }
            }

            // Если слово ещё не встречалось, добавляем его в результат
            if (!isDuplicate)
            {
                foundWords.push_back(words[i]);
            }
        }
    }

    sortByLength(foundWords);

    // Если найденных слов меньше, чем запросил пользователь,
    // выводим только количество найденных слов
    if (requestedCount > foundWords.size())
    {
       requestedCount = static_cast<int>(foundWords.size());
    }

    // Создаём файл для сохранения результата
    std::ofstream outputFile("task1_output.txt");

    std::cout << "\nРезультат:\n";

    // Выводим нужное количество слов в консоль и файл
    for (int i = 0; i < requestedCount; ++i)
    {
        std::cout << foundWords[i] << '\n';
        outputFile << foundWords[i] << '\n';
    }

    // Закрываем выходной файл
    outputFile.close();

    return 0;
}