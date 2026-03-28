#include <iostream>
#include <iomanip>
using namespace std;

// =========================================================================
// LAB 1
// Pervaya programma, ukazateli, peredacha parametrov v funkciyu
// =========================================================================

// -------------------------------------------------------------------------
// Chast' 1: Funkciya vozvedeniya v stepen'
// -------------------------------------------------------------------------

// Funkciya vozvedeniya v stepen' (celye chisla)
int power(int x, int n) {
    int result = 1;
    for (int i = 0; i < n; i++) {
        result = result * x;   // posledovatel'no umnozhaem x n raz
    }
    return result;
}

// -------------------------------------------------------------------------
// Chast' 2: Funkcii obmena znacheniy
// -------------------------------------------------------------------------

// 1) Peredacha po znacheniyu – kopii, obmena ne proiskhodit
void obmen1(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
    // vnutri funkcii peremennye pomenyalis', no originaly ne zatronuty
}

// 2) Peredacha po ukazatelyu – menyaem znacheniya po adresam
void obmen2(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// 3) Peredacha po ssylke – udobnaya forma, menyaem originaly
void obmen3(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}

// -------------------------------------------------------------------------
// Vspomogatel'naya funkciya dlya vyvoda ukazateley
// -------------------------------------------------------------------------

template <typename T>
void printPtrInfo(const char* name, T* ptr, T value) {
    cout << name << " = " << setw(10) << (void*)ptr;
    cout << ", *" << name << " = " << setw(6) << value;
    cout << ", &" << name << " = " << setw(10) << (void*)&ptr << endl;
}

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------

int main() {
    cout << "=== LAB 1 ===\n\n";
    
    // -----------------------------------------------------------------
    // Chast' 1: Vozvedenie v stepen'
    // -----------------------------------------------------------------
    cout << "--- Chast' 1: Vozvedenie v stepen' ---\n\n";
    
    // Stepeni dvoiki
    cout << "Stepeni chisla 2:\n";
    for (int i = 0; i < 10; i++) {
        int k = power(2, i);
        cout << "2^" << i << " = " << k << endl;
    }
    
    // Stepeni lyubogo osnovaniya
    int base, exp;
    cout << "\nVvedite osnovanie i stepen': ";
    cin >> base >> exp;
    cout << base << "^" << exp << " = " << power(base, exp) << endl;
    
    // -----------------------------------------------------------------
    // Chast' 2: Operacii s ukazatelyami
    // -----------------------------------------------------------------
    cout << "\n--- Chast' 2: Operacii s ukazatelyami ---\n\n";
    
    // 2.1. Rabota s massivom int
    cout << "2.1. Celochislennyy massiv:\n";
    int mas_int[] = {100, 200, 300};
    int* ptr1 = mas_int;        // ukazatel' na pervyy element
    int* ptr2 = &mas_int[2];    // ukazatel' na tretiy element
    
    cout << "ptr1 = " << ptr1 << ", *ptr1 = " << *ptr1 << ", &ptr1 = " << &ptr1 << endl;
    ptr1++;                     // sdvig na odin int (4 bayta)
    cout << "Posle ptr1++: ptr1 = " << ptr1 << ", *ptr1 = " << *ptr1 << endl;
    cout << "ptr2 = " << ptr2 << ", *ptr2 = " << *ptr2 << endl;
    ++ptr2;                     // sdvig na odin int
    cout << "Posle ++ptr2: ptr2 = " << ptr2 << ", *ptr2 = " << *ptr2 << endl;
    cout << "ptr2 - ptr1 = " << (ptr2 - ptr1) << " elementov" << endl;
    cout << endl;
    
    // 2.2. Rabota s massivom double
    cout << "2.2. Veshchestvennyy massiv (double):\n";
    double mas_dbl[] = {1.1, 2.2, 3.3};
    double* dptr1 = mas_dbl;
    double* dptr2 = &mas_dbl[2];
    
    cout << "dptr1 = " << dptr1 << ", *dptr1 = " << *dptr1 << endl;
    dptr1++;
    cout << "Posle dptr1++: dptr1 = " << dptr1 << ", *dptr1 = " << *dptr1 << endl;
    cout << "dptr2 = " << dptr2 << ", *dptr2 = " << *dptr2 << endl;
    ++dptr2;
    cout << "Posle ++dptr2: dptr2 = " << dptr2 << ", *dptr2 = " << *dptr2 << endl;
    cout << "Raznost' ukazateley: " << (dptr2 - dptr1) << " elementov" << endl;
    cout << endl;
    
    // 2.3. Rabota s massivom char
    cout << "2.3. Simvol'nyy massiv (char):\n";
    char mas_char[] = {'A', 'B', 'C'};
    char* cptr1 = mas_char;
    char* cptr2 = &mas_char[2];
    
    cout << "cptr1 = " << (void*)cptr1 << ", *cptr1 = " << *cptr1 << endl;
    cptr1++;
    cout << "Posle cptr1++: cptr1 = " << (void*)cptr1 << ", *cptr1 = " << *cptr1 << endl;
    cout << "cptr2 = " << (void*)cptr2 << ", *cptr2 = " << *cptr2 << endl;
    ++cptr2;
    cout << "Posle ++cptr2: cptr2 = " << (void*)cptr2 << ", *cptr2 = " << *cptr2 << endl;
    cout << "Raznost' ukazateley: " << (cptr2 - cptr1) << " elementov" << endl;
    
    // -----------------------------------------------------------------
    // Chast' 3: Obmen znacheniy tremya sposobami
    // -----------------------------------------------------------------
    cout << "\n--- Chast' 3: Obmen znacheniy ---\n\n";
    
    int a = 2, b = 5;
    
    cout << "Do obmena: a = " << a << ", b = " << b << endl;
    
    // Popytka obmena po znacheniyu
    obmen1(a, b);
    cout << "Posle obmen1 (po znacheniyu): a = " << a << ", b = " << b;
    cout << " (bez izmeneniy)" << endl;
    
    // Obmen po ukazatelyu
    obmen2(&a, &b);
    cout << "Posle obmen2 (po ukazatelyu): a = " << a << ", b = " << b << endl;
    
    // Obmen po ssylke
    obmen3(a, b);
    cout << "Posle obmen3 (po ssylke): a = " << a << ", b = " << b << endl;
    
    // -----------------------------------------------------------------
    // Vyvody
    // -----------------------------------------------------------------
    cout << "\n=== VYVODY ===\n";
    cout << "1. Funkciya power() vozvodit chislo v stepen' cherez cikl\n";
    cout << "2. Aritmetika ukazateley uchityvaet razmer tipa dannyh\n";
    cout << "3. Peredacha po znacheniyu ne menyaet original'nye peremennye\n";
    cout << "4. Peredacha po ukazatelyu i po ssylke pozvolyayut izmenyat' originaly\n";
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}