#include "../s21_decimal.h"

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
        bigdec_set_bit(result, i+1, memo);
    }

    // if (memo > 0) {
    //     res = OUT_OF_RANGE; // Если остался перенос в bits[7], значит переполнение
    //     printf("bigdec_addMantissa: overflow occurred, returning OUT_OF_RANGE\n");
    // }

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

// Смещение битов вправо на shift
int bigdec_ShiftRight(big_decimal *value, unsigned shift) {
    int res = OK;

    if (res == OK && shift > 0) {
        unsigned overflow = 0;
        for (int i = INTS_IN_BIGDECIMAL-2; i >= 0; i--) {
            unsigned memo = value->bits[i];
            value->bits[i] = overflow | (memo >> shift) ; // Сдвиг влево с учетом предыдущего переполнения
            overflow = memo << (bits_in_int - shift); // Сохраняем переполнение
        }
        // Если в overflow есть значение для bits[7], возвращаем ошибку переполнения
        if (overflow != 0) {
            res = OUT_OF_RANGE; 
        }
    }

    return res;
}

//-1 - первое меньше, 0 - равны, 1 - первое больше
int bigdec_comparison_mantissa(big_decimal value_1, big_decimal value_2){
    int flag = 0;
    for(int i=bits_in_big_mantissa-1; i>=0 && flag == 0; i--){
        flag = bigdec_get_bit(value_1, i)<bigdec_get_bit(value_2, i) ? -1 : bigdec_get_bit(value_1, i)>bigdec_get_bit(value_2, i) ? 1 : 0 ;
    }
    
    return flag;
}

int decimal_to_bigdec(s21_decimal dec, big_decimal *big_dec) {
    big_dec->mantissa[0] = dec.low;
    big_dec->mantissa[1] = dec.middle;
    big_dec->mantissa[2] = dec.high;
    big_dec->mantissa[3] = 0;
    big_dec->mantissa[4] = 0;
    big_dec->mantissa[5] = 0;
    big_dec->mantissa[6] = 0;
    big_dec->lower_word = dec.lower_word;
    big_dec->scale = dec.scale;
    big_dec->zero = dec.zero;
    big_dec->is_negative = dec.is_negative;

    return OK;
} 

//вычитание мантисс
int bigdec_sub_mantissa(big_decimal value_1, big_decimal value_2, big_decimal *result){
    unsigned znach=0;
    big_decimal odin = { {1, 0, 0, 0, 0, 0, 0} };
    big_decimal vich_1 = {0};
    for(unsigned i=0; i<bits_in_big_mantissa; i++){
        if(bigdec_get_bit(value_1, i) ) znach = i;
    }
    for(unsigned i=0; i<znach+1; i++){
        bigdec_set_bit(&value_2, i, bigdec_get_bit(value_2, i)  ? 0: 1);
    }
    bigdec_addMantissa(value_2, odin, &vich_1);
    bigdec_addMantissa(value_1, vich_1, result);
    bigdec_set_bit(result, znach+1, 0);
    return 0;
}

//деление мантисс
int bigdec_div_mantissa(big_decimal value_1, big_decimal value_2, big_decimal *result) {
    big_decimal ostatok;
    unsigned ost = value_1.bits[0] | value_1.bits[1] | value_1.bits[2] | value_1.bits[3] | value_1.bits[4] | value_1.bits[5] | value_1.bits[6] ;
    unsigned znach_1, znach_2, flag = 0;
    int shift;

    big_decimal res = {0};
    //проверка value_2 на 0

    for(unsigned i=0; i<bits_in_big_mantissa; i++){
        if(bigdec_get_bit(value_1, i) ) znach_1 = i;
    }

    for(unsigned i=0; i<bits_in_big_mantissa; i++){
        if(bigdec_get_bit(value_2, i) ) znach_2 = i;
    }

    shift = znach_1-znach_2;
    printf("%d\n", shift);
    printf("%d lll\n", ost);

    bigdec_ShiftLeft(&value_2, shift);
    printBigDecimalBinary(value_2, "");

    while (ost!=0 && flag==0 )
    {   bigdec_ShiftLeft(&res, 1);
        if(bigdec_comparison_mantissa(value_1, value_2)!=-1) {
            
            bigdec_sub_mantissa(value_1, value_2, &ostatok);
            ost = ostatok.bits[0] | ostatok.bits[1] | ostatok.bits[2] | ostatok.bits[3] | ostatok.bits[4] | ostatok.bits[5] | ostatok.bits[6] ;
            //printf("ost %d \n", ost);
            //printBigDecimalBinary(ostatok, "");
            //printf("\n");
            bigdec_set_bit(&res, 0, 1);
        } else { 
            bigdec_set_bit(&res, 0, 0);
        }
        
        if(shift>0 && ost==0){bigdec_ShiftLeft(&res, shift);} 
        shift=shift-1;
        if(shift>=0 && ost!=0){bigdec_ShiftRight(&value_2, 1);} 
        if(shift<0 && ost!=0) {bigdec_ShiftLeft(&ostatok, 1); res.scale++;}

        flag = bigdec_get_bit(res, bits_in_big_mantissa-1);
        value_1 = ostatok;
        
    }
    
    //

    //bigdec_ShiftRight(&value_2, znach_2-znach_1);

   // printBigDecimalBinary(value_2, "");

   // printf("result\n");

   // printBigDecimalBinary(*result, "");
   // printf("\nres\n");
   // printBigDecimalBinary(res, "");
   


    return 0;
}