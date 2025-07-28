#include "s21_decimal.h"

// Смещение битов влево на Shift
int decimalShiftLeft(s21_decimal *value, unsigned shift) {
    int res = OK;

    if (res == OK && shift > 0) {
        unsigned overflow = 0;
        for (unsigned i = 0; i < MAX_INTS - 1; i++) {
            unsigned temp = value->bits[i];
            value->bits[i] = (temp << shift) | overflow; // Сдвиг влево с учетом предыдущего переполнения
            overflow = temp >> (bits_in_int - shift); // Сохраняем переполнение
        }
        // Если в overflow есть значение для bits[3], возвращаем ошибку переполнения
        if (overflow != 0) {
            res = OUT_OF_RANGE; 
            printf("decimalShiftLeft: overflow occurred, returning OUT_OF_RANGE\n");
        }
    }

    return res;
}

// Сложение мантисс двух чисел
int addDecimalMantissa(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    int res = OK;

    unsigned temp = 0;
    for (unsigned i = 0; res == OK && i < bits_in_mantissa; i++) {
        unsigned sum = get_bit(value_1, i) + get_bit(value_2, i) + temp;
        if (sum > 1) {
            temp = 1; // Перенос в следующий бит
        } else {
            temp = 0;
        }
        sum %= 2; // 1 + 1 = 2 % 2 = 0
        res = set_bit(result, i, sum);
    }

    if (temp > 0) {
        // Если остался перенос в bits[3], значит переполнение
        res = OUT_OF_RANGE;
        printf("addDecimalMantissa: overflow occurred, returning OUT_OF_RANGE\n");
    }

    return res;
}

int decimalMultiplyBy10(s21_decimal *value) {
    int res = OK;
    
    value->scale++; // Увеличиваем scale на 1
    if (value->scale > max_scale) {
        res = OUT_OF_RANGE; // Проверка на переполнение scale
        printf("s21_decimalMultiplyBy10: scale overflow, returning OUT_OF_RANGE\n");
    }
    
    s21_decimal dec1 = *value; 
    s21_decimal dec2 = *value; 
    if (res == OK)
        res = decimalShiftLeft(&dec1, 3);// умножение на 8
    if (res == OK) 
        res = decimalShiftLeft(&dec2, 1);// умножение на 2
    if (res == OK) 
        res = addDecimalMantissa(dec1, dec2, value); // Сложение "двинутых" мантисс 8 + 2 = 10

    return res;
}

int decimalAlligment(s21_decimal *value_1, s21_decimal *value_2) {
    int res = OK;

    if (value_1->scale > value_2->scale) {
        unsigned scale_diff = value_1->scale - value_2->scale;
        for (unsigned i = 0; res == OK && i < scale_diff; i++)
            res = decimalMultiplyBy10(value_2); // Умножаем value_2 на 10 scale_diff раз
    } else if (value_2->scale > value_1->scale) {
        unsigned scale_diff = value_2->scale - value_1->scale;
        for (unsigned i = 0; res == OK && i < scale_diff; i++)
            res = decimalMultiplyBy10(value_1); // Умножаем value_1 на 10 scale_diff раз
    }

    return res;
}

int main() {

    
    s21_decimal dcm1 = {0};
    s21_decimal dcm2 = {0};
    s21_decimal dcm3 = {0};

    // пример использования decimalAlligment
    dcm1.bits[0] = 1;
    dcm1.scale = 2;
    dcm2.bits[0] = 1;
    dcm2.scale = 3;
    printf("Decimal_1 before alignment:\n");
    printDecimalBinary(dcm1);
    printf("Decimal_1 scale: %u bits[0]: %u\n\n", dcm1.scale, dcm1.bits[0]);

    printf("Decimal_2 before alignment:\n");
    printDecimalBinary(dcm2);  
    printf("Decimal_2 scale: %u bits[0]: %u\n\n", dcm2.scale, dcm2.bits[0]);

    decimalAlligment(&dcm1, &dcm2);
    printf("Decimal_1 after alignment:\n");
    printDecimalBinary(dcm1);
    printf("Decimal_1 scale: %u bits[0]: %u\n\n", dcm1.scale, dcm1.bits[0]);

    printf("Decimal_2 after alignment:\n");
    printDecimalBinary(dcm1);
    printf("Decimal_2 scale: %u bits[0]: %u\n\n", dcm2.scale, dcm2.bits[0]);




    // // Пример использования decimalMultiplyBy10
    // dcm1.bits[0] = 5; // 5
    // dcm1.scale = 0; // scale = 0
    // printf("Before multiply by 10:\n");
    // printDecimalBinary(dcm1);
    // printf("Result bits[0]: %u scale: %u\n\n", dcm1.bits[0], dcm1.scale);

    // int res = decimalMultiplyBy10(&dcm1);
    // if (res == OK) {
    //     printf("After multiply by 10:\n");
    //     printDecimalBinary(dcm1);
    //     printf("Result bits[0]: %u scale: %u\n", dcm1.bits[0], dcm1.scale);
    // } else {
    //     printf("Error: %d\n", res);
    // }




    // // Пример использования addDecimalMantissa
    // dcm1.bits[0] = 15;
    // dcm2.bits[0] = 15;
    // printf("dcm1 defore add:\n");
    // printDecimalBinary(dcm1);
    // printf("Result bits[0]: %u\n", dcm1.bits[0]);

    // printf("\ndcm2 before add:\n");
    // printDecimalBinary(dcm2);
    // printf("Result bits[0]: %u\n", dcm2.bits[0]);

    // addDecimalMantissa(dcm1, dcm2, &dcm3);
    // printf("\nAfter add dcm1 + dcm2:\n");
    // printDecimalBinary(dcm3);
    // printf("dcm3 result bits[0]: %u\n", dcm3.bits[0]);




    // // Пример использования decimalShiftLeft
    // dcm1.bits[0] = 255;
    // dcm1.bits[1] = 255;
    // dcm1.bits[2] = 123;
    // printf("Before shift:\n");
    // printDecimalBinary(dcm1);
    // decimalShiftLeft(&dcm1, 24);
    // printf("After shift:\n");
    // printDecimalBinary(dcm1);



    // printf("%d", get_bit(dcm, 34));
    // printf("\nsign of dcm: %s", dcm.is_negative?"negative":"positive");

    // s21_negate(dcm, &dcm);
    // printf("\nsign of dcm after reverse: %s\n", dcm.is_negative?"negative":"positive");
    // printDecimalBinary(dcm);

    return 0;
}
