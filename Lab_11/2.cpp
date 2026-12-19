#include <iostream>
#include <fstream>
#include <string>
#include <vector>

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

// Проверяет, является ли символ английской гласной
bool isVowel(char symbol)
{
    symbol = toLowerEnglish(symbol);

    return symbol == 'a' || symbol == 'e' ||
           symbol == 'i' || symbol == 'o' ||
           symbol == 'u';
}

// Разделяет текст на отдельные слова
void extractWords(std::string text, std::vector<std::string>& words)
{
    std::string currentWord = "";

    for (int i = 0; i < text.length(); i++)
    {
        if (isEnglishLetter(text[i]))
        {
            currentWord += text[i];
        }
        else if ((text[i] == '\'' || text[i] == '-') &&
                 !currentWord.empty() &&
                 i + 1 < text.length() &&
                 isEnglishLetter(text[i + 1]))
        {
            currentWord += text[i];
        }
        else if (!currentWord.empty())
        {
            words.push_back(currentWord);
            currentWord = "";
        }
    }

    // Сохраняем последнее слово
    if (!currentWord.empty())
    {
        words.push_back(currentWord);
    }
}

// Обрабатывает слово: удаляет гласные и удваивает остальные символы
// Обрабатывает слово: удаляет гласные и удваивает согласные
std::string processWord(std::string word)
{
    std::string result = "";

    for (int i = 0; i < word.length(); i++)
    {
        if (isEnglishLetter(word[i]))
        {
            if (!isVowel(word[i]))
            {
                result += word[i];
                result += word[i];
            }
        }
        else if (word[i] == '\'' || word[i] == '-')
        {
            result += word[i];
        }
    }

    return result;
}

// Сравнивает два слова без учёта регистра
// Возвращает true, если первое слово должно стоять раньше
// при обратной алфавитной сортировке
bool compareIgnoreCase(std::string first, std::string second)
{
    int length = first.length();

    if (second.length() < length)
    {
        length = second.length();
    }

    for (int i = 0; i < length; i++)
    {
        char firstLetter = toLowerEnglish(first[i]);
        char secondLetter = toLowerEnglish(second[i]);

        if (firstLetter != secondLetter)
        {
            return firstLetter > secondLetter;
        }
    }

    return first.length() > second.length();
}

int main()
{
    // Открываем файл с исходным текстом
    std::ifstream inputFile("text2.txt");

    std::string text = "";
    std::string line;

    // Считываем файл построчно
    while (std::getline(inputFile, line))
    {
        text += line;
        text += " ";
    }

    // Закрываем входной файл
    inputFile.close();

    // Создаём вектор для хранения исходных слов
    std::vector<std::string> words;

    // Разделяем исходный текст на отдельные слова
    extractWords(text, words);

    // Создаём два вектора для хранения результатов
    std::vector<std::string> sortedWords;
    std::vector<std::string> changedWords;

    // Обрабатываем каждое найденное слово
    for (int i = 0; i < words.size(); i++)
    {
        int vowelCount = 0;

        // Считаем количество гласных в слове
        for (int j = 0; j < words[i].length(); j++)
        {
            if (isVowel(words[i][j]))
            {
                vowelCount++;
            }
        }

        // Если гласных не менее трёх,
        // сохраняем слово без изменений
        if (vowelCount >= 3)
        {
            sortedWords.push_back(words[i]);
        }
        // Иначе удаляем гласные и удваиваем остальные символы
        else
        {
            std::string result = processWord(words[i]);

            if (result != "")
            {
                changedWords.push_back(result);
            }
        }
    }

    // Сортируем слова с тремя и более гласными
    // в обратном алфавитном порядке
    for (int i = 0; i < sortedWords.size() - 1; i++)
    {
        for (int j = i + 1; j < sortedWords.size(); j++)
        {
            if (!compareIgnoreCase(sortedWords[i], sortedWords[j]))
            {
                std::string temp = sortedWords[i];
                sortedWords[i] = sortedWords[j];
                sortedWords[j] = temp;
            }
        }
    }

    // Выводим отсортированные слова с тремя и более гласными
    for (int i = 0; i < sortedWords.size(); i++)
    {
        std::cout << sortedWords[i] << std::endl;
    }

    // Выводим остальные обработанные слова без сортировки
    for (int i = 0; i < changedWords.size(); i++)
    {
        std::cout << changedWords[i] << std::endl;
    }

    return 0;
}