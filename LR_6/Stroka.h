#ifndef STROKA_H
#define STROKA_H

#include <iostream>
using namespace std;

class Stroka {
private:
    char* str;          // указатель на динамическую строку
    int length;         // длина строки (без учёта завершающего нуля)

    // Вспомогательные методы
    void copyFrom(const char* s);
    void freeMemory();

public:
    // Конструкторы
    Stroka();
    Stroka(const char* s);
    Stroka(const Stroka& other);

    // Деструктор
    ~Stroka();

    // Методы
    int getLength() const;
    void vvod();
    void vyvod() const;

    // Перегрузка операторов
    Stroka& operator=(const Stroka& other);
    Stroka operator+(const Stroka& other) const;
    bool operator==(const Stroka& other) const;
};

#endif