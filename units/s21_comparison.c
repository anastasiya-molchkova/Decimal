#include "../s21_decimal.h"

// Операторы сравнения

// Проверка на меньше
int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
    big_decimal bc_value_1, bc_value_2 = {0};
    int res;
    decimal_to_bigdec(value_1, &bc_value_1);
    decimal_to_bigdec(value_2, &bc_value_2);

    if(value_1.is_negative>value_2.is_negative) res = 1;
    if(value_1.is_negative<value_2.is_negative) res = 0;
    if(value_1.is_negative==value_2.is_negative && value_1.is_negative == 0) {
        if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)==-1?1:0;
    } else if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)==1?1:0;
    return res;
}             

// Проверка на меньше или равно
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
    big_decimal bc_value_1, bc_value_2 = {0};
    int res;
    decimal_to_bigdec(value_1, &bc_value_1);
    decimal_to_bigdec(value_2, &bc_value_2);

    if(value_1.is_negative>value_2.is_negative) res = 1;
    if(value_1.is_negative<value_2.is_negative) res = 0;
    if(value_1.is_negative==value_2.is_negative && value_1.is_negative == 0) {
        if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)<1?1:0;
    } else if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)>=0?1:0;
    return res;
}   

// Проверка на больше
int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
    big_decimal bc_value_1, bc_value_2 = {0};
    int res;
    decimal_to_bigdec(value_1, &bc_value_1);
    decimal_to_bigdec(value_2, &bc_value_2);

    if(value_1.is_negative>value_2.is_negative) res = 0;
    if(value_1.is_negative<value_2.is_negative) res = 1;
    if(value_1.is_negative==value_2.is_negative && value_1.is_negative == 0) {
        if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)==1?1:0;
    } else if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)<0?1:0;
    return res;
}         

// Проверка на больше или равно
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2){
    big_decimal bc_value_1, bc_value_2 = {0};
    int res;
    decimal_to_bigdec(value_1, &bc_value_1);
    decimal_to_bigdec(value_2, &bc_value_2);

    if(value_1.is_negative>value_2.is_negative) res = 0;
    if(value_1.is_negative<value_2.is_negative) res = 1;
    if(value_1.is_negative==value_2.is_negative && value_1.is_negative == 0) {
        if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)>-1?1:0;
    } else if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)<1?1:0;
    
    return res;
} 

// Проверка на равенство
int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
    big_decimal bc_value_1, bc_value_2 = {0};
    int res;
    decimal_to_bigdec(value_1, &bc_value_1);
    decimal_to_bigdec(value_2, &bc_value_2);

    if(value_1.is_negative!=value_2.is_negative) res = 0;
    if(value_1.is_negative==value_2.is_negative) {
    if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)==0?1:0;
    }

    return res;
}             

// Проверка на неравенство 
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
    big_decimal bc_value_1, bc_value_2 = {0};
    int res;
    decimal_to_bigdec(value_1, &bc_value_1);
    decimal_to_bigdec(value_2, &bc_value_2);

    if(value_1.is_negative!=value_2.is_negative) res = 1;
    if(value_1.is_negative==value_2.is_negative) {
    if(bigdec_alignment(&bc_value_1, &bc_value_2)==OK) res=bigdec_comparison_mantissa(bc_value_1, bc_value_2)!=0?1:0;
    }
    return res;
}     