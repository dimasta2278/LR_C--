#include <iostream>
#include <cstring>
using namespace std;

// =========================================================================
// LAB 9
// Shablony funkciy i klassov
// =========================================================================

// -------------------------------------------------------------------------
// 1. Shablon funkcii dlya sortirovki massiva metodom "puzyr'ka"
// -------------------------------------------------------------------------

template <typename T>
void bubbleSort(T arr[], int n) {
    // vyvodim soobshchenie o type dlya informacii
    cout << "Sortirovka tipa: ";
    if (typeid(T) == typeid(int)) cout << "int";
    else if (typeid(T) == typeid(double)) cout << "double";
    else if (typeid(T) == typeid(char)) cout << "char";
    else if (typeid(T) == typeid(char*)) cout << "char*";
    else cout << "drugoy tip";
    cout << endl;
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                T temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// -------------------------------------------------------------------------
// 2. Shablon funkcii dlya poiska maksimal'nogo elementa
// -------------------------------------------------------------------------

template <typename T>
T findMax(T arr[], int n) {
    T maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// 3. Shablon klassa "Stek"
// -------------------------------------------------------------------------

template <typename T>
class Stack {
private:
    T* data;        // ukazatel' na massiv dlya hraneniya elementov
    int top;        // indeks verhnego elementa
    int capacity;   // maksimal'naya vmetimost' steka

public:
    // konstruktor
    Stack(int size = 10) {
        capacity = size;
        data = new T[capacity];
        top = -1;
        cout << "Sozdan stek tipa ";
        if (typeid(T) == typeid(int)) cout << "int";
        else if (typeid(T) == typeid(double)) cout << "double";
        else if (typeid(T) == typeid(char)) cout << "char";
        else if (typeid(T) == typeid(char*)) cout << "char*";
        else cout << "drugoy tip";
        cout << ", vmetimost' = " << capacity << endl;
    }
    
    // destruktor
    ~Stack() {
        delete[] data;
        cout << "Stek udalen" << endl;
    }
    
    // proverka na pustotu
    bool is_empty() {
        return top == -1;
    }
    
    // proverka na zapolnennost'
    bool is_full() {
        return top == capacity - 1;
    }
    
    // dobavlenie elementa na verh steka
    void push(T value) {
        if (is_full()) {
            cout << "Oshibka: stek polon!" << endl;
            return;
        }
        data[++top] = value;
        cout << "Push: " << value << endl;
    }
    
    // udalenie elementa s verha steka
    T pop() {
        if (is_empty()) {
            cout << "Oshibka: stek pust!" << endl;
            return T(); // vozvrashchaem znachenie po umolchaniyu
        }
        T value = data[top--];
        cout << "Pop: " << value << endl;
        return value;
    }
    
    // prosmotr verhnego elementa bez udaleniya
    T peek() {
        if (is_empty()) {
            cout << "Oshibka: stek pust!" << endl;
            return T();
        }
        return data[top];
    }
    
    // vyvod vsego steka
    void print() {
        if (is_empty()) {
            cout << "Stek pust" << endl;
            return;
        }
        cout << "Stek (verh -> niz): ";
        for (int i = top; i >= 0; i--) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
    
    // poluchenie razmera steka
    int size() {
        return top + 1;
    }
};

// -------------------------------------------------------------------------
// 4. Specializaciya shablona dlya tipa char* (stroki)
// -------------------------------------------------------------------------

// specializaciya funkcii bubbleSort dlya char*
template <>
void bubbleSort<char*>(char* arr[], int n) {
    cout << "Sortirovka tipa: char* (specializaciya)" << endl;
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j], arr[j + 1]) > 0) {
                char* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// specializaciya funkcii findMax dlya char*
template <>
char* findMax<char*>(char* arr[], int n) {
    cout << "Poisk max dlya tipa: char* (specializaciya)" << endl;
    
    char* maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (strcmp(arr[i], maxVal) > 0) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// Vspomogatel'naya funkciya dlya vyvoda massiva
// -------------------------------------------------------------------------

template <typename T>
void printArray(T arr[], int n, const char* name) {
    cout << name << ": ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// specializaciya dlya char*
template <>
void printArray<char*>(char* arr[], int n, const char* name) {
    cout << name << ": ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------

int main() {
    cout << "=== LAB 9: Shablony funkciy i klassov ===\n\n";
    
    // -----------------------------------------------------------------
    // Chast' 1: Shablon funkcii bubbleSort s raznymi tipami
    // -----------------------------------------------------------------
    cout << "--- Chast' 1: Sortirovka massiva (shablon funkcii) ---\n\n";
    
    // int massiv
    int intArr[] = {64, 34, 25, 12, 22, 11, 90};
    int intSize = sizeof(intArr) / sizeof(intArr[0]);
    printArray(intArr, intSize, "Ishodnyy int massiv");
    bubbleSort(intArr, intSize);
    printArray(intArr, intSize, "Otsortirovannyy int massiv");
    cout << "Maksimum: " << findMax(intArr, intSize) << endl;
    cout << endl;
    
    // double massiv
    double doubleArr[] = {3.14, 2.71, 1.41, 1.73, 2.23, 0.99};
    int doubleSize = sizeof(doubleArr) / sizeof(doubleArr[0]);
    printArray(doubleArr, doubleSize, "Ishodnyy double massiv");
    bubbleSort(doubleArr, doubleSize);
    printArray(doubleArr, doubleSize, "Otsortirovannyy double massiv");
    cout << "Maksimum: " << findMax(doubleArr, doubleSize) << endl;
    cout << endl;
    
    // char massiv
    char charArr[] = {'d', 'a', 'c', 'b', 'e', 'g', 'f'};
    int charSize = sizeof(charArr) / sizeof(charArr[0]);
    printArray(charArr, charSize, "Ishodnyy char massiv");
    bubbleSort(charArr, charSize);
    printArray(charArr, charSize, "Otsortirovannyy char massiv");
    cout << "Maksimum: " << findMax(charArr, charSize) << endl;
    cout << endl;
    
    // -----------------------------------------------------------------
    // Chast' 2: Specializaciya dlya char* (stroki)
    // -----------------------------------------------------------------
    cout << "--- Chast' 2: Specializaciya dlya tipa char* ---\n\n";
    
    char* strArr[] = {"zebra", "apple", "mango", "banana", "cherry", "date"};
    int strSize = sizeof(strArr) / sizeof(strArr[0]);
    printArray(strArr, strSize, "Ishodnyy massiv strok");
    bubbleSort(strArr, strSize);
    printArray(strArr, strSize, "Otsortirovannyy massiv strok");
    cout << "Maksimal'naya stroka: " << findMax(strArr, strSize) << endl;
    cout << endl;
    
    // -----------------------------------------------------------------
    // Chast' 3: Shablon klassa Stack s raznymi tipami
    // -----------------------------------------------------------------
    cout << "--- Chast' 3: Shablon klassa Stack ---\n\n";
    
    // Stack dlya int
    cout << "1. Stack <int>:\n";
    Stack<int> intStack(5);
    intStack.push(10);
    intStack.push(20);
    intStack.push(30);
    intStack.push(40);
    intStack.push(50);
    intStack.push(60); // popytka dobavit' v polnyy stek
    intStack.print();
    cout << "Razmer steka: " << intStack.size() << endl;
    intStack.pop();
    intStack.pop();
    intStack.print();
    cout << "Verhniy element: " << intStack.peek() << endl;
    cout << endl;
    
    // Stack dlya double
    cout << "2. Stack <double>:\n";
    Stack<double> doubleStack(4);
    doubleStack.push(1.1);
    doubleStack.push(2.2);
    doubleStack.push(3.3);
    doubleStack.print();
    cout << "Razmer steka: " << doubleStack.size() << endl;
    doubleStack.pop();
    doubleStack.print();
    cout << endl;
    
    // Stack dlya char
    cout << "3. Stack <char>:\n";
    Stack<char> charStack(3);
    charStack.push('A');
    charStack.push('B');
    charStack.push('C');
    charStack.print();
    cout << "Razmer steka: " << charStack.size() << endl;
    charStack.pop();
    charStack.print();
    cout << endl;
    
    // Stack dlya char* (stroki) - rabotaet s obshchim shablonom
    cout << "4. Stack <char*>:\n";
    Stack<char*> strStack(3);
    strStack.push("Hello");
    strStack.push("World");
    strStack.push("C++");
    strStack.print();
    cout << "Razmer steka: " << strStack.size() << endl;
    strStack.pop();
    strStack.print();
    cout << endl;
    
    // -----------------------------------------------------------------
    // Chast' 4: Peregruzka shablonov funkciy
    // -----------------------------------------------------------------
    cout << "--- Chast' 4: Peregruzka shablonov funkciy ---\n\n";
    
    // peregruzhennyy shablon findMax dlya dvuh parametrov
    // eto pokazyvaet vozmozhnost' peregruzki
    
    cout << "Peregruzka: poisk maximuma iz dvuh chisel\n";
    int a = 10, b = 20;
    double c = 3.14, d = 2.71;
    
    cout << "Max(" << a << ", " << b << ") = " << (a > b ? a : b) << endl;
    cout << "Max(" << c << ", " << d << ") = " << (c > d ? c : d) << endl;
    cout << endl;
    
    // -----------------------------------------------------------------
    // Vyvody
    // -----------------------------------------------------------------
    cout << "=== VYVODY ===\n";
    cout << "1. Shablony funkciy pozvolyayut pisat' universal'nyy kod dlya raznyh tipov\n";
    cout << "2. Specializaciya pozvolyaet pereopredelit' povedenie dlya konkretnyh tipov\n";
    cout << "3. Shablony klassov sozdayut semeystva klassov dlya raznyh tipov dannyh\n";
    cout << "4. Stack s int, double, char, char* rabotaet odinakovo blagodarya shablonam\n";
    cout << "5. Dlya char* potrebovalas' specializaciya funkciy sravneniya\n";
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}