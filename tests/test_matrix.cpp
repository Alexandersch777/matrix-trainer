#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <stdexcept>

#include "matrix.hpp"

TEST_CASE("Умножение матриц") {
    Matrix a = {{1, 2, 3}, {4, 5, 6}};
    Matrix b = {{7, 8}, {9, 10}, {11, 12}};
    Matrix c = multiply(a, b);
    CHECK(c[0][0] == 58);
    CHECK(c[1][1] == 154);

    // Неподходящие размеры — должна быть ошибка.
    Matrix bad = {{1, 2}, {3, 4}};
    CHECK_THROWS_AS(multiply(a, bad), std::runtime_error);
}

TEST_CASE("Определитель") {
    Matrix m = {{2, 0, 1}, {3, 0, 0}, {5, 1, 1}};
    CHECK(determinant(m) == 3);

    Matrix singular = {{2, 4}, {1, 2}};
    CHECK(determinant(singular) == 0);

    // Неквадратная матрица — должна быть ошибка.
    Matrix rect = {{1, 2, 3}, {4, 5, 6}};
    CHECK_THROWS_AS(determinant(rect), std::runtime_error);
}

TEST_CASE("Обратная матрица") {
    Matrix m = {{1, 2}, {1, 3}};
    Matrix inv = inverse(m);
    Matrix id = multiply(m, inv);
    CHECK(id[0][0] == 1);
    CHECK(id[0][1] == 0);
    CHECK(id[1][0] == 0);
    CHECK(id[1][1] == 1);

    // Вырожденная матрица — ошибка.
    Matrix singular = {{2, 4}, {1, 2}};
    CHECK_THROWS_AS(inverse(singular), std::runtime_error);

    // Обратная была бы дробной (определитель 2) — ошибка.
    Matrix nonUnit = {{2, 0}, {0, 1}};
    CHECK_THROWS_AS(inverse(nonUnit), std::runtime_error);
}

TEST_CASE("Размер по уровню сложности") {
    CHECK(sizeForLevel(1) == 2);
    CHECK(sizeForLevel(2) == 3);
    CHECK(sizeForLevel(3) == 4);

    // Неверный уровень сложности — должна быть ошибка.
    CHECK_THROWS_AS(sizeForLevel(5), std::runtime_error);
    CHECK_THROWS_AS(sizeForLevel(0), std::runtime_error);
}

TEST_CASE("Случайная унимодулярная матрица") {
    setSeed(123);
    for (int size = 2; size <= 4; ++size) {
        Matrix m = randomUnimodular(size);
        CHECK(determinant(m) == 1);
    }

    // Неверный диапазон — ошибка.
    CHECK_THROWS_AS(randomInt(5, 1), std::runtime_error);
}
