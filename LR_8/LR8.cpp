#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// =========================================================================
// LAB 8
// Klassy potokov, rabota s faylami cherez ob'ekty-potoki
// =========================================================================

// -------------------------------------------------------------------------
// KLASS Stroka (iz lab6) s peregruzhennymi operatorami << i >>
// -------------------------------------------------------------------------
class Stroka {
private:
    char* str;          // ukazatel' na dinamicheskuyu stroku
    int length;         // dlina stroki

    void copyFrom(const char* s);   // kopirovanie iz C-stroki
    void freeMemory();              // osvobozhdenie pamyati

public:
    Stroka();                       // konstruktor po umolchaniyu
    Stroka(const char* s);          // konstruktor iz C-stroki
    Stroka(const Stroka& other);    // konstruktor kopirovaniya
    ~Stroka();                      // destruktor

    int getLength() const;          // poluchit' dlinu
    void vvod();                    // vvod stroki s klaviatury
    void vyvod() const;             // vyvod stroki na ekran

    Stroka& operator=(const Stroka& other);     // prisvaivanie
    Stroka operator+(const Stroka& other) const; // konkatenaciya
    bool operator==(const Stroka& other) const;  // sravnenie

    // peregruzhennye operatory dlya potokov
    friend ostream& operator<<(ostream& os, const Stroka& s);
    friend istream& operator>>(istream& is, Stroka& s);
};

// -------------------------------------------------------------------------
// Realizaciya metodov klassa Stroka
// -------------------------------------------------------------------------

// dlina stroki (sobstvennaya funkciya)
int myStrlen(const char* s) {
    const char* p = s;
    while (*p) p++;
    return p - s;
}

// kopirovanie stroki (sobstvennaya funkciya)
void myStrcpy(char* dest, const char* src) {
    while ((*dest++ = *src++));
}

// skleivanie strok (sobstvennaya funkciya)
void myStrcat(char* dest, const char* src) {
    while (*dest) dest++;
    while ((*dest++ = *src++));
}

// sravnenie strok (sobstvennaya funkciya)
int myStrcmp(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

// osvobozhdenie pamyati
void Stroka::freeMemory() {
    if (str) {
        free(str);
        str = nullptr;
    }
    length = 0;
}

// kopirovanie iz C-stroki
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

// konstruktor po umolchaniyu (pustaya stroka)
Stroka::Stroka() {
    str = (char*)malloc(1);
    if (str) str[0] = '\0';
    length = 0;
}

// konstruktor iz C-stroki
Stroka::Stroka(const char* s) {
    copyFrom(s);
}

// konstruktor kopirovaniya
Stroka::Stroka(const Stroka& other) {
    copyFrom(other.str);
}

// destruktor
Stroka::~Stroka() {
    freeMemory();
}

// poluchenie dliny
int Stroka::getLength() const {
    return length;
}

// vvod stroki s klaviatury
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

// vyvod stroki na ekran
void Stroka::vyvod() const {
    if (str) cout << str;
}

// operator prisvaivaniya
Stroka& Stroka::operator=(const Stroka& other) {
    if (this != &other) {
        freeMemory();
        copyFrom(other.str);
    }
    return *this;
}

// operator konkatenacii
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

// operator sravneniya
bool Stroka::operator==(const Stroka& other) const {
    return myStrcmp(str, other.str) == 0;
}

// -------------------------------------------------------------------------
// Peregruzhennye operatory dlya raboty s potokami
// -------------------------------------------------------------------------

// vyvod stroki v potok (cout)
ostream& operator<<(ostream& os, const Stroka& s) {
    if (s.str) os << s.str;
    return os;
}

// vvod stroki iz potoka (cin)
istream& operator>>(istream& is, Stroka& s) {
    const int BUFFER_SIZE = 1024;
    char buffer[BUFFER_SIZE];
    is.getline(buffer, BUFFER_SIZE);
    s = Stroka(buffer);
    return is;
}

// -------------------------------------------------------------------------
// Programma-shifrator (iz lab5) s ispol'zovaniem klassov potokov
// -------------------------------------------------------------------------
void encryptFile(const char* inName, const char* outName, const char* key) {
    ifstream in(inName, ios::binary);
    if (!in.is_open()) {
        cout << "Cannot open " << inName << " for reading" << endl;
        return;
    }
    
    ofstream out(outName, ios::binary);
    if (!out.is_open()) {
        cout << "Cannot create " << outName << endl;
        in.close();
        return;
    }
    
    int keyLen = myStrlen(key);
    if (keyLen == 0) {
        char ch;
        while (in.get(ch)) {
            out.put(ch);
        }
    } else {
        int keyIndex = 0;
        char ch;
        while (in.get(ch)) {
            ch = ch ^ key[keyIndex];
            out.put(ch);
            keyIndex = (keyIndex + 1) % keyLen;
        }
    }
    
    in.close();
    out.close();
    cout << "File " << inName << " processed, result in " << outName << endl;
}

// -------------------------------------------------------------------------
// Demonstratsiya sostoyaniy potokov
// -------------------------------------------------------------------------
void demonstrateStreamStates() {
    cout << "\n=== Stream States Demo ===\n";
    
    ifstream file("nonexistent_file.txt");
    
    cout << "Stream state after trying to open nonexistent file:\n";
    cout << "  good(): " << file.good() << endl;
    cout << "  eof(): " << file.eof() << endl;
    cout << "  fail(): " << file.fail() << endl;
    cout << "  bad(): " << file.bad() << endl;
    
    file.clear();
    cout << "\nAfter clear():\n";
    cout << "  good(): " << file.good() << endl;
    cout << "  fail(): " << file.fail() << endl;
    
    file.close();
}

// -------------------------------------------------------------------------
// Demonstratsiya manipulyatorov potokov
// -------------------------------------------------------------------------
void demonstrateManipulators() {
    cout << "\n=== Stream Manipulators Demo ===\n";
    
    int num = 255;
    double pi = 3.1415926535;
    
    cout << "Numbers in different number systems:\n";
    cout << "  decimal: " << dec << num << endl;
    cout << "  hexadecimal: " << hex << num << endl;
    cout << "  octal: " << oct << num << endl;
    
    // vozvrashchaem v desyatichnuyu sistemu dlya dal'neyshih vyvodov
    cout << dec;
    
    cout << "\nPrecision control:\n";
    cout << "  default: " << pi << endl;
    cout << "  with 2 digits: " << fixed << setprecision(2) << pi << endl;
    cout << "  with 5 digits: " << setprecision(5) << pi << endl;
    
    cout << "\nWidth formatting:\n";
    cout << "|" << setw(10) << "left" << "|" << endl;
    cout << "|" << setw(10) << right << "right" << "|" << endl;
    cout << "|" << setw(10) << internal << "sign-" << "|" << endl;
}

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------
int main() {
    cout << "=== LAB 8 ===\n";
    cout << "Klassy potokov, rabota s faylami\n\n";
    
    // Chast' 1: Vvod-vyvod ob'ektov Stroka s ispol'zovaniem << i >>
    cout << "--- Chast' 1: Stroka I/O s << i >> ---\n";
    
    Stroka s1("Privet");
    Stroka s2;
    
    cout << "s1 = " << s1 << endl;
    cout << "Vvedite stroku: ";
    cin >> s2;
    cout << "Vy vveli: " << s2 << endl;
    cout << "Dlina = " << s2.getLength() << endl;
    
    // Chast' 2: Programma-shifrator
    cout << "\n--- Chast' 2: Programma-shifrator ---\n";
    
    ofstream testFile("test.txt");
    testFile << "Eto testovyy fayl dlya shifratora.\n";
    testFile << "Vtoraya stroka dlya proverki.\n";
    testFile << "XOR shifrovanie s klyuchom.";
    testFile.close();
    
    cout << "Sozdan testovyy fayl 'test.txt'\n";
    
    encryptFile("test.txt", "encrypted.dat", "key123");
    encryptFile("encrypted.dat", "decrypted.txt", "key123");
    
    cout << "Vosstanovlennyy fayl 'decrypted.txt'\n";
    
    ifstream checkFile("decrypted.txt");
    if (checkFile.is_open()) {
        cout << "\nSoderzhimoe vosstanovlennogo fayla:\n";
        string line;
        while (getline(checkFile, line)) {
            cout << "  " << line << endl;
        }
        checkFile.close();
    }
    
    // Chast' 3: Demonstratsiya sostoyaniy potokov
    demonstrateStreamStates();
    
    // Chast' 4: Demonstratsiya manipulyatorov
    demonstrateManipulators();
    
    // Chast' 5: Zapis' ob'ektov Stroka v fayl
    cout << "\n--- Chast' 5: Zapis' ob'ektov Stroka v fayl ---\n";
    
    Stroka arr[3] = {Stroka("Stroka 1"), Stroka("Stroka 2"), Stroka("Stroka 3")};
    
    ofstream outFile("stroki.txt");
    for (int i = 0; i < 3; i++) {
        outFile << arr[i] << endl;
    }
    outFile.close();
    
    cout << "Stroki zapisany v fayl 'stroki.txt'\n";
    
    ifstream inFile("stroki.txt");
    string readStr;
    cout << "Prochitano iz fayla:\n";
    while (getline(inFile, readStr)) {
        cout << "  " << readStr << endl;
    }
    inFile.close();
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}