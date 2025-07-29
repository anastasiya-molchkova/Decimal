#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>            // для конвертации из float в decimal

typedef union {
    unsigned bits[4];
    struct {
        unsigned low;
        unsigned middle;
        unsigned high;
        unsigned lower_word:16;
        unsigned scale:8;
        unsigned zero:7;
        unsigned is_negative:1;
    };
} s21_decimal;

typedef enum {
    FALSE,
    TRUE,
} s21_bool;

typedef enum {
    OUT_OF_RANGE = -1,
    OK = 0,
    IS_TOO_LARGE = 1,
    CONVERTATION_ERR = 1,
    CALCULATION_ERR = 1,
    IS_TOO_SMALL = 2,
    DIV_BY_ZERO = 3,
} res_code;

// константы
static const unsigned bits_in_byte = 8;
static const unsigned bits_in_int = 32;
static const unsigned ints_in_mantissa = 3;
static const unsigned bits_in_mantissa = ints_in_mantissa * bits_in_int;
static const unsigned max_scale = 28;

// Арифметические операторы
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);  // Сложение двух чисел
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);  // Вычитание двух чисел
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);  // Умножение двух чисел
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);  // Деление двух чисел

// Операторы сравнения
int s21_is_less(s21_decimal, s21_decimal);              // Проверка на меньше
int s21_is_less_or_equal(s21_decimal, s21_decimal);     // Проверка на меньше или равно
int s21_is_greater(s21_decimal, s21_decimal);           // Проверка на больше
int s21_is_greater_or_equal(s21_decimal, s21_decimal);  // Проверка на больше или равно
int s21_is_equal(s21_decimal, s21_decimal);             // Проверка на равенство
int s21_is_not_equal(s21_decimal, s21_decimal);         // Проверка на неравенство 

// Преобразователи
int s21_from_int_to_decimal(int src, s21_decimal *dst);     // Преобразование из int в s21_decimal
int s21_from_float_to_decimal(float src, s21_decimal *dst); // Преобразование из float в s21_decimal
int s21_from_decimal_to_int(s21_decimal src, int *dst);     // Преобразование из s21_decimal в int
int s21_from_decimal_to_float(s21_decimal src, float *dst); // Преобразование из s21_decimal в float

// Округление
int s21_floor(s21_decimal value, s21_decimal *result);      // Округление до ближайшего целого числа вниз
int s21_round(s21_decimal value, s21_decimal *result);      // Округление до ближайшего целого
int s21_truncate(s21_decimal value, s21_decimal *result);   // Отбрасывание дробной части

// Возвращает результат умножения указанного decimal на -1
int s21_negate(s21_decimal value, s21_decimal *result);

// Общие функции
void printBinary(unsigned int x);
void printDecimalBinary(s21_decimal num);
void make_zero_decimal(s21_decimal* dcm); 

// Функции для проверки состояния числа
int is_nan(s21_decimal value);                  // Проверка на NaN (не число)
int is_inf(s21_decimal value);                  // Проверка на бесконечность
int is_valid(s21_decimal value);                // Проверка на корректность числа 
int is_zero(s21_decimal const *value);          // Проверка на ноль

// Получение и установка битов
int get_bit(s21_decimal value, int bit_index);                  // Получение значения бита по индексу
int set_bit(s21_decimal *value, int bit_index, int bit_value);  // Установка значения бита по индексу

#endif
