#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cctype>
using namespace std;

// =========================================================================
// LAB 4
// Obrabotka strokovyh dannyh
// =========================================================================

// -------------------------------------------------------------------------
// Chast' 1: Ispol'zovanie bibliotechnyh funkciy
// -------------------------------------------------------------------------
void demonstrateLibraryFunctions() {
    cout << "\n--- Chast' 1: Bibliotechnye funkcii ---\n\n";
    
    char str1[20] = "Hello";
    char str2[20] = "World";
    char buffer[40];
    
    // strlen - opredelenie dliny
    cout << "strlen(\"" << str1 << "\") = " << strlen(str1) << endl;
    cout << "strlen(\"" << str2 << "\") = " << strlen(str2) << endl;
    
    // strcpy - kopirovanie
    strcpy(buffer, str1);
    cout << "strcpy(buffer, str1): buffer = \"" << buffer << "\"" << endl;
    
    // strcat - konkatemnaciya
    strcat(buffer, " ");
    strcat(buffer, str2);
    cout << "strcat(buffer, \" \", str2): buffer = \"" << buffer << "\"" << endl;
    
    // strcmp - sravnenie
    int cmp = strcmp(str1, str2);
    cout << "strcmp(str1, str2) = " << cmp;
    cout << " (0 - ravny, <0 - str1<str2, >0 - str1>str2)" << endl;
}

// -------------------------------------------------------------------------
// Chast' 2: Sobstvennye funkcii raboty so strokami
// -------------------------------------------------------------------------

// 2.1. Tri varianta opredeleniya dliny stroki

