#include <iostream>
#include <iomanip>
#include <cstdlib>   // для rand() и srand()
#include <ctime>     // для time()
#include <cmath>     // для fabs()

using namespace std;

// Размер матрицы (константа)
const int N = 5;

// ----------------------------------------------------------------------
// 1. Минимум матрицы
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// 2. Максимум матрицы
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// 3. Максимум нижнетреугольной части (включая главную диагональ)
//    Нижнетреугольная часть: i >= j
// ----------------------------------------------------------------------
float maxLowerTriangular(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j <= i; j++) {   // j от 0 до i включительно
            if (m[i][j] > maxVal)
                maxVal = m[i][j];
        }
    }
    return maxVal;
}

// ----------------------------------------------------------------------
// 4. Максимум верхнетреугольной части (включая главную диагональ)
//    Верхнетреугольная часть: i <= j
// ----------------------------------------------------------------------
float maxUpperTriangular(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 0; i < N; i++) {
        for (int j = i; j < N; j++) {   // j от i до N-1
            if (m[i][j] > maxVal)
                maxVal = m[i][j];
        }
    }
    return maxVal;
}

// ----------------------------------------------------------------------
// 5. Минимум нижнетреугольной части (включая диагональ)
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// 6. Минимум верхнетреугольной части (включая диагональ)
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// 7. Минимум главной диагонали
// ----------------------------------------------------------------------
float minMainDiagonal(const float m[N][N]) {
    float minVal = m[0][0];
    for (int i = 1; i < N; i++) {
        if (m[i][i] < minVal)
            minVal = m[i][i];
    }
    return minVal;
}

// ----------------------------------------------------------------------
// 8. Максимум главной диагонали
// ----------------------------------------------------------------------
float maxMainDiagonal(const float m[N][N]) {
    float maxVal = m[0][0];
    for (int i = 1; i < N; i++) {
        if (m[i][i] > maxVal)
            maxVal = m[i][i];
    }
    return maxVal;
}

// ----------------------------------------------------------------------
// 9. Минимум второстепенной диагонали
//    Второстепенная диагональ: i + j = N-1
// ----------------------------------------------------------------------
float minSecondaryDiagonal(const float m[N][N]) {
    float minVal = m[0][N-1];
    for (int i = 1; i < N; i++) {
        int j = N - 1 - i;
        if (m[i][j] < minVal)
            minVal = m[i][j];
    }
    return minVal;
}

// ----------------------------------------------------------------------
// 10. Максимум второстепенной диагонали
// ----------------------------------------------------------------------
float maxSecondaryDiagonal(const float m[N][N]) {
    float maxVal = m[0][N-1];
    for (int i = 1; i < N; i++) {
        int j = N - 1 - i;
        if (m[i][j] > maxVal)
            maxVal = m[i][j];
    }
    return maxVal;
}

// ----------------------------------------------------------------------
// 11. Среднее арифметическое всех элементов
// ----------------------------------------------------------------------
float arithmeticMeanAll(const float m[N][N]) {
    float sum = 0.0f;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum += m[i][j];
        }
    }
    return sum / (N * N);
}

// ----------------------------------------------------------------------
// 12. Среднее арифметическое нижнетреугольной части (включая диагональ)
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// 13. Среднее арифметическое верхнетреугольной части (включая диагональ)
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// 14. Суммы строк
// ----------------------------------------------------------------------
void rowSums(const float m[N][N], float sums[N]) {
    for (int i = 0; i < N; i++) {
        sums[i] = 0.0f;
        for (int j = 0; j < N; j++) {
            sums[i] += m[i][j];
        }
    }
}

// ----------------------------------------------------------------------
// 15. Суммы столбцов
// ----------------------------------------------------------------------
void columnSums(const float m[N][N], float sums[N]) {
    for (int j = 0; j < N; j++) {
        sums[j] = 0.0f;
        for (int i = 0; i < N; i++) {
            sums[j] += m[i][j];
        }
    }
}

// ----------------------------------------------------------------------
// 16. Минимальные значения строк
// ----------------------------------------------------------------------
void rowMins(const float m[N][N], float mins[N]) {
    for (int i = 0; i < N; i++) {
        mins[i] = m[i][0];
        for (int j = 1; j < N; j++) {
            if (m[i][j] < mins[i])
                mins[i] = m[i][j];
        }
    }
}

// ----------------------------------------------------------------------
// 17. Минимальные значения столбцов
// ----------------------------------------------------------------------
void columnMins(const float m[N][N], float mins[N]) {
    for (int j = 0; j < N; j++) {
        mins[j] = m[0][j];
        for (int i = 1; i < N; i++) {
            if (m[i][j] < mins[j])
                mins[j] = m[i][j];
        }
    }
}

// ----------------------------------------------------------------------
// 18. Максимальные значения строк
// ----------------------------------------------------------------------
void rowMaxs(const float m[N][N], float maxs[N]) {
    for (int i = 0; i < N; i++) {
        maxs[i] = m[i][0];
        for (int j = 1; j < N; j++) {
            if (m[i][j] > maxs[i])
                maxs[i] = m[i][j];
        }
    }
}

// ----------------------------------------------------------------------
// 19. Максимальные значения столбцов
// ----------------------------------------------------------------------
void columnMaxs(const float m[N][N], float maxs[N]) {
    for (int j = 0; j < N; j++) {
        maxs[j] = m[0][j];
        for (int i = 1; i < N; i++) {
            if (m[i][j] > maxs[j])
                maxs[j] = m[i][j];
        }
    }
}

// ----------------------------------------------------------------------
// 20. Средние арифметические строк
// ----------------------------------------------------------------------
void rowMeans(const float m[N][N], float means[N]) {
    for (int i = 0; i < N; i++) {
        float sum = 0.0f;
        for (int j = 0; j < N; j++) {
            sum += m[i][j];
        }
        means[i] = sum / N;
    }
}

// ----------------------------------------------------------------------
// 21. Средние арифметические столбцов
// ----------------------------------------------------------------------
void columnMeans(const float m[N][N], float means[N]) {
    for (int j = 0; j < N; j++) {
        float sum = 0.0f;
        for (int i = 0; i < N; i++) {
            sum += m[i][j];
        }
        means[j] = sum / N;
    }
}

// ----------------------------------------------------------------------
// 22. Суммы нижнетреугольной и верхнетреугольной частей
// ----------------------------------------------------------------------
void sumTriangularParts(const float m[N][N], float &sumLower, float &sumUpper) {
    sumLower = 0.0f;
    sumUpper = 0.0f;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i >= j)
                sumLower += m[i][j];
            if (i <= j)
                sumUpper += m[i][j];
        }
    }
    // Обратите внимание: главная диагональ входит в обе суммы.
    // Если требуется без диагонали, нужно исключить условие i==j.
    // По заданию не уточняется, поэтому оставляем так.
}

// ----------------------------------------------------------------------
// 23. Элемент, наиболее близкий к среднему арифметическому
// ----------------------------------------------------------------------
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

// ----------------------------------------------------------------------
// Функция вывода одномерного массива
// ----------------------------------------------------------------------
void printArray(const float arr[], int size, const char* name) {
    cout << name << ": ";
    for (int i = 0; i < size; i++) {
        cout << setw(8) << fixed << setprecision(2) << arr[i];
    }
    cout << endl;
}

// ----------------------------------------------------------------------
// Главная функция
// ----------------------------------------------------------------------
int main() {
    system("chcp 65001 > nul");  // Установить UTF-8 в консоль Windows
    
    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned>(time(0)));

    float m[N][N];

    // Заполнение матрицы случайными числами от 0 до 9.9 с одним знаком после запятой
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            m[i][j] = rand() / 10.0f;
        }
    }

    // Вывод матрицы
    cout << "Сформированная матрица " << N << "x" << N << ":\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(8) << fixed << setprecision(2) << m[i][j];
        }
        cout << endl;
    }
    cout << endl;

    // Демонстрация работы всех функций
    // ------------------------------------------------------------------
    cout << "1. Минимум матрицы: " << minMatrix(m) << endl;
    cout << "2. Максимум матрицы: " << maxMatrix(m) << endl;
    cout << "3. Максимум нижнетреугольной части: " << maxLowerTriangular(m) << endl;
    cout << "4. Максимум верхнетреугольной части: " << maxUpperTriangular(m) << endl;
    cout << "5. Минимум нижнетреугольной части: " << minLowerTriangular(m) << endl;
    cout << "6. Минимум верхнетреугольной части: " << minUpperTriangular(m) << endl;
    cout << "7. Минимум главной диагонали: " << minMainDiagonal(m) << endl;
    cout << "8. Максимум главной диагонали: " << maxMainDiagonal(m) << endl;
    cout << "9. Минимум второстепенной диагонали: " << minSecondaryDiagonal(m) << endl;
    cout << "10. Максимум второстепенной диагонали: " << maxSecondaryDiagonal(m) << endl;

    float meanAll = arithmeticMeanAll(m);
    cout << "11. Среднее арифметическое всех элементов: " << meanAll << endl;
    cout << "12. Среднее арифметическое нижнетреугольной части: " << arithmeticMeanLower(m) << endl;
    cout << "13. Среднее арифметическое верхнетреугольной части: " << arithmeticMeanUpper(m) << endl;

    float rowSum[N], colSum[N];
    rowSums(m, rowSum);
    columnSums(m, colSum);
    printArray(rowSum, N, "Суммы строк");
    printArray(colSum, N, "Суммы столбцов");

    float rowMin[N], colMin[N];
    rowMins(m, rowMin);
    columnMins(m, colMin);
    printArray(rowMin, N, "Минимальные значения строк");
    printArray(colMin, N, "Минимальные значения столбцов");

    float rowMax[N], colMax[N];
    rowMaxs(m, rowMax);
    columnMaxs(m, colMax);
    printArray(rowMax, N, "Максимальные значения строк");
    printArray(colMax, N, "Максимальные значения столбцов");

    float rowMean[N], colMean[N];
    rowMeans(m, rowMean);
    columnMeans(m, colMean);
    printArray(rowMean, N, "Средние арифметические строк");
    printArray(colMean, N, "Средние арифметические столбцов");

    float sumLow, sumUp;
    sumTriangularParts(m, sumLow, sumUp);
    cout << "Сумма нижнетреугольной части: " << sumLow << endl;
    cout << "Сумма верхнетреугольной части: " << sumUp << endl;

    cout << "Элемент, наиболее близкий к среднему арифметическому: "
         << elementClosestToMean(m, meanAll) << endl;

    // Ожидание нажатия клавиши (для визуального контроля в консоли)
    cout << "\nНажмите Enter для выхода...";
    cin.ignore(); // очистка буфера
    cin.get();

    return 0;
}

