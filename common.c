#include "s21_decimal.h"

// Функции для проверки состояния числа
int is_nan(s21_decimal value);                  // Проверка на NaN (не число)
int is_inf(s21_decimal value);                  // Проверка на бесконечность
int is_valid(s21_decimal value);                // Проверка на корректность числа ???

// Проверка на ноль
int is_zero(s21_decimal const *value) {
    return !(value->bits[0] || value->bits[1] || value->bits[2]);
}

// вспомогательная функция для get и set bit
int get_correct_offset(int bit_index, int* byte_index, int* bit_offset)
{
    res_code res = OK;
    if (bit_index < 0 || ((unsigned)bit_index >= bits_in_mantissa))
        res = OUT_OF_RANGE;
    *byte_index = bit_index / bits_in_int;           // Индекс байта 0,1,2
    *bit_offset = bit_index % bits_in_int;           // Смещение бита в байте
    return res;
}

// Получение значения бита по индексу
int get_bit(s21_decimal value, int bit_index) {
    int byte_index = 0;
    int bit_offset = 0;
    res_code res = get_correct_offset(bit_index, &byte_index, &bit_offset);
    
    if ( res != OUT_OF_RANGE)
    {
        const int mask = 1 << bit_offset;
        res = !!(value.bits[byte_index] & mask);
    }
    return res;
}

// Установка значения бита по индексу
int set_bit(s21_decimal *value, int bit_index, int bit_value) {
    int byte_index = 0;
    int bit_offset = 0;
    res_code res = get_correct_offset(bit_index, &byte_index, &bit_offset);
    
    if (res != OUT_OF_RANGE)
    {
        if (bit_value)
            value->bits[byte_index] |= (1 << bit_offset); // Установка бита в 1 через побитовое ИЛИ
        else
            value->bits[byte_index] &= ~(1 << bit_offset); // Установка бита в 0 через побитовое И
        res = OK;
    }
    return res;
}

// выводит на экран  число типа unsigned int в двоичной записи
void printBinary(unsigned num) {
    for (int i = bits_in_int - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
        if (i % bits_in_byte == 0) printf(" ");
    }
    printf("\n");
}

// выводит на экран decimal число в двоичной записи
void printDecimalBinary(s21_decimal num) {
    for(int i = ints_in_mantissa; i >= 0; i--) {
        printf("[%d] ", i);
        printBinary(num.bits[i]);
    }
}

// Возвращает результат умножения указанного decimal на -1
int s21_negate(s21_decimal value, s21_decimal *result)
{
    result->low = value.low;
    result->middle = value.middle;
    result->high = value.high;
    result->bits[3] = value.bits[3];

    result->is_negative = !(value.is_negative);
    
    return OK;
}

// зануляет переданный децимал
void make_zero_decimal(s21_decimal* dcm)
{
    for (unsigned i = 0; i <= ints_in_mantissa; i++ )
        dcm->bits[i] = 0;
}