#include "../s21_decimal.h"

// Арифметические операторы

// Сложение двух чисел
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    big_decimal bd_res = {0};

    make_zero_decimal(result);
    
    if (value_1.is_negative && !value_2.is_negative) s21_sub(value_2, value_1, result);
    else if (!value_1.is_negative && value_2.is_negative) s21_sub(value_1, value_2, result);
    else { // одного знака
        
        big_decimal bd_val1 = {0};
        big_decimal bd_val2 = {0};
        decimal_to_bigdec(value_1, &bd_val1);
        decimal_to_bigdec(value_2, &bd_val2);
        bigdec_alignment(&bd_val1, &bd_val2);
        
        bigdec_add_mantissa(bd_val1, bd_val2, &bd_res);
        bd_res.scale = bd_val1.scale;
        bd_res.is_negative = bd_val1.is_negative;

    }
    return bigdec_to_decimal(bd_res, result);

} 


// Вычитание двух чисел
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    if (value_1.is_negative && !value_2.is_negative)
        //первое число отрицательное второе положительное
        //нужна подфункция которая будет при вычитании большего из меньшего менять знак
        result->bits[0] = value_2.bits[0] - value_1.bits[0];
    else if (!value_1.is_negative && value_2.is_negative) 
        result->bits[0] = value_1.bits[0] - value_2.bits[0];
    else if (value_1.is_negative && value_2.is_negative) { 
        // оба отрицательные
        if (value_1.bits[0] >= value_2.bits[0])
            //первое число больше либо равно второму -7 - (-5) = -2
            // что если в результате -0. Убирать минус?
            result->bits[0] = value_1.bits[0] - value_2.bits[0];
        else {
            //второе число больше. -5 - (-7) = 2
            result->bits[0] = value_2.bits[0] - value_1.bits[0];
            result->is_negative = (result->bits[0] != 0) ? 1 : 0;
        }
    } else { // оба положительные
        if (value_1.bits[0] >= value_2.bits[0])
            //первое число больше либо равно второму
            result->bits[0] = value_1.bits[0] - value_2.bits[0];
        else {
            //второе число больше
            result->bits[0] = value_2.bits[0] - value_1.bits[0];
            result->is_negative = (result->bits[0] != 0) ? 1 : 0;
        }
    }
    return OK;
}

// Умножение двух чисел
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);  

// Деление двух чисел
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);  