// Variant 1: cherez schetchik
int myStrlen1(const char* s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// Variant 2: cherez ukazatel'
int myStrlen2(const char* s) {
    const char* p = s;
    while (*p != '\0') {
        p++;
    }
    return p - s;
}

// Variant 3: rekurсивный
int myStrlen3(const char* s) {
    if (*s == '\0') return 0;
    return 1 + myStrlen3(s + 1);
}

// 2.2. Kopirovanie stroki
void myStrcpy(char* dest, const char* src) {
    while ((*dest++ = *src++) != '\0') {
        // telo pustoe, vse delaetsya v uslovii
    }
}

// 2.3. Sravnenie strok
int myStrcmp(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

// 2.4. Konkatenaciya (prisoedinenie src v konec dest)
void myStrcat(char* dest, const char* src) {
    // idem v konec dest
    while (*dest != '\0') {
        dest++;
    }
    // kopiruem src
    while ((*dest++ = *src++) != '\0') {
        // telo pustoe
    }
}

// Demonstratsiya sobstvennyh funkciy
void demonstrateCustomFunctions() {
    cout << "\n--- Chast' 2: Sobstvennye funkcii ---\n\n";
    
    char s[] = "TestString";
    cout << "Ishodnaya stroka: \"" << s << "\"" << endl;
    cout << "myStrlen1 = " << myStrlen1(s) << endl;
    cout << "myStrlen2 = " << myStrlen2(s) << endl;
    cout << "myStrlen3 = " << myStrlen3(s) << endl;
    
    char dest[50] = "Hello";
    char src[] = " World!";
    cout << "\nDo kopirovaniya: dest = \"" << dest << "\"" << endl;
    myStrcpy(dest, src);
    cout << "Posle myStrcpy(dest, src): dest = \"" << dest << "\"" << endl;
    
    char cmp1[] = "abc", cmp2[] = "abd";
    cout << "\nSravnenie \"" << cmp1 << "\" i \"" << cmp2 << "\": ";
    int res = myStrcmp(cmp1, cmp2);
    if (res == 0) cout << "stroki ravny";
    else if (res < 0) cout << "pervaya men'she vtoroy";
    else cout << "pervaya bol'she vtoroy";
    cout << " (raznica = " << res << ")" << endl;
    
    char cat[100] = "Hello";
    char toAdd[] = " world";
    myStrcat(cat, toAdd);
    cout << "\nKonkatenaciya: \"" << cat << "\"" << endl;
}

// -------------------------------------------------------------------------
// Chast' 3: Dinamicheskaya pamyat' (malloc, calloc, free)
// -------------------------------------------------------------------------
void demonstrateDynamicMemory() {
    cout << "\n--- Chast' 3: Dinamicheskaya pamyat' ---\n\n";
    
    // Ispol'zovanie malloc
    char* str1 = (char*)malloc(100 * sizeof(char));
    if (str1 == nullptr) {
        cout << "Oshibka vydeleniya pamyati!" << endl;
        return;
    }
    strcpy(str1, "Stroka, sozdannaya cherez malloc");
    cout << "malloc: " << str1 << endl;
    free(str1);
    
    // Ispol'zovanie calloc (obnulyaet pamyat')
    char* str2 = (char*)calloc(100, sizeof(char));
    if (str2 == nullptr) {
        cout << "Oshibka vydeleniya pamyati!" << endl;
        return;
    }
    strcpy(str2, "Stroka cherez calloc");
    cout << "calloc: " << str2 << endl;
    free(str2);
    
    cout << "\nShodstvo: obe funkcii vydelyayut pamyat' v kuche, vozvraschayut ukazatel'.\n";
    cout << "Razlichie: calloc obnulyaet vydelennuyu oblast', malloc etogo ne delaet.\n";
}

// -------------------------------------------------------------------------
// Chast' 4: Massiv strok i primenenie funkciy
// -------------------------------------------------------------------------
void demonstrateArrayOfStrings() {
    cout << "\n--- Chast' 4: Massiv strok ---\n\n";
    
    const int STR_COUNT = 4;
    char* strings[STR_COUNT];
    
    // Vydelyaem pamyat' pod kazhduyu stroku
    for (int i = 0; i < STR_COUNT; i++) {
        strings[i] = (char*)malloc(50);
        if (strings[i] == nullptr) {
            cout << "Oshibka vydeleniya pamyati!" << endl;
            return;
        }
    }
    
    // Inicializaciya strok
    myStrcpy(strings[0], "Hello");
    myStrcpy(strings[1], "world");
    myStrcpy(strings[2], "this");
    myStrcpy(strings[3], "array");
    
    cout << "Ishodnyy massiv strok:\n";
    for (int i = 0; i < STR_COUNT; i++) {
        cout << "  strings[" << i << "] = \"" << strings[i] << "\"" << endl;
    }
    
    // Primenyaem sobstvennye funkcii
    cout << "\nDliny strok (myStrlen2):\n";
    for (int i = 0; i < STR_COUNT; i++) {
        cout << "  \"" << strings[i] << "\" -> " << myStrlen2(strings[i]) << endl;
    }
    
    // Kopiruem stroku 0 v novuyu
    char* copyStr = (char*)malloc(50);
    myStrcpy(copyStr, strings[0]);
    cout << "\nKopiya strings[0]: \"" << copyStr << "\"" << endl;
    free(copyStr);
    
    // Sravnivaem stroki
    cout << "\nSravnenie strings[0] i strings[1]: ";
    int cmp = myStrcmp(strings[0], strings[1]);
    if (cmp == 0) cout << "ravny";
    else if (cmp < 0) cout << strings[0] << " < " << strings[1];
    else cout << strings[0] << " > " << strings[1];
    cout << endl;
    
    // Konkatenaciya
    char* concat = (char*)malloc(100);
    myStrcpy(concat, strings[0]);
    myStrcat(concat, " ");
    myStrcat(concat, strings[1]);
    cout << "\nKonkatenaciya strings[0] i strings[1]: \"" << concat << "\"" << endl;
    free(concat);
    
    // Sortirovka massiva strok
    cout << "\nSortirovka massiva strok (po alfavitu):\n";
    for (int i = 0; i < STR_COUNT - 1; i++) {
        for (int j = 0; j < STR_COUNT - i - 1; j++) {
            if (myStrcmp(strings[j], strings[j + 1]) > 0) {
                char* temp = strings[j];
                strings[j] = strings[j + 1];
                strings[j + 1] = temp;
            }
        }
    }
    
    cout << "  Otsortirovannyy massiv:\n";
    for (int i = 0; i < STR_COUNT; i++) {
        cout << "  strings[" << i << "] = \"" << strings[i] << "\"" << endl;
    }
    
    // Osvobozhdaem pamyat'
    for (int i = 0; i < STR_COUNT; i++) {
        free(strings[i]);
    }
}

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------
int main() {
    cout << "=== LAB 4: Obrabotka strokovyh dannyh ===\n";
    
    // Chast' 1: Bibliotechnye funkcii
    demonstrateLibraryFunctions();
    
    // Chast' 2: Sobstvennye funkcii
    demonstrateCustomFunctions();
    
    // Chast' 3: Dinamicheskaya pamyat'
    demonstrateDynamicMemory();
    
    // Chast' 4: Massiv strok
    demonstrateArrayOfStrings();
    
    // Vyvody
    cout << "\n=== VYVODY ===\n";
    cout << "1. Bibliotechnye funkcii rabotayut so strokami v stile C\n";
    cout << "2. Sobstvennye funkcii realizuyut analogichnuyu funkcional'nost'\n";
    cout << "3. Dlya opredeleniya dliny vozmozhny razlichnye podhody (schetchik, ukazatel', rekursiya)\n";
    cout << "4. Dinamicheskaya pamyat' pozvolyaet sozdavat' stroki peremennoy dliny\n";
    cout << "5. Massiv strok mozhno obrabatyvat' s pomoshch'yu napisannyh funkciy\n";
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}