#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// =========================================================================
// LAB 3
// Sortirovka massivov
// =========================================================================

// -------------------------------------------------------------------------
// 1. Sortirovka metodom "min-max" (sortirovka vyborom)
// -------------------------------------------------------------------------
void selectionSort(int arr[], int n) {
    cout << "\nSortirovka vyborom (min-max):\n";
    
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
        
        // vyvod promezhutochnogo rezul'tata
        cout << "  Shag " << i + 1 << ": ";
        for (int k = 0; k < n; k++) {
            cout << arr[k] << " ";
        }
        cout << endl;
    }
}

// -------------------------------------------------------------------------
// 2. Sortirovka "puzyr'kom"
// -------------------------------------------------------------------------
void bubbleSort(int arr[], int n) {
    cout << "\nSortirovka puzyr'kom:\n";
    
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        
        // vyvod promezhutochnogo rezul'tata
        cout << "  Shag " << i + 1 << ": ";
        for (int k = 0; k < n; k++) {
            cout << arr[k] << " ";
        }
        cout << endl;
        
        if (!swapped) break; // massiv uzhe otsortirovan
    }
}

// -------------------------------------------------------------------------
// 3. Bystraya sortirovka (rekursivnaya)
// -------------------------------------------------------------------------
void quickSort(int arr[], int left, int right) {
    if (left >= right) return;
    
    int pivot = arr[(left + right) / 2];
    int i = left, j = right;
    
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    
    quickSort(arr, left, j);
    quickSort(arr, i, right);
}

