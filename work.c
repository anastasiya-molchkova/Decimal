#include "s21_decimal.h"
#include <stdio.h>
#include <stdbool.h>


// проверка значения бита
bool isSetBit(int bit, int index) {
    return (bit & (1 << index)) != 0;
}

//установка бита в 1
int setBit(int bit, int index) {
    return bit | (1 << index);
}

// Инверсия бита
int inverseBit(int bit, int index) {
    return bit ^ (1 << index);
}

//установка бита в 0
int resetBit(int bit, int index) {
    return bit &~ (1 << index);
}

void printBinary(unsigned int x) {
    for (int i = 31; i>=0; i--) {
        printf("%d", (x >> i) & 1);
        if (i % 8 == 0) printf(" ");
    }
    printf("\n");
}

void printFloatBits(float f) {
    union {
        float f;
        unsigned int i;
    } u;

    u.f = f;
    printBinary(u.i);
}

void printDecimalBinary(s21_decimal num) {
    for(int i = 3; i >= 0; i--) {
        printf("[%d] ", i);
        printBinary(num.bits[i]);
    }
}

void clearDecimalBit(s21_decimal *decimal) {
    for(int bits_index = 3; bits_index >= 0; bits_index--) 
        (*decimal).bits[bits_index] = 0;
}

// www.youtube.com/watch?v=V88lpyjl4F0
// примерно с 20 минуты о том как сделать битовый вектор.




void null_decimal(s21_decimal* num);

int get_sign(s21_decimal num) {
    return num.bits[3] >> 31;
}

void set_sign(s21_decimal* num, int sign) {// sign = 0/1
    //Записать бит знака в 31 бит через побитовое сложение
    num->bits[3] |= sign << 31;
}


int get_scale(s21_decimal num) {
    int res = num.bits[3];
    //обнуляем знак
    res = res & ~(1 << 31);
    // сдвигаем биты степени в младшие разряды чтобы 
    // получить соответствующее число int
    res = res >> 16;
    return res;
}

// void set_scale(s21_decimal* num, int scale) {// scale = 0 .. 28
//     if (scale < 0 || scale > 28) scale = 0; // проверка на допустимый диапазон
//     num->bits[3] &= ~(0b11111111 << 16);    // обнуляем биты масштаба
//     num->bits[3] |= scale << 16;            // Записать масштаб в 16 бит через побитовое сложение
// }

// void set_bit(s21_decimal* num, int bit, int value);



int main() {
    s21_decimal dcm = {0};
/*
    // Set bit
    set_bit(&dcm, 0, 1);
    set_bit(&dcm, 31, 1);
    set_bit(&dcm, 32, 1);
    set_bit(&dcm, 95, 1);

    printDecimalBinary(dcm);


    // Get bit
    // dcm.bits[0] = 0b01000000000000000000000000000001;
    // dcm.bits[1] = 0b00000000000000000000000000000001;
    // dcm.bits[2] = 0b10000000000000000000000000000000;

    // printDecimalBinary(dcm);

    printf("get_bit 0: %d\n", get_bit(dcm, 0));
    printf("get_bit 31: %d\n", get_bit(dcm, 31));
    printf("get_bit 32: %d\n", get_bit(dcm, 32));
    printf("get_bit 95: %d\n", get_bit(dcm, 95));

*/
    // dcnum.bits[0] = 1;
    // printf("is_zero: %d\n", is_zero(&dcnum));


    // показать Насте работу union и битовые поля
    dcm.is_negative = 1;
    // printf("decimal.is_negative: %u\n", dcm.is_negative);
    // printf("decimal.is_negative binary:\n");
    // printBinary(dcm.is_negative);
    // printf("\n");

    // printDecimalBinary(dcm);
    dcm.scale = 23;
    dcm.scale = 13;
    // printf("decimal.scale: %u\n", dcm.scale);
    // printf("decimal.scale binary:\n");
    // printBinary(dcm.scale);
    // printf("\n");

    printf("decimal.bits[3] binary:\n");
    printBinary(dcm.bits[3]);
    printf("\n");


    // set_sign(&dcnum, 1);
    // // printDecimalBinary(dcnum);

    // set_scale(&dcnum, 10);
    // printDecimalBinary(dcnum);

    // // printDecimalBinary(decimal);
    // printf("scale: %d\n", get_scale(dcnum));
    

    // printBinary(0b11111111111111111111111111111111);
    // printf("%d\n", 0b11111111111111111111111111111111);
    
    
    // int x = 1;
    // printBinary(x <<= 1);

    // printFloatBits(1.0);
    // printFloatBits(-1.0);

    // int x = 2;
    // printBit(x);
    // printf("x=%d\n",x);

    // x = inverseBit(x,1);

    // printBit(x);
    // printf("x=%d\n",x);

    // printf("set bit: %d\n", isSetBit(x,31));

    printf("\nok\n");
    return 0;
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