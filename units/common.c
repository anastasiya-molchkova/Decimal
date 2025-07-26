#include "../s21_decimal.h"

// Функции для проверки состояния числа
int is_nan(s21_decimal value);                  // Проверка на NaN (не число)
int is_inf(s21_decimal value);                  // Проверка на бесконечность
int is_valid(s21_decimal value);                // Проверка на корректность числа 


// Проверка на ноль
int is_zero(s21_decimal const *value) {
    return !(value->bits[0] || value->bits[1] || value->bits[2]);
}

// Получение значения бита по индексу
int get_bit(s21_decimal value, int bit_index) {
    if (bit_index < 0 || bit_index >= 96) {
        return -1;
    }
    int byte_index = bit_index / 32; // Индекс байта 0,1,2
    int bit_offset = bit_index % 32; // Смещение бита в байте
    return (value.bits[byte_index] >> bit_offset) & 1;
}

// Установка значения бита по индексу
int set_bit(s21_decimal *value, int bit_index, int bit_value) {
    if (bit_index < 0 || bit_index >= 96) {
        return -1; 
    }
    int byte_index = bit_index / 32; // Индекс байта 0,1,2
    int bit_offset = bit_index % 32; // Смещение бита в байте

    if (bit_value) {
        value->bits[byte_index] |= (1 << bit_offset); // Установка бита в 1 через побитовое ИЛИ
    } else {
        value->bits[byte_index] &= ~(1 << bit_offset); // Установка бита в 0 через побитовое И
    }
    return 1;
}

void printBinary(unsigned int x) {
    for (int i = 31; i>=0; i--) {
        printf("%d", (x >> i) & 1);
        if (i % 8 == 0) printf(" ");
    }
    printf("\n");
}

void printDecimalBinary(s21_decimal num) {
    for(int i = 3; i >= 0; i--) {
        printf("[%d] ", i);
        printBinary(num.bits[i]);
    }
}