#include "../s21_decimal.h"

// Проверка на ноль
s21_bool bigdec_is_zero(s21_decimal const value) {
    int res = TRUE;
    for (unsigned i = 0; i < INTS_IN_BIGDECIMAL - 1; i++)
        if (value.bits[i] != 0) {
            res = FALSE; // не ноль
            break;
        }
    return res; 
}

// вспомогательная функция для get и set bit
int bigdec_get_correct_offset(unsigned bit_index, unsigned* byte_index, unsigned* bit_offset)
{
    int res = 0;
    *byte_index = bit_index / bits_in_int;           // Индекс байта 0,1,2
    *bit_offset = bit_index % bits_in_int;           // Смещение бита в байте
    return res;
}

// Получение значения бита по индексу
int bigdec_get_bit(big_decimal value, unsigned bit_index) {
    unsigned byte_index = 0;
    unsigned bit_offset = 0;
    int res = bigdec_get_correct_offset(bit_index, &byte_index, &bit_offset);
        
    if (res != OUT_OF_RANGE)
    {
        const unsigned mask = 1 << bit_offset;
        res = !!(value.bits[byte_index] & mask);
    }
    return res;
}

// Установка значения бита по индексу
int bigdec_set_bit(big_decimal *value, unsigned bit_index, unsigned bit_value) {
    unsigned byte_index = 0;
    unsigned bit_offset = 0;
    int res = bigdec_get_correct_offset(bit_index, &byte_index, &bit_offset);
    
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


// Смещение битов влево на Shift
int bigdec_ShiftLeft(big_decimal *value, unsigned shift) {
    int res = OK;

    if (res == OK && shift > 0) {
        unsigned overflow = 0;
        for (unsigned i = 0; i < INTS_IN_BIGDECIMAL - 1; i++) {
            unsigned memo = value->bits[i];
            value->bits[i] = (memo << shift) | overflow; // Сдвиг влево с учетом предыдущего переполнения
            overflow = memo >> (bits_in_int - shift); // Сохраняем переполнение
        }
        // Если в overflow есть значение для bits[7], возвращаем ошибку переполнения
        if (overflow != 0) {
            res = OUT_OF_RANGE; 
        }
    }

    return res;
}

// Сложение мантисс двух чисел
int bigdec_addMantissa(big_decimal value_1, big_decimal value_2, big_decimal *result) {
    int res = OK;

    unsigned memo = 0;
    unsigned i;
    for (i = 0; i < (INTS_IN_BIGDECIMAL - 1) * bits_in_int; i++) { // 7 * 32 = 224
        unsigned sum = bigdec_get_bit(value_1, i) + bigdec_get_bit(value_2, i) + memo;
        if (sum > 1) {
            memo = 1; // Перенос в следующий бит
        } else {
            memo = 0;
        }
        sum %= 2; // 1 + 1 = 2 % 2 = 0
        // printf("bigdec_addMantissa: i = %u, sum = %u, memo = %u\n", i, sum, memo);
        res = bigdec_set_bit(result, i, sum);
    }
    bigdec_set_bit(result, i+1, memo);

    return res;
}

int bigdec_MultiplyBy10(big_decimal *value) {
    int res = OK;
    
    value->scale++; // Увеличиваем scale на 1
    
    big_decimal dec1 = *value; 
    big_decimal dec2 = *value; 
    if (res == OK)
        res = bigdec_ShiftLeft(&dec1, 3);// умножение на 8
    if (res == OK) 
        res = bigdec_ShiftLeft(&dec2, 1);// умножение на 2
    if (res == OK) 
        res = bigdec_addMantissa(dec1, dec2, value); // Сложение "двинутых" мантисс 8 + 2 = 10

    return res;
}

int bigdec_Alignment(big_decimal *value_1, big_decimal *value_2) {
    int res = OK;

    if (value_1->scale > value_2->scale) {
        unsigned scale_diff = value_1->scale - value_2->scale;
        for (unsigned i = 0; res == OK && i < scale_diff; i++)
            res = bigdec_MultiplyBy10(value_2); // Умножаем value_2 на 10 scale_diff раз
    } else if (value_2->scale > value_1->scale) {
        unsigned scale_diff = value_2->scale - value_1->scale;
        for (unsigned i = 0; res == OK && i < scale_diff; i++)
            res = bigdec_MultiplyBy10(value_1); // Умножаем value_1 на 10 scale_diff раз
    }

    return res;
}