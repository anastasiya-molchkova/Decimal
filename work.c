#include "s21_decimal.h"

int main() {
    s21_decimal dcm = {0};
    set_bit(&dcm, 34, 1);
    printDecimalBinary(dcm);

    printf("%d", get_bit(dcm, 34));
    printf("\nsign of dcm: %s", dcm.is_negative?"negative":"positive");
    s21_negate(dcm, &dcm);
    printf("\nsign of dcm after reverse: %s", dcm.is_negative?"negative":"positive");
    printDecimalBinary(dcm);

    return 0;
}

