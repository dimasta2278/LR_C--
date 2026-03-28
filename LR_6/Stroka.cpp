#include "Stroka.h"
#include <cstdlib>
#include <cstring>

// ---------- Вспомогательные функции ----------
int myStrlen(const char* s) {
    const char* p = s;
    while (*p) p++;
    return p - s;
}

void myStrcpy(char* dest, const char* src) {
    while ((*dest++ = *src++));
}

int myStrcmp(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

void myStrcat(char* dest, const char* src) {
    while (*dest) dest++;
    while ((*dest++ = *src++));
}

// ---------- Реализация методов класса Stroka ----------
void Stroka::freeMemory() {
    if (str) {
        free(str);
        str = nullptr;
    }
    length = 0;
}

void Stroka::copyFrom(const char* s) {
    length = myStrlen(s);
    str = (char*)malloc(length + 1);
    if (str) {
        myStrcpy(str, s);
    } else {
        str = nullptr;
        length = 0;
    }
}

Stroka::Stroka() {
    str = (char*)malloc(1);
    if (str) str[0] = '\0';
    length = 0;
}

Stroka::Stroka(const char* s) {
    copyFrom(s);
}

Stroka::Stroka(const Stroka& other) {
    copyFrom(other.str);
}

Stroka::~Stroka() {
    freeMemory();
}

int Stroka::getLength() const {
    return length;
}

void Stroka::vvod() {
    const int BUFFER_SIZE = 1024;
    char buffer[BUFFER_SIZE];
    cin.getline(buffer, BUFFER_SIZE);
    freeMemory();
    length = myStrlen(buffer);
    str = (char*)malloc(length + 1);
    if (str) {
        myStrcpy(str, buffer);
    } else {
        length = 0;
    }
}

void Stroka::vyvod() const {
    if (str) cout << str;
}

Stroka& Stroka::operator=(const Stroka& other) {
    if (this != &other) {
        freeMemory();
        copyFrom(other.str);
    }
    return *this;
}

Stroka Stroka::operator+(const Stroka& other) const {
    int newLen = length + other.length;
    char* buf = (char*)malloc(newLen + 1);
    if (buf) {
        myStrcpy(buf, str);
        myStrcat(buf, other.str);
        Stroka result(buf);
        free(buf);
        return result;
    } else {
        return Stroka();
    }
}

bool Stroka::operator==(const Stroka& other) const {
    return myStrcmp(str, other.str) == 0;
}