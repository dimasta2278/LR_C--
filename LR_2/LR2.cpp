#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

// =========================================================================
// LAB 2
// Obrabotka matric
// =========================================================================

const int N = 5;  // razmer matricy

// -------------------------------------------------------------------------
// 1. Minimum matricy
// -------------------------------------------------------------------------
float minMatrix(const float m[N][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (m[i][j] < minVal)
                minVal = m[i][j];
        }
    }
    return minVal;
}

// -------------------------------------------------------------------------
// 2. Maximum matricy
// -------------------------------------------------------------------------
float maxMatrix(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (m[i][j] > maxVal)
                maxVal = m[i][j];
        }
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// 3. Maximum nizhnetreugol'noy chasti (vklyuchaya diagonal')
// Nizhnetreugol'naya chast': i >= j
// -------------------------------------------------------------------------
float maxLowerTriangular(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= i; j++) {
            if (m[i][j] > maxVal)
                maxVal = m[i][j];
        }
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// 4. Maximum verhnetreugol'noy chasti (vklyuchaya diagonal')
// Verhnetreugol'naya chast': i <= j
// -------------------------------------------------------------------------
float maxUpperTriangular(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = i; j < N; j++) {
            if (m[i][j] > maxVal)
                maxVal = m[i][j];
        }
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// 5. Minimum nizhnetreugol'noy chasti
// -------------------------------------------------------------------------
float minLowerTriangular(const float m[N][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= i; j++) {
            if (m[i][j] < minVal)
                minVal = m[i][j];
        }
    }
    return minVal;
}

// -------------------------------------------------------------------------
// 6. Minimum verhnetreugol'noy chasti
// -------------------------------------------------------------------------
float minUpperTriangular(const float m[N][N]) {
    float minVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = i; j < N; j++) {
            if (m[i][j] < minVal)
                minVal = m[i][j];
        }
    }
    return minVal;
}

// -------------------------------------------------------------------------
// 7. Minimum glavnoy diagonali
// -------------------------------------------------------------------------
float minMainDiagonal(const float m[N][N]) {
    float minVal = m[0][0];
    for (int i = 1; i < N; i++) {
        if (m[i][i] < minVal)
            minVal = m[i][i];
    }
    return minVal;
}

// -------------------------------------------------------------------------
// 8. Maximum glavnoy diagonali
// -------------------------------------------------------------------------
float maxMainDiagonal(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 1; i < N; i++) {
        if (m[i][i] > maxVal)
            maxVal = m[i][i];
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// 9. Minimum vtorostepennoy diagonali (i + j = N-1)
// -------------------------------------------------------------------------
float minSecondaryDiagonal(const float m[N][N]) {
    float minVal = m[0][N-1];
    for (int i = 1; i < N; i++) {
        int j = N - 1 - i;
        if (m[i][j] < minVal)
            minVal = m[i][j];
    }
    return minVal;
}

// -------------------------------------------------------------------------
// 10. Maximum vtorostepennoy diagonali
// -------------------------------------------------------------------------
float maxSecondaryDiagonal(const float m[N][N]) {
    float maxVal = m[0][N-1];
    for (int i = 1; i < N; i++) {
        int j = N - 1 - i;
        if (m[i][j] > maxVal)
            maxVal = m[i][j];
    }
    return maxVal;
}

// -------------------------------------------------------------------------
// 11. Srednee arifmeticheskoe vseh elementov
// -------------------------------------------------------------------------
float arithmeticMeanAll(const float m[N][N]) {
    float sum = 0.0f;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum += m[i][j];
        }
    }
    return sum / (N * N);
}

// -------------------------------------------------------------------------
// 12. Srednee arifmeticheskoe nizhnetreugol'noy chasti
// -------------------------------------------------------------------------
float arithmeticMeanLower(const float m[N][N]) {
    float sum = 0.0f;
    int count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= i; j++) {
            sum += m[i][j];
            count++;
        }
    }
    return (count > 0) ? (sum / count) : 0.0f;
}

// -------------------------------------------------------------------------
// 13. Srednee arifmeticheskoe verhnetreugol'noy chasti
// -------------------------------------------------------------------------
float arithmeticMeanUpper(const float m[N][N]) {
    float sum = 0.0f;
    int count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i; j < N; j++) {
            sum += m[i][j];
            count++;
        }
    }
    return (count > 0) ? (sum / count) : 0.0f;
}

