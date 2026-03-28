#include <iostream>
#include "Stroka.h"
#include <windows.h>  

using namespace std;

int main() {
    SetConsoleCP(65001);      // UTF-8 кодировка ввода
    SetConsoleOutputCP(65001); // UTF-8 кодировка вывода
    setlocale(LC_ALL, "Russian");

    cout << "=== Демонстрация работы класса Stroka ===\n\n";

    Stroka s1;
    cout << "s1 (пустая строка): ";
    s1.vyvod();
    cout << ", длина = " << s1.getLength() << endl;

    Stroka s2("Привет");
    cout << "s2: ";
    s2.vyvod();
    cout << ", длина = " << s2.getLength() << endl;

    Stroka s3(s2);
    cout << "s3 (копия s2): ";
    s3.vyvod();
    cout << endl;

    Stroka s4;
    s4 = s2;
    cout << "s4 (присвоили s2): ";
    s4.vyvod();
    cout << endl;

    Stroka s5(" мир!");
    Stroka s6 = s2 + s5;
    cout << "s2 + s5: ";
    s6.vyvod();
    cout << endl;

    if (s2 == s3) {
        cout << "s2 и s3 равны" << endl;
    } else {
        cout << "s2 и s3 не равны" << endl;
    }

    Stroka s7("Привет");
    if (s2 == s7) {
        cout << "s2 и s7 равны" << endl;
    } else {
        cout << "s2 и s7 не равны" << endl;
    }

    cout << "\nВведите новую строку: ";
    s1.vvod();
    cout << "Вы ввели: ";
    s1.vyvod();
    cout << ", длина = " << s1.getLength() << endl;

    return 0;
}