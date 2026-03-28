#include <cstdio>   // для FILE, fopen, fclose, getc, putc, fgets, etc.
#include <cstring>  // для strlen, strstr
#include <cctype>   // для isspace
#include <cstdlib>  // для system, exit
#include <iostream> // для ввода с клавиатуры (но можно и через scanf)
#include <windows.h> // для SetConsoleCP и SetConsoleOutputCP
using namespace std;

// Очистка буфера ввода (после scanf)
void clearInput() {
    while (getchar() != '\n');
}

// ------------------- Пункт 1 -------------------
void viewFile() {
    char name[100];
    printf("Введите имя файла для просмотра: ");
    scanf("%99s", name);
    clearInput();

    FILE* in = fopen(name, "r");
    if (in == NULL) {
        printf("Файл %s не открыт\n", name);
        return;
    }

    int ch;
    while ((ch = getc(in)) != EOF) {
        putchar(ch);
    }
    fclose(in);
    printf("\n--- Конец файла ---\n");
}

// ------------------- Пункт 2 -------------------
void countCharacters() {
    char name[100];
    printf("Введите имя файла: ");
    scanf("%99s", name);
    clearInput();

    FILE* in = fopen(name, "r");
    if (in == NULL) {
        printf("Файл %s не открыт\n", name);
        return;
    }

    int empty = 0, nonEmpty = 0;
    int ch;
    while ((ch = getc(in)) != EOF) {
        if (isspace(ch) || ch == '\0' || ch == '\t' || ch == '\n' || ch == '\r') {
            empty++;
        } else {
            nonEmpty++;
        }
    }
    fclose(in);
    printf("Пустых символов: %d\n", empty);
    printf("Непустых символов: %d\n", nonEmpty);
    printf("Всего символов: %d\n", empty + nonEmpty);
}

// ------------------- Пункт 3 -------------------
void searchSubstring() {
    char fileName[100], substr[100], outName[100];
    printf("Введите имя файла: ");
    scanf("%99s", fileName);
    printf("Введите подстроку для поиска: ");
    scanf("%99s", substr);
    printf("Введите имя файла для результатов: ");
    scanf("%99s", outName);
    clearInput();

    FILE* in = fopen(fileName, "r");
    if (in == NULL) {
        printf("Файл %s не открыт\n", fileName);
        return;
    }
    FILE* out = fopen(outName, "w");
    if (out == NULL) {
        printf("Не удалось создать файл %s\n", outName);
        fclose(in);
        return;
    }

    char line[1024];
    int lineNum = 0;
    while (fgets(line, sizeof(line), in) != NULL) {
        lineNum++;
        if (strstr(line, substr) != NULL) {
            fprintf(out, "Строка %d: %s", lineNum, line);
        }
    }
    fclose(in);
    fclose(out);
    printf("Поиск завершён. Результаты сохранены в %s\n", outName);
}

// ------------------- Пункт 4 -------------------
void processPageNumbers() {
    char inName[100], outName[100];
    printf("Введите имя входного файла: ");
    scanf("%99s", inName);
    printf("Введите имя выходного файла: ");
    scanf("%99s", outName);
    clearInput();

    FILE* in = fopen(inName, "r");
    if (in == NULL) {
        printf("Файл %s не открыт\n", inName);
        return;
    }
    FILE* out = fopen(outName, "w");
    if (out == NULL) {
        printf("Не удалось создать файл %s\n", outName);
        fclose(in);
        return;
    }

    char pageNum[100] = "";
    bool insidePage = false;
    char line[1024];

    while (fgets(line, sizeof(line), in) != NULL) {
        // Если встретили символ перехода на новую страницу
        if (strchr(line, '\f') != NULL) {
            // Завершаем текущую страницу: записываем номер в конец
            if (insidePage && pageNum[0] != '\0') {
                fprintf(out, "%s\n", pageNum);
            }
            insidePage = false;
            pageNum[0] = '\0';
            continue;
        }

        if (!insidePage) {
            // Ищем номер страницы (первую строку)
            char* p = line;
            while (*p && !isdigit(*p)) p++;
            char* start = p;
            while (*p && isdigit(*p)) p++;
            if (start != p) {
                int len = p - start;
                strncpy(pageNum, start, len);
                pageNum[len] = '\0';
                continue; // не записываем строку с номером
            } else {
                fputs(line, out);
            }
            insidePage = true;
        } else {
            // Убираем знак переноса (дефис в конце строки)
            char* last = line + strlen(line) - 1;
            if (*last == '\n') last--;
            if (*last == '-') *last = '\0';
            fputs(line, out);
        }
    }
    // После последней страницы
    if (insidePage && pageNum[0] != '\0') {
        fprintf(out, "%s\n", pageNum);
    }

    fclose(in);
    fclose(out);
    printf("Обработка завершена. Результат в файле %s\n", outName);
}

// ------------------- Пункт 5 -------------------
void encryptFile(const char* inName, const char* outName, const char* key) {
    FILE* in = fopen(inName, "rb");
    if (in == NULL) {
        printf("Не удалось открыть %s для чтения\n", inName);
        return;
    }
    FILE* out = fopen(outName, "wb");
    if (out == NULL) {
        printf("Не удалось создать %s\n", outName);
        fclose(in);
        return;
    }

    int keyLen = strlen(key);
    if (keyLen == 0) {
        int c;
        while ((c = getc(in)) != EOF) {
            putc(c, out);
        }
    } else {
        int keyIndex = 0;
        int c;
        while ((c = getc(in)) != EOF) {
            c = c ^ key[keyIndex];
            putc(c, out);
            keyIndex = (keyIndex + 1) % keyLen;
        }
    }

    fclose(in);
    fclose(out);
    printf("Файл %s обработан, результат в %s\n", inName, outName);
}

void encryptUser() {
    char inName[100], outName[100], key[100];
    printf("Введите имя входного файла: ");
    scanf("%99s", inName);
    printf("Введите имя выходного файла: ");
    scanf("%99s", outName);
    printf("Введите ключ (строка): ");
    scanf("%99s", key);
    clearInput();
    encryptFile(inName, outName, key);
}

// ------------------- Главная функция -------------------
int main(int argc, char* argv[]) {
    system("chcp 65001 > nul");  // Установить UTF-8 в консоль Windows
    setlocale(LC_ALL, "Russian");

    // Если есть аргументы командной строки, работаем как шифратор (пункт 6)
    if (argc == 4) {
        encryptFile(argv[1], argv[2], argv[3]);
        return 0;
    }

    int choice;
    do {
        printf("\n=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n");
        printf("1. Просмотр файла (п.1)\n");
        printf("2. Подсчёт пустых/непустых символов (п.2)\n");
        printf("3. Поиск подстроки (п.3)\n");
        printf("4. Обработка номеров страниц (п.4)\n");
        printf("5. Шифратор/дешифратор файла (п.5)\n");
        printf("6. Выход\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: viewFile(); break;
            case 2: countCharacters(); break;
            case 3: searchSubstring(); break;
            case 4: processPageNumbers(); break;
            case 5: encryptUser(); break;
            case 6: printf("Выход.\n"); break;
            default: printf("Неверный выбор!\n");
        }
    } while (choice != 6);

    return 0;
}