// -------------------------------------------------------------------------
// 14. Summy strok
// -------------------------------------------------------------------------
void rowSums(const float m[N][N], float sums[N]) {
    for (int i = 0; i < N; i++) {
        sums[i] = 0.0f;
        for (int j = 0; j < N; j++) {
            sums[i] += m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 15. Summy stolbcov
// -------------------------------------------------------------------------
void columnSums(const float m[N][N], float sums[N]) {
    for (int j = 0; j < N; j++) {
        sums[j] = 0.0f;
        for (int i = 0; i < N; i++) {
            sums[j] += m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 16. Minimal'nye znacheniya strok
// -------------------------------------------------------------------------
void rowMins(const float m[N][N], float mins[N]) {
    for (int i = 0; i < N; i++) {
        mins[i] = m[i][0];
        for (int j = 1; j < N; j++) {
            if (m[i][j] < mins[i])
                mins[i] = m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 17. Minimal'nye znacheniya stolbcov
// -------------------------------------------------------------------------
void columnMins(const float m[N][N], float mins[N]) {
    for (int j = 0; j < N; j++) {
        mins[j] = m[0][j];
        for (int i = 1; i < N; i++) {
            if (m[i][j] < mins[j])
                mins[j] = m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 18. Maksimal'nye znacheniya strok
// -------------------------------------------------------------------------
void rowMaxs(const float m[N][N], float maxs[N]) {
    for (int i = 0; i < N; i++) {
        maxs[i] = m[i][0];
        for (int j = 1; j < N; j++) {
            if (m[i][j] > maxs[i])
                maxs[i] = m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 19. Maksimal'nye znacheniya stolbcov
// -------------------------------------------------------------------------
void columnMaxs(const float m[N][N], float maxs[N]) {
    for (int j = 0; j < N; j++) {
        maxs[j] = m[0][j];
        for (int i = 1; i < N; i++) {
            if (m[i][j] > maxs[j])
                maxs[j] = m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 20. Srednie arifmeticheskie strok
// -------------------------------------------------------------------------
void rowMeans(const float m[N][N], float means[N]) {
    for (int i = 0; i < N; i++) {
        float sum = 0.0f;
        for (int j = 0; j < N; j++) {
            sum += m[i][j];
        }
        means[i] = sum / N;
    }
}

// -------------------------------------------------------------------------
// 21. Srednie arifmeticheskie stolbcov
// -------------------------------------------------------------------------
void columnMeans(const float m[N][N], float means[N]) {
    for (int j = 0; j < N; j++) {
        float sum = 0.0f;
        for (int i = 0; i < N; i++) {
            sum += m[i][j];
        }
        means[j] = sum / N;
    }
}

// -------------------------------------------------------------------------
// 22. Summy nizhne- i verhnetreugol'nyh chastey
// -------------------------------------------------------------------------
void sumTriangularParts(const float m[N][N], float &sumLower, float &sumUpper) {
    sumLower = 0.0f;
    sumUpper = 0.0f;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i >= j) sumLower += m[i][j];
            if (i <= j) sumUpper += m[i][j];
        }
    }
}

// -------------------------------------------------------------------------
// 23. Element, naibolee blizkiy k srednemu arifmeticheskomu
// -------------------------------------------------------------------------
float elementClosestToMean(const float m[N][N], float mean) {
    float closest = m[0][0];
    float minDiff = fabs(m[0][0] - mean);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            float diff = fabs(m[i][j] - mean);
            if (diff < minDiff) {
                minDiff = diff;
                closest = m[i][j];
            }
        }
    }
    return closest;
}

// -------------------------------------------------------------------------
// Vspomogatel'naya funkciya dlya vyvoda odnomernogo massiva
// -------------------------------------------------------------------------
void printArray(const float arr[], int size, const char* name) {
    cout << name << ": ";
    for (int i = 0; i < size; i++) {
        cout << setw(8) << fixed << setprecision(2) << arr[i];
    }
    cout << endl;
}

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------
int main() {
    // Inicializaciya generatora sluchaynyh chisel
    srand(static_cast<unsigned>(time(0)));
    
    float m[N][N];
    
    // Zapolnenie matricy sluchaynymi chislami ot 0 do 9.9
    cout << "=== LAB 2: Obrabotka matric ===\n\n";
    cout << "Formiruem matricu " << N << "x" << N << ":\n";
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            m[i][j] = rand() / 10.0f;
        }
    }
    
    // Vyvod matricy
    cout << "\nMatrica:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(8) << fixed << setprecision(2) << m[i][j];
        }
        cout << endl;
    }
    cout << endl;
    
    // -----------------------------------------------------------------
    // Vyvod rezul'tatov vseh funkciy
    // -----------------------------------------------------------------
    cout << "--- Rezul'taty obrabotki ---\n\n";
    
    cout << "1. Minimum matricy: " << minMatrix(m) << endl;
    cout << "2. Maximum matricy: " << maxMatrix(m) << endl;
    cout << "3. Maximum nizhnetreugol'noy chasti: " << maxLowerTriangular(m) << endl;
    cout << "4. Maximum verhnetreugol'noy chasti: " << maxUpperTriangular(m) << endl;
    cout << "5. Minimum nizhnetreugol'noy chasti: " << minLowerTriangular(m) << endl;
    cout << "6. Minimum verhnetreugol'noy chasti: " << minUpperTriangular(m) << endl;
    cout << "7. Minimum glavnoy diagonali: " << minMainDiagonal(m) << endl;
    cout << "8. Maximum glavnoy diagonali: " << maxMainDiagonal(m) << endl;
    cout << "9. Minimum vtorostepennoy diagonali: " << minSecondaryDiagonal(m) << endl;
    cout << "10. Maximum vtorostepennoy diagonali: " << maxSecondaryDiagonal(m) << endl;
    
    float meanAll = arithmeticMeanAll(m);
    cout << "11. Srednee arifmeticheskoe vseh elementov: " << meanAll << endl;
    cout << "12. Srednee arifmeticheskoe nizhnetreugol'noy chasti: " << arithmeticMeanLower(m) << endl;
    cout << "13. Srednee arifmeticheskoe verhnetreugol'noy chasti: " << arithmeticMeanUpper(m) << endl;
    
    float rowSum[N], colSum[N];
    rowSums(m, rowSum);
    columnSums(m, colSum);
    printArray(rowSum, N, "14. Summy strok");
    printArray(colSum, N, "15. Summy stolbcov");
    
    float rowMin[N], colMin[N];
    rowMins(m, rowMin);
    columnMins(m, colMin);
    printArray(rowMin, N, "16. Minimumy strok");
    printArray(colMin, N, "17. Minimumy stolbcov");
    
    float rowMax[N], colMax[N];
    rowMaxs(m, rowMax);
    columnMaxs(m, colMax);
    printArray(rowMax, N, "18. Maximumy strok");
    printArray(colMax, N, "19. Maximumy stolbcov");
    
    float rowMean[N], colMean[N];
    rowMeans(m, rowMean);
    columnMeans(m, colMean);
    printArray(rowMean, N, "20. Srednie strok");
    printArray(colMean, N, "21. Srednie stolbcov");
    
    float sumLow, sumUp;
    sumTriangularParts(m, sumLow, sumUp);
    cout << "22. Summa nizhnetreugol'noy chasti: " << sumLow << endl;
    cout << "    Summa verhnetreugol'noy chasti: " << sumUp << endl;
    
    cout << "23. Element, blizhayshiy k srednemu (" << meanAll << "): ";
    cout << elementClosestToMean(m, meanAll) << endl;
    
    // -----------------------------------------------------------------
    // Vyvody
    // -----------------------------------------------------------------
    cout << "\n=== VYVODY ===\n";
    cout << "1. Obrabotka matricy pozvolyaet nakhodit' razlichnye kharakteristiki\n";
    cout << "2. Treugol'nye chasti vklyuchayut glavnuyu diagonal'\n";
    cout << "3. Vse funkcii rabotayut s matricoy razmera " << N << "x" << N << "\n";
    cout << "4. Dlya poiska elementa, blizhayshego k srednemu, ispol'zuetsya fabs()\n";
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}