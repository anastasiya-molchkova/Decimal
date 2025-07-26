#include "../s21_decimal.h"


// Преобразование из int в s21_decimal
int s21_from_int_to_decimal(int src, s21_decimal *dst);     

// Преобразование из float в s21_decimal
int s21_from_float_to_decimal(float src, s21_decimal *dst); 

// Преобразование из s21_decimal в int
int s21_from_decimal_to_int(s21_decimal src, int *dst);     

// Преобразование из s21_decimal в float
int s21_from_decimal_to_float(s21_decimal src, float *dst); 