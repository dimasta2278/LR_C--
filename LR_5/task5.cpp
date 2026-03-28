#include <cstdio>
#include <cstring>
#include <cctype>
#include <cstdlib>
using namespace std;

// =========================================================================
// LAB 5
// Rabota s faylami
// =========================================================================

// -------------------------------------------------------------------------
// Vspomogatel'naya funkciya dlya ochistki bufera vvoda
// -------------------------------------------------------------------------
void clearInput() {
    while (getchar() != '\n');
}

// -------------------------------------------------------------------------
// Punkt 1: Vyvod soderzhimogo fayla na ekran (sokrashchennaya versiya)
// -------------------------------------------------------------------------
void viewFile() {
    char name[100];
    printf("Vvedite imya fayla dlya prosmotra: ");
    scanf("%99s", name);
    clearInput();
    
    FILE* in = fopen(name, "r");
    if (in == NULL) {
        printf("Fayl %s ne otkryt\n", name);
        return;
    }
    
    int ch;
    printf("\n--- Soderzhimoe fayla %s ---\n", name);
    while ((ch = getc(in)) != EOF) {
        putchar(ch);
    }
    printf("\n--- Konec fayla ---\n");
    fclose(in);
}

// -------------------------------------------------------------------------
// Punkt 2: Podschet "pustyh" i "nepustyh" simvolov
// -------------------------------------------------------------------------
void countCharacters() {
    char name[100];
    printf("Vvedite imya fayla: ");
    scanf("%99s", name);
    clearInput();
    
    FILE* in = fopen(name, "r");
    if (in == NULL) {
        printf("Fayl %s ne otkryt\n", name);
        return;
    }
    
    int empty = 0, nonEmpty = 0;
    int ch;
    
    while ((ch = getc(in)) != EOF) {
        // Pustye simvoly: probel, tabulyaciya, perevod stroki, vozrat karetki i t.d.
        if (isspace(ch) || ch == '\0' || ch == '\t' || ch == '\n' || ch == '\r') {
            empty++;
        } else {
            nonEmpty++;
        }
    }
    
    fclose(in);
    printf("\nRezul'taty podscheta:\n");
    printf("  Pustyh simvolov: %d\n", empty);
    printf("  Nepustyh simvolov: %d\n", nonEmpty);
    printf("  Vsego simvolov: %d\n", empty + nonEmpty);
}

// -------------------------------------------------------------------------
// Punkt 3: Poisk podstroki v fayle s zapis'yu rezul'tatov v otdel'nyy fayl
// -------------------------------------------------------------------------
void searchSubstring() {
    char fileName[100], substr[100], outName[100];
    printf("Vvedite imya fayla: ");
    scanf("%99s", fileName);
    printf("Vvedite podstroku dlya poiska: ");
    scanf("%99s", substr);
    printf("Vvedite imya fayla dlya rezul'tatov: ");
    scanf("%99s", outName);
    clearInput();
    
    FILE* in = fopen(fileName, "r");
    if (in == NULL) {
        printf("Fayl %s ne otkryt\n", fileName);
        return;
    }
    
    FILE* out = fopen(outName, "w");
    if (out == NULL) {
        printf("Ne udalos' sozdat' fayl %s\n", outName);
        fclose(in);
        return;
    }
    
    char line[1024];
    int lineNum = 0;
    int foundCount = 0;
    
    fprintf(out, "Rezul'taty poiska podstroki \"%s\" v fayle \"%s\":\n", substr, fileName);
    fprintf(out, "============================================\n\n");
    
    while (fgets(line, sizeof(line), in) != NULL) {
        lineNum++;
        if (strstr(line, substr) != NULL) {
            foundCount++;
            fprintf(out, "Stroka %d: %s", lineNum, line);
        }
    }
    
    fprintf(out, "\n============================================\n");
    fprintf(out, "Vsego naydeno: %d strok\n", foundCount);
    
    fclose(in);
    fclose(out);
    printf("\nPoisk zavershen. Rezul'taty sohraneny v %s\n", outName);
    printf("Naydeno strok: %d\n", foundCount);
}

