#include "s21_decimal.h"

int main() {


    big_decimal bdcm1 = {0};
    big_decimal bdcm2 = {0};
    big_decimal bdcm3 = {0};



    // // Пример использования bigdec_Allignment
    // bdcm1.bits[0] = 1;
    // bdcm1.scale = 5;

    // bdcm2.bits[0] = 1;
    // bdcm2.scale = 0;

    // printf("BigDecimal_1 before alignment:\n");
    // printBigDecimalBinary(bdcm1, "701");
    // printf("BigDecimal_1 scale: %u bits[0]: %u\n\n", bdcm1.scale, bdcm1.bits[0]);

    // printf("BigDecimal_2 before alignment:\n");
    // printBigDecimalBinary(bdcm2, "701");
    // printf("BigDecimal_2 scale: %u bits[0]: %u\n\n", bdcm2.scale, bdcm2.bits[0]);

    // //  выравнивание scale двух чисел
    // bigdec_Allignment(&bdcm1, &bdcm2);


    // printf("BigDecimal_1 after alignment:\n");
    // printBigDecimalBinary(bdcm1, "701");
    // printf("BigDecimal_1 scale: %u bits[0]: %u\n\n", bdcm1.scale, bdcm1.bits[0]);

    // printf("BigDecimal_2 after alignment:\n");
    // printBigDecimalBinary(bdcm2, "");
    // printf("BigDecimal_2 scale: %u bits[0]: %u\n", bdcm2.scale, bdcm2.bits[0]);




    // //  умножение на 10
    // bdcm1.bits[0] = 1;
    // for(int i=0; i < 50; i++)
    //     bigdec_MultiplyBy10(&bdcm1);
    // printBigDecimalBinary(bdcm1, "");
    // printf("BigDecimal_1 scale: %u bits[0]: %u\n\n", bdcm1.scale, bdcm1.bits[0]);


    // // Пример использования addDecimalMantissa
    // bdcm1.bits[0] = 0b11111111111111111111111111111111;
    // bdcm1.bits[1] = 0b11111111111111111111111111111111;
    // bdcm1.bits[2] = 0b11111111111111111111111111111111;
    // bdcm1.bits[3] = 0b11111111111111111111111111111111;
    // bdcm1.bits[4] = 0b11111111111111111111111111111111;
    // bdcm1.bits[5] = 0b11111111111111111111111111111111;
    // bdcm1.bits[6] = 0b01111111111111111111111111111111;

    // bdcm2.bits[0] = 0b11111111111111111111111111111111;
    // bdcm2.bits[1] = 0b11111111111111111111111111111111;
    // bdcm2.bits[2] = 0b11111111111111111111111111111111;
    // bdcm2.bits[3] = 0b11111111111111111111111111111111;
    // bdcm2.bits[4] = 0b11111111111111111111111111111111;
    // bdcm2.bits[5] = 0b11111111111111111111111111111111;
    // bdcm2.bits[6] = 0b11111111111111111111111111111111;

    // printf("bdcm1 defore add:\n");
    // printBigDecimalBinary(bdcm1, "");
    // printf("Result bits[0]: %u\n", bdcm1.bits[0]);

    // printf("\nbdcm2 before add:\n");
    // printBigDecimalBinary(bdcm2, "");
    // printf("Result bits[0]: %u\n", bdcm2.bits[0]);

    // bigdec_addMantissa(bdcm1, bdcm2, &bdcm3);
    // printf("\nAfter add bdcm1 + bdcm2:\n");
    // printBigDecimalBinary(bdcm3, "");
    // printf("dcm3 result bits[0]: %u\n", bdcm3.bits[0]);


 



    // Пример использования bigdec_set_bit
    // bdcm1.bits[0] = 255;
    // bdcm1.bits[1] = 255;
    // bdcm1.bits[2] = 255;
    // bdcm1.bits[3] = 255;
    // bdcm1.bits[4] = 255;
    // bdcm1.bits[5] = 255;
    // bdcm1.bits[6] = 255;
    // printBigDecimalBinary(bdcm1);
    // printf("\n");    
    // bigdec_ShiftLeft(&bdcm1, 25);
    // printBigDecimalBinary(bdcm1);



// ##################################################################### //
// ----------------------------- decimal funcs -------------------- //
// ##################################################################### //


    
    s21_decimal dcm1 = {0};
    s21_decimal dcm2 = {0};
    s21_decimal dcm3 = {0};

    // // пример использования decimalAlligment
    // dcm1.bits[0] = 1;
    // dcm1.scale = 2;
    // dcm2.bits[0] = 1;
    // dcm2.scale = 3;
    // printf("Decimal_1 before alignment:\n");
    // printDecimalBinary(dcm1);
    // printf("Decimal_1 scale: %u bits[0]: %u\n\n", dcm1.scale, dcm1.bits[0]);

    // printf("Decimal_2 before alignment:\n");
    // printDecimalBinary(dcm2);  
    // printf("Decimal_2 scale: %u bits[0]: %u\n\n", dcm2.scale, dcm2.bits[0]);

    // decimalAlligment(&dcm1, &dcm2);

    // printf("Decimal_1 after alignment:\n");
    // printDecimalBinary(dcm1);
    // printf("Decimal_1 scale: %u bits[0]: %u\n\n", dcm1.scale, dcm1.bits[0]);

    // printf("Decimal_2 after alignment:\n");
    // printDecimalBinary(dcm1);
    // printf("Decimal_2 scale: %u bits[0]: %u\n\n", dcm2.scale, dcm2.bits[0]);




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




    // Пример использования addDecimalMantissa
    dcm1.bits[0] = 0b11111111111111111111111111111111;
    dcm2.bits[0] = 0b11111111111111111111111111111111;

    dcm1.bits[0] = 15;
    dcm2.bits[0] = 15;

    printf("dcm1 defore add:\n");
    printDecimalBinary(dcm1);
    printf("Result bits[0]: %u\n", dcm1.bits[0]);

    printf("\ndcm2 before add:\n");
    printDecimalBinary(dcm2);
    printf("Result bits[0]: %u\n", dcm2.bits[0]);

    addDecimalMantissa(dcm1, dcm2, &dcm3);
    printf("\nAfter add dcm1 + dcm2:\n");
    printDecimalBinary(dcm3);
    printf("dcm3 result bits[0]: %u\n", dcm3.bits[0]);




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
