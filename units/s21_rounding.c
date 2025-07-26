#include "../s21_decimal.h"

// Округление вниз
int s21_floor(s21_decimal value, s21_decimal *result);      

// Округление до ближайшего целого
int s21_round(s21_decimal value, s21_decimal *result);      

// Отбрасывание дробной части
int s21_truncate(s21_decimal value, s21_decimal *result);   

// Изменение знака числа
int s21_negate(s21_decimal value, s21_decimal *result);     