// -------------------------------------------------------------------------
// Punkt 4: Obrabotka fayla s nomerami stranic
// Priznak perehoda na sleduyushchuyu stranicu: simvol \f
// -------------------------------------------------------------------------
void processPageNumbers() {
    char inName[100], outName[100];
    printf("Vvedite imya vhodnogo fayla: ");
    scanf("%99s", inName);
    printf("Vvedite imya vyhodnogo fayla: ");
    scanf("%99s", outName);
    clearInput();
    
    FILE* in = fopen(inName, "r");
    if (in == NULL) {
        printf("Fayl %s ne otkryt\n", inName);
        return;
    }
    
    FILE* out = fopen(outName, "w");
    if (out == NULL) {
        printf("Ne udalos' sozdat' fayl %s\n", outName);
        fclose(in);
        return;
    }
    
    char pageNum[100] = "";      // hranim nomer stranicy
    bool insidePage = false;     // flag: nahodimsya vnutri stranicy
    char line[1024];
    int pageCount = 0;
    
    while (fgets(line, sizeof(line), in) != NULL) {
        // Esli vstretili simvol perehoda na novuyu stranicu
        if (strchr(line, '\f') != NULL) {
            // Zavershaem tekushchuyu stranicu: zapisyvaem nomer v konec
            if (insidePage && pageNum[0] != '\0') {
                fprintf(out, "%s\n", pageNum);
                pageCount++;
            }
            insidePage = false;
            pageNum[0] = '\0';
            continue;
        }
        
        // Esli eto pervaya stroka stranicy (eshche ne obrabotali nomer)
        if (!insidePage) {
            // Ishem nomer stranicy (pervuyu stroku)
            char* p = line;
            while (*p && !isdigit(*p)) p++;   // ishem pervuyu cifru
            char* start = p;
            while (*p && isdigit(*p)) p++;     // ishem konec chisla
            
            if (start != p) {
                // Skopiruem nomer v pageNum
                int len = p - start;
                strncpy(pageNum, start, len);
                pageNum[len] = '\0';
                // Ne zapisyvaem etu stroku v vyhodnoy fayl (propuskaem)
                continue;
            } else {
                // Esli nomer ne nayden, prosto zapisyvaem stroku
                fputs(line, out);
            }
            insidePage = true;
        } else {
            // Obychnaya stroka vnutri stranicy
            // Ubirayem znak perenosa (defis v konce stroki)
            char* last = line + strlen(line) - 1;
            if (*last == '\n') last--;
            if (*last == '-') *last = '\0';
            fputs(line, out);
        }
    }
    
    // Posle posledney stranicy
    if (insidePage && pageNum[0] != '\0') {
        fprintf(out, "%s\n", pageNum);
        pageCount++;
    }
    
    fclose(in);
    fclose(out);
    printf("\nObrabotka zavershena. Rezul'tat v fayle %s\n", outName);
    printf("Obrabotano stranic: %d\n", pageCount);
}

// -------------------------------------------------------------------------
// Punkt 5: Shifrator fayla (xor s klyuchom)
// -------------------------------------------------------------------------
void encryptFile(const char* inName, const char* outName, const char* key) {
    FILE* in = fopen(inName, "rb");
    if (in == NULL) {
        printf("Ne udalos' otkryt' %s dlya chteniya\n", inName);
        return;
    }
    
    FILE* out = fopen(outName, "wb");
    if (out == NULL) {
        printf("Ne udalos' sozdat' %s\n", outName);
        fclose(in);
        return;
    }
    
    int keyLen = strlen(key);
    if (keyLen == 0) {
        // Prostoe kopirovanie
        int c;
        while ((c = getc(in)) != EOF) {
            putc(c, out);
        }
    } else {
        int keyIndex = 0;
        int c;
        while ((c = getc(in)) != EOF) {
            c = c ^ key[keyIndex];   // xor s ocherednym simvolom klyucha
            putc(c, out);
            keyIndex = (keyIndex + 1) % keyLen;
        }
    }
    
    fclose(in);
    fclose(out);
    printf("Fayl %s obrabotan, rezul'tat v %s\n", inName, outName);
}

// Funkciya dlya interaktivnogo vvoda parametrov shifratora
void encryptUser() {
    char inName[100], outName[100], key[100];
    printf("Vvedite imya vhodnogo fayla: ");
    scanf("%99s", inName);
    printf("Vvedite imya vyhodnogo fayla: ");
    scanf("%99s", outName);
    printf("Vvedite klyuch (stroka): ");
    scanf("%99s", key);
    clearInput();
    
    encryptFile(inName, outName, key);
}

// -------------------------------------------------------------------------
// Punkt 6: Obrabotka argumentov komandnoy stroki
// Programma mozhet byt' zapushchena s argumentami: prog.exe input output key
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------
int main(int argc, char* argv[]) {
    // Esli peredany argumenty komandnoy stroki, rabotaem kak shifrator (punkt 6)
    if (argc == 4) {
        encryptFile(argv[1], argv[2], argv[3]);
        return 0;
    }
    
    // Inache pokazyvaem menu dlya vypolneniya vsekh punktov
    int choice;
    
    do {
        printf("\n=== LAB 5: Rabota s faylami ===\n");
        printf("1. Prosmotr fayla (p.1)\n");
        printf("2. Podschet pustyh/nepustyh simvolov (p.2)\n");
        printf("3. Poisk podstroki (p.3)\n");
        printf("4. Obrabotka nomerov stranic (p.4)\n");
        printf("5. Shifrator/deshifrator fayla (p.5)\n");
        printf("6. Vykhod\n");
        printf("Vyberite deystvie: ");
        scanf("%d", &choice);
        clearInput();
        
        switch (choice) {
            case 1:
                viewFile();
                break;
            case 2:
                countCharacters();
                break;
            case 3:
                searchSubstring();
                break;
            case 4:
                processPageNumbers();
                break;
            case 5:
                encryptUser();
                break;
            case 6:
                printf("Vykhod iz programmy...\n");
                break;
            default:
                printf("Nevernyy vybor!\n");
        }
    } while (choice != 6);
    
    return 0;
}