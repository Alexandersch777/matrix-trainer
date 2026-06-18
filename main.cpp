#include <ctime>
#include <iostream>
#include <vector>

#include "matrix.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief Печатает матрицу на экран.
 * @param m Матрица для вывода.
 */
void printMatrix(const Matrix& m) {
    for (int i = 0; i < (int)m.size(); ++i) {
        std::cout << "  ";
        for (int j = 0; j < (int)m[i].size(); ++j) {
            std::cout << m[i][j] << " ";
        }
        std::cout << "\n";
    }
}

/**
 * @brief Читает с клавиатуры одно целое число, повторяя запрос при неверном вводе.
 * @return Введённое целое число.
 */
long long readNumber() {
    long long x = 0;
    while (!(std::cin >> x)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Введите число: ";
    }
    return x;
}

/**
 * @brief Читает с клавиатуры матрицу заданного размера.
 * @param rows Число строк.
 * @param cols Число столбцов.
 * @return Введённая матрица.
 */
Matrix readMatrix(int rows, int cols) {
    Matrix m = makeMatrix(rows, cols);
    std::cout << "Введите " << rows << "x" << cols << " чисел:\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            m[i][j] = readNumber();
        }
    }
    return m;
}

/**
 * @brief Печатает "Верно!" или "Неверно." в зависимости от результата.
 * @param correct Верный ли ответ.
 */
void showResult(bool correct) {
    if (correct) {
        std::cout << "Верно!\n";
    } else {
        std::cout << "Неверно.\n";
    }
}

/**
 * @brief Проводит один раунд: спрашивает сложность и тип, выдаёт задание и проверяет ответ.
 */
void playRound() {
    std::cout << "\nСложность: 1) лёгкий  2) средний  3) сложный\n";
    int level = (int)readNumber();
    int size = sizeForLevel(level);

    std::cout << "Тип: 1) умножение  2) определитель  3) Гаусс  4) обратная\n";
    int type = (int)readNumber();

    if (type == 1) {
        Matrix a = randomMatrix(size, size + 1, -5, 5);
        Matrix b = randomMatrix(size + 1, size, -5, 5);
        Matrix answer = multiply(a, b);
        std::cout << "Перемножьте A и B:\nA =\n";
        printMatrix(a);
        std::cout << "B =\n";
        printMatrix(b);
        Matrix user = readMatrix(size, size);
        showResult(user == answer);
    } else if (type == 2) {
        Matrix a = randomMatrix(size, size, -4, 4);
        long long answer = determinant(a);
        std::cout << "Вычислите определитель:\n";
        printMatrix(a);
        std::cout << "Ответ: ";
        long long user = readNumber();
        showResult(user == answer);
    } else if (type == 3) {
        Matrix a = randomUnimodular(size);
        Matrix x = randomMatrix(size, 1, -5, 5);
        Matrix b = multiply(a, x);
        std::cout << "Решите систему A*x = b:\nA =\n";
        printMatrix(a);
        std::cout << "b =\n";
        printMatrix(b);
        Matrix user = readMatrix(size, 1);
        showResult(user == x);
    } else {
        Matrix a = randomUnimodular(size);
        Matrix answer = inverse(a);
        std::cout << "Найдите обратную матрицу:\n";
        printMatrix(a);
        Matrix user = readMatrix(size, size);
        showResult(user == answer);
    }
}

/**
 * @brief Точка входа: запускает раунды в цикле, обрабатывает ошибки через try/catch.
 * @return 0 при нормальном завершении, 1 при ошибке.
 */
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // показывать русские буквы в консоли Windows
#endif
    try {
        setSeed((unsigned)std::time(nullptr));
        std::cout << "Тренажёр по матрицам. Все ответы целые.\n";
        bool again = true;
        while (again) {
            playRound();
            std::cout << "Ещё раз? 1) да  0) нет\n";
            again = (readNumber() == 1);
        }
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