// Obvertka dlya vyzova bystroy sortirovki
void quickSortWrapper(int arr[], int n) {
    cout << "\nBystraya sortirovka (rekursivnaya):\n";
    quickSort(arr, 0, n - 1);
    cout << "  Rezul'tat: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// -------------------------------------------------------------------------
// 4. Sortirovka: chetnye po vozrastaniyu, nechetnye po ubvaniyu
// -------------------------------------------------------------------------
bool compareEvenOdd(int a, int b) {
    // esli oba chetnye – sravnivaem po vozrastaniyu
    if (a % 2 == 0 && b % 2 == 0) return a < b;
    // esli oba nechetnye – sravnivaem po ubvaniyu
    if (a % 2 != 0 && b % 2 != 0) return a > b;
    // chetnye vsegda idut ran'she nechetnyh
    return (a % 2 == 0);
}

// Sortirovka puzyr'kom s pol'zovatel'skim komparatorom
void customSort(int arr[], int n, bool (*cmp)(int, int)) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (!cmp(arr[j], arr[j + 1])) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// -------------------------------------------------------------------------
// 5. Sortirovka chasti massiva po vozrastaniyu (interval [n1, n2])
// -------------------------------------------------------------------------
void sortAscendingRange(int arr[], int n, int n1, int n2) {
    // proverka granic
    if (n1 < 0) n1 = 0;
    if (n2 >= n) n2 = n - 1;
    if (n1 >= n2) {
        cout << "Nevernyy interval!" << endl;
        return;
    }
    
    cout << "\nSortirovka po vozrastaniyu na intervale [" << n1 << ", " << n2 << "]:\n";
    
    // kopiruem chast' massiva dlya sortirovki
    int size = n2 - n1 + 1;
    int* temp = new int[size];
    for (int i = 0; i < size; i++) {
        temp[i] = arr[n1 + i];
    }
    
    // sortiruem vremennyy massiv
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (temp[j] > temp[j + 1]) {
                int t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
    
    // vozvrashchaem otsortirovannuyu chast' obratno
    for (int i = 0; i < size; i++) {
        arr[n1 + i] = temp[i];
    }
    
    delete[] temp;
}

// -------------------------------------------------------------------------
// 6. Sortirovka chasti massiva po ubvaniyu (interval [n1, n2])
// -------------------------------------------------------------------------
void sortDescendingRange(int arr[], int n, int n1, int n2) {
    // proverka granic
    if (n1 < 0) n1 = 0;
    if (n2 >= n) n2 = n - 1;
    if (n1 >= n2) {
        cout << "Nevernyy interval!" << endl;
        return;
    }
    
    cout << "\nSortirovka po ubvaniyu na intervale [" << n1 << ", " << n2 << "]:\n";
    
    // kopiruem chast' massiva dlya sortirovki
    int size = n2 - n1 + 1;
    int* temp = new int[size];
    for (int i = 0; i < size; i++) {
        temp[i] = arr[n1 + i];
    }
    
    // sortiruem po ubvaniyu
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (temp[j] < temp[j + 1]) {
                int t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
    
    // vozvrashchaem otsortirovannuyu chast' obratno
    for (int i = 0; i < size; i++) {
        arr[n1 + i] = temp[i];
    }
    
    delete[] temp;
}

// -------------------------------------------------------------------------
// Vspomogatel'naya funkciya dlya vyvoda massiva
// -------------------------------------------------------------------------
void printArray(const int arr[], int n, const char* message) {
    cout << message << ": ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Funkciya dlya kopirovaniya massiva
void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------
int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "=== LAB 3: Sortirovka massivov ===\n\n";
    
    // Ishodnyy massiv (iz metodicheskih ukazaniy)
    const int SIZE = 12;
    int original[SIZE] = {2, 5, -8, 1, -4, 6, 3, -5, -9, 13, 0, 4};
    
    cout << "Ishodnyy massiv: ";
    printArray(original, SIZE, "");
    cout << endl;
    
    // -----------------------------------------------------------------
    // Punkt 1: Sortirovka vyborom ("min-max")
    // -----------------------------------------------------------------
    cout << "--- Punkt 1: Sortirovka vyborom (min-max) ---";
    int arr1[SIZE];
    copyArray(original, arr1, SIZE);
    selectionSort(arr1, SIZE);
    printArray(arr1, SIZE, "\nRezul'tat sortirovki vyborom");
    cout << endl;
    
    // -----------------------------------------------------------------
    // Punkt 2: Sortirovka puzyr'kom i bystraya sortirovka
    // -----------------------------------------------------------------
    cout << "--- Punkt 2: Sortirovka puzyr'kom i bystraya sortirovka ---";
    
    int arr2[SIZE];
    copyArray(original, arr2, SIZE);
    bubbleSort(arr2, SIZE);
    printArray(arr2, SIZE, "\nRezul'tat sortirovki puzyr'kom");
    
    int arr3[SIZE];
    copyArray(original, arr3, SIZE);
    quickSortWrapper(arr3, SIZE);
    cout << endl;
    
    // Otvet na vopros o mnogomernyh massivah
    cout << "Vopros: Mozhno li ispol'zovat' eti funkcii dlya mnogomernogo massiva?\n";
    cout << "Otvet: Da, esli mnogomernyy massiv hranitsya v pamyati posledovatel'no,\n";
    cout << "mozhno peredat' ukazatel' na pervyy element i obshchee kolichestvo elementov.\n";
    cout << "Naprimer, dlya matricy int mat[3][3] vyzov bubbleSort(&mat[0][0], 3*3)\n";
    cout << "otsortiruet vse elementy kak odnomernyy massiv.\n\n";
    
    // -----------------------------------------------------------------
    // Punkt 3: Sortirovka: chetnye po vozrastaniyu, nechetnye po ubvaniyu
    // -----------------------------------------------------------------
    cout << "--- Punkt 3: Chetnye po vozrastaniyu, nechetnye po ubvaniyu ---";
    int arr4[SIZE];
    copyArray(original, arr4, SIZE);
    cout << "\nIshodnyy massiv: ";
    printArray(arr4, SIZE, "");
    customSort(arr4, SIZE, compareEvenOdd);
    cout << "Rezul'tat: ";
    printArray(arr4, SIZE, "");
    cout << endl;
    
    // -----------------------------------------------------------------
    // Punkt 4: Sortirovka na intervale po vozrastaniyu
    // -----------------------------------------------------------------
    cout << "--- Punkt 4: Sortirovka na intervale po vozrastaniyu ---";
    int n1 = 2, n2 = 7;
    int arr5[SIZE];
    copyArray(original, arr5, SIZE);
    cout << "\nIshodnyy massiv: ";
    printArray(arr5, SIZE, "");
    sortAscendingRange(arr5, SIZE, n1, n2);
    printArray(arr5, SIZE, "Rezul'tat");
    cout << endl;
    
    // -----------------------------------------------------------------
    // Punkt 5: Sortirovka na intervale po ubvaniyu
    // -----------------------------------------------------------------
    cout << "--- Punkt 5: Sortirovka na intervale po ubvaniyu ---";
    int arr6[SIZE];
    copyArray(original, arr6, SIZE);
    cout << "\nIshodnyy massiv: ";
    printArray(arr6, SIZE, "");
    sortDescendingRange(arr6, SIZE, n1, n2);
    printArray(arr6, SIZE, "Rezul'tat");
    cout << endl;
    
    // -----------------------------------------------------------------
    // Vyvody
    // -----------------------------------------------------------------
    cout << "=== VYVODY ===\n";
    cout << "1. Sortirovka vyborom (min-max): O(n^2), prostaya, no neeffektivnaya dlya bol'shih massivov\n";
    cout << "2. Sortirovka puzyr'kom: O(n^2), legkaya v realizacii, no medlennaya\n";
    cout << "3. Bystraya sortirovka: O(n log n) v srednem, samaya bystraya iz rassmotrennyh\n";
    cout << "4. Sortirovka s neobychnym poryadkom (chetnye/nechetnye) trebuet special'nogo komparatora\n";
    cout << "5. Sortirovka chasti massiva vozmozhna putem ogranicheniya diapazona indeksov\n";
    cout << "6. Dlya raboty s mnogomernymi massivami mozhno privodit' ih k odnomernym\n";
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}