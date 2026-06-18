#pragma once

#include <vector>

/// Матрица — это таблица чисел: список строк, в каждой строке целые числа.
using Matrix = std::vector<std::vector<long long>>;

/**
 * @brief Создаёт матрицу заданного размера, заполненную нулями.
 * @param rows Число строк.
 * @param cols Число столбцов.
 * @return Матрица rows x cols из нулей.
 */
Matrix makeMatrix(int rows, int cols);

/**
 * @brief Умножает матрицу a на матрицу b.
 * @param a Левая матрица.
 * @param b Правая матрица.
 * @return Матрица-произведение.
 * @throws std::runtime_error Если столбцов у a не столько же, сколько строк у b.
 */
Matrix multiply(const Matrix& a, const Matrix& b);

/**
 * @brief Считает определитель квадратной матрицы (разложением по первой строке).
 * @param a Квадратная матрица.
 * @return Определитель (целое число).
 * @throws std::runtime_error Если матрица не квадратная.
 */
long long determinant(const Matrix& a);

/**
 * @brief Считает обратную матрицу, если она получается целой.
 * @param a Квадратная матрица.
 * @return Обратная матрица.
 * @throws std::runtime_error Если матрица вырождена или обратная дробная.
 */
Matrix inverse(const Matrix& a);

/**
 * @brief Задаёт зерно генератора случайных чисел.
 * @param seed Стартовое число (одинаковое зерно даёт одинаковые числа).
 */
void setSeed(unsigned seed);

/**
 * @brief Возвращает случайное целое число от low до high включительно.
 * @param low Нижняя граница.
 * @param high Верхняя граница.
 * @return Случайное число.
 * @throws std::runtime_error Если low больше high.
 */
long long randomInt(long long low, long long high);

/**
 * @brief Создаёт матрицу со случайными числами от low до high.
 * @param rows Число строк.
 * @param cols Число столбцов.
 * @param low Минимальное число.
 * @param high Максимальное число.
 * @return Случайная матрица.
 */
Matrix randomMatrix(int rows, int cols, long long low, long long high);

/**
 * @brief Создаёт квадратную матрицу с определителем 1 (обратная к ней — целая).
 * @param size Размер матрицы.
 * @return Матрица с определителем 1.
 */
Matrix randomUnimodular(int size);

/**
 * @brief Возвращает размер матрицы по выбранному уровню сложности.
 * @param level Уровень сложности: 1 — лёгкий, 2 — средний, 3 — сложный.
 * @return Размер матрицы (2, 3 или 4).
 * @throws std::runtime_error Если уровень не равен 1, 2 или 3.
 */
int sizeForLevel(int level);
