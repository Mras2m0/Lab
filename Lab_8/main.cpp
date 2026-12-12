#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    short x;
    std::cout << "Введите число short: ";
    std::cin >> x;

    unsigned char* p = (unsigned char*)(&x);

    std::cout << "Байт 0 (младший): " 
              << (int)*(p + 0) << '\n';
              
    std::cout << "Байт 1 (старший): " 
              << (int)*(p + 1) << '\n';

    return 0;
}