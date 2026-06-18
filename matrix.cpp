#include "matrix.hpp"

#include <random>
#include <stdexcept>

// Один генератор случайных чисел на всю программу.
static std::mt19937 engine;

Matrix makeMatrix(int rows, int cols) {
    return Matrix(rows, std::vector<long long>(cols, 0));
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    int rowsA = (int)a.size();
    int colsA = (int)a[0].size();
    int rowsB = (int)b.size();
    int colsB = (int)b[0].size();
    if (colsA != rowsB) {
        throw std::runtime_error("Размеры матриц не подходят для умножения");
    }
    Matrix result = makeMatrix(rowsA, colsB);
    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsB; ++j) {
            long long sum = 0;
            for (int k = 0; k < colsA; ++k) {
                sum += a[i][k] * b[k][j];
            }
            result[i][j] = sum;
        }
    }
    return result;
}

/**
 * @brief Возвращает матрицу без строки skipRow и столбца skipCol.
 * @param a Исходная матрица.
 * @param skipRow Номер выбрасываемой строки.
 * @param skipCol Номер выбрасываемого столбца.
 * @return Матрица на единицу меньшего размера.
 */
static Matrix minorOf(const Matrix& a, int skipRow, int skipCol) {
    Matrix result;
    for (int i = 0; i < (int)a.size(); ++i) {
        if (i == skipRow) {
            continue;
        }
        std::vector<long long> row;
        for (int j = 0; j < (int)a[i].size(); ++j) {
            if (j == skipCol) {
                continue;
            }
            row.push_back(a[i][j]);
        }
        result.push_back(row);
    }
    return result;
}

long long determinant(const Matrix& a) {
    int n = (int)a.size();
    if (n != (int)a[0].size()) {
        throw std::runtime_error("Определитель есть только у квадратной матрицы");
    }
    if (n == 1) {
        return a[0][0];
    }
    // Идём по первой строке: элемент * определитель его минора, знак чередуется.
    long long result = 0;
    long long sign = 1;
    for (int col = 0; col < n; ++col) {
        result += sign * a[0][col] * determinant(minorOf(a, 0, col));
        sign = -sign;
    }
    return result;
}

Matrix inverse(const Matrix& a) {
    int n = (int)a.size();
    if (n != (int)a[0].size()) {
        throw std::runtime_error("Обратная матрица есть только у квадратной матрицы");
    }
    long long det = determinant(a);
    if (det == 0) {
        throw std::runtime_error("Матрица вырождена, обратной не существует");
    }
    Matrix result = makeMatrix(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            long long sign = ((i + j) % 2 == 0) ? 1 : -1;
            long long value = sign * determinant(minorOf(a, i, j));
            if (value % det != 0) {
                throw std::runtime_error("Обратная матрица получается дробной");
            }
            result[j][i] = value / det;  // j, i — это транспонирование
        }
    }
    return result;
}

void setSeed(unsigned seed) {
    engine.seed(seed);
}

long long randomInt(long long low, long long high) {
    if (low > high) {
        throw std::runtime_error("Неверный диапазон случайных чисел");
    }
    std::uniform_int_distribution<long long> dist(low, high);
    return dist(engine);
}

Matrix randomMatrix(int rows, int cols, long long low, long long high) {
    Matrix result = makeMatrix(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result[i][j] = randomInt(low, high);
        }
    }
    return result;
}

int sizeForLevel(int level) {
    if (level == 1) {
        return 2;
    }
    if (level == 2) {
        return 3;
    }
    if (level == 3) {
        return 4;
    }
    throw std::runtime_error("Неверный уровень сложности");
}

Matrix randomUnimodular(int size) {
    Matrix result = makeMatrix(size, size);
    for (int i = 0; i < size; ++i) {
        result[i][i] = 1;
    }
    if (size == 1) {
        return result;
    }
    // Много раз прибавляем к одной строке другую, умноженную на число.
    // Это не меняет определитель, поэтому он остаётся равным 1.
    for (int step = 0; step < size * 4; ++step) {
        int target = (int)randomInt(0, size - 1);
        int source = (int)randomInt(0, size - 1);
        while (source == target) {
            source = (int)randomInt(0, size - 1);
        }
        long long factor = randomInt(-2, 2);
        if (factor == 0) {
            factor = 1;
        }
        for (int col = 0; col < size; ++col) {
            result[target][col] += factor * result[source][col];
        }
    }
    return result;
}
