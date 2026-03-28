#include <iostream>
#include <cstring>   // для стандартных функций работы со строками
#include <cstdlib>   // для malloc, calloc, free
using namespace std;

// ============================================================
// ЧАСТЬ 1. ИСПОЛЬЗОВАНИЕ БИБЛИОТЕЧНЫХ ФУНКЦИЙ
// ============================================================
void demonstrateLibraryFunctions() {
    cout << "\n--- ЧАСТЬ 1: Библиотечные функции ---\n";

    char str1[20] = "Hello";
    char str2[20] = "World";
    char buffer[40];

    // strlen - определение длины
    cout << "strlen(\"" << str1 << "\") = " << strlen(str1) << endl;
    cout << "strlen(\"" << str2 << "\") = " << strlen(str2) << endl;

    // strcpy - копирование
    strcpy(buffer, str1);
    cout << "strcpy(buffer, str1): buffer = \"" << buffer << "\"" << endl;

    // strcat - конкатенация
    strcat(buffer, " ");
    strcat(buffer, str2);
    cout << "strcat(buffer, \" \", str2): buffer = \"" << buffer << "\"" << endl;

    // strcmp - сравнение
    int cmp = strcmp(str1, str2);
    cout << "strcmp(str1, str2) = " << cmp << " (0 - равны, <0 - str1<str2, >0 - str1>str2)" << endl;
}

// ============================================================
// ЧАСТЬ 2. СОБСТВЕННЫЕ ФУНКЦИИ РАБОТЫ СО СТРОКАМИ
// ============================================================

// 2.1. Три варианта определения длины строки
// Вариант 1: через счётчик
int myStrlen1(const char* s) {
    int len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

// Вариант 2: через указатель
int myStrlen2(const char* s) {
    const char* p = s;
    while (*p != '\0')
        p++;
    return p - s;
}

// Вариант 3: рекурсивный (для разнообразия)
int myStrlen3(const char* s) {
    if (*s == '\0')
        return 0;
    return 1 + myStrlen3(s + 1);
}

// 2.2. Копирование строки
void myStrcpy(char* dest, const char* src) {
    while ((*dest++ = *src++) != '\0')
        ; // тело пустое, всё делается в условии
}

// 2.3. Сравнение строк (возвращает 0, если равны, иначе разницу символов)
int myStrcmp(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

// 2.4. Конкатенация (присоединение src в конец dest)
void myStrcat(char* dest, const char* src) {
    // идём в конец dest
    while (*dest != '\0')
        dest++;
    // копируем src
    while ((*dest++ = *src++) != '\0')
        ;
}

// Демонстрация работы собственных функций
void demonstrateCustomFunctions() {
    cout << "\n--- ЧАСТЬ 2: Собственные функции ---\n";

    char s[] = "TestString";
    cout << "Исходная строка: \"" << s << "\"" << endl;
    cout << "myStrlen1 = " << myStrlen1(s) << endl;
    cout << "myStrlen2 = " << myStrlen2(s) << endl;
    cout << "myStrlen3 = " << myStrlen3(s) << endl;

    char dest[50] = "Hello";
    char src[] = " World!";
    cout << "\nДо копирования: dest = \"" << dest << "\"" << endl;
    myStrcpy(dest, src);
    cout << "После myStrcpy(dest, src): dest = \"" << dest << "\"" << endl;

    char cmp1[] = "abc", cmp2[] = "abd";
    cout << "\nСравнение \"" << cmp1 << "\" и \"" << cmp2 << "\": ";
    int res = myStrcmp(cmp1, cmp2);
    if (res == 0) cout << "строки равны";
    else if (res < 0) cout << "первая меньше второй";
    else cout << "первая больше второй";
    cout << " (разница = " << res << ")" << endl;

    char cat[100] = "Hello";
    char toAdd[] = " world";
    myStrcat(cat, toAdd);
    cout << "\nКонкатенация: \"" << cat << "\"" << endl;
}

// ============================================================
// ЧАСТЬ 3. ДИНАМИЧЕСКАЯ ПАМЯТЬ (malloc, calloc, free)
// ============================================================
void demonstrateDynamicMemory() {
    cout << "\n--- ЧАСТЬ 3: Динамическая память ---\n";

    // Использование malloc
    char* str1 = (char*)malloc(100 * sizeof(char));
    if (str1 == nullptr) {
        cout << "Ошибка выделения памяти!" << endl;
        return;
    }
    strcpy(str1, "Строка, созданная через malloc");
    cout << "malloc: " << str1 << endl;
    free(str1);

    // Использование calloc (обнуляет память)
    char* str2 = (char*)calloc(100, sizeof(char));
    if (str2 == nullptr) {
        cout << "Ошибка выделения памяти!" << endl;
        return;
    }
    // память уже обнулена, можно копировать
    strcpy(str2, "Строка через calloc");
    cout << "calloc: " << str2 << endl;
    free(str2);

    cout << "Сходство: обе функции выделяют память в куче, возвращают указатель.\n";
    cout << "Различие: calloc обнуляет выделенную область, malloc этого не делает.\n";
}

// ============================================================
// ЧАСТЬ 4. МАССИВ СТРОК И ПРИМЕНЕНИЕ ФУНКЦИЙ
// ============================================================
void demonstrateArrayOfStrings() {
    cout << "\n--- ЧАСТЬ 4: Массив строк ---\n";

    // Создаём массив из 4 строк (указателей на char)
    const int STR_COUNT = 4;
    char* strings[STR_COUNT];

    // Выделяем память под каждую строку и инициализируем
    strings[0] = (char*)malloc(20);
    strings[1] = (char*)malloc(20);
    strings[2] = (char*)malloc(20);
    strings[3] = (char*)malloc(20);

    if (!strings[0] || !strings[1] || !strings[2] || !strings[3]) {
        cout << "Ошибка выделения памяти!" << endl;
        return;
    }

    strcpy(strings[0], "Hello");
    strcpy(strings[1], "world");
    strcpy(strings[2], "this");
    strcpy(strings[3], "array");

    cout << "Исходный массив строк:\n";
    for (int i = 0; i < STR_COUNT; i++) {
        cout << "strings[" << i << "] = \"" << strings[i] << "\"" << endl;
    }

    // Применяем собственные функции к каждой строке
    cout << "\nДлины строк (myStrlen2):\n";
    for (int i = 0; i < STR_COUNT; i++) {
        cout << "\"" << strings[i] << "\" -> " << myStrlen2(strings[i]) << endl;
    }

    // Копируем строку 0 в новую и выводим
    char* copyStr = (char*)malloc(20);
    myStrcpy(copyStr, strings[0]);
    cout << "\nКопия strings[0]: \"" << copyStr << "\"" << endl;
    free(copyStr);

    // Сравниваем строки
    cout << "\nСравнение strings[0] и strings[1]: ";
    int cmp = myStrcmp(strings[0], strings[1]);
    if (cmp == 0) cout << "равны";
    else if (cmp < 0) cout << strings[0] << " < " << strings[1];
    else cout << strings[0] << " > " << strings[1];
    cout << endl;

    // Освобождаем память
    for (int i = 0; i < STR_COUNT; i++) {
        free(strings[i]);
    }
}

// ============================================================
// ГЛАВНАЯ ФУНКЦИЯ
// ============================================================
int main() {
    system("chcp 65001 > nul");  // Установить UTF-8 в консоль Windows
    setlocale(LC_ALL, "Russian"); // для корректного вывода кириллицы

    demonstrateLibraryFunctions();
    demonstrateCustomFunctions();
    demonstrateDynamicMemory();
    demonstrateArrayOfStrings();

    cout << "\n--- Все задания выполнены ---\n";
    return 0;
}