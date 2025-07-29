#include "../s21_decimal.h"

// Преобразование из int в s21_decimal
int s21_from_int_to_decimal(int src, s21_decimal *dst)
{
    // здесь возможно стоит проверять dst на NULL
    make_zero_decimal(dst);
    if (src < 0)
    {
        dst->is_negative = TRUE;
        // здесь возможно следует проверить один частный случай, когда так делать не надо
        src *= -1;
    }
    dst->low = (unsigned)src;
    return OK;
}

unsigned significand_from_float(const float src, const unsigned precision, int* exp)
{
    const unsigned significand_len = 1 + precision;          // *.precisionE+3
    const unsigned scntfc_not_len = significand_len + 6;     // мантисса + точка + "e" + знак + двух или трёх значная экспонента
    char* str_scntfc_not = (char*)calloc(sizeof(char), scntfc_not_len + 1);
    sprintf(str_scntfc_not, "%.*e", precision, src);

    unsigned significand = str_scntfc_not[0] - '0';
    unsigned str_ind = 2;                                    // индекс первой цифры после точки
    for (; str_ind <= significand_len; str_ind++)
    {
        significand *= 10;
        significand += (str_scntfc_not[str_ind] - '0');
    }
    str_ind += 2;                                            // сдвигаем индекс на "е+" или "e-", то есть к началу значения экспоненты
    while (str_scntfc_not[str_ind])
    {
        *exp *= 10;
        *exp += (str_scntfc_not[str_ind] - '0');
        ++str_ind;
    }
    if (str_scntfc_not[significand_len + 2] == '-')
        *exp *= -1;
    free(str_scntfc_not);
    return significand;
}

// Преобразование из float в s21_decimal
int s21_from_float_to_decimal(float src, s21_decimal *dst)
{
    res_code res = OK;
    // !!! здесь нужна проверка на NULL, nan, inf, 0, 
    make_zero_decimal(dst);
    if (src < 0)
    {
        dst->is_negative = TRUE;
        src = -src;
    }
    const int precision = 6;
    int exp = 0;
    unsigned significand = significand_from_float(src, precision, &exp);
    exp -= precision;
    if (exp > 0)
    // !!! тут очень сомнительный момент, что это влезет в unsigned, лучше через *10 децимал побитово
        significand = significand_from_float(src, precision+exp, &exp);   
    if (exp < 0)   2100000  E-30 010101011000               
    {
        if (-exp > max_scale) res = CONVERTATION_ERR;  // что-то типа нормализации, умножаем на 10 пока влезает и уменьге
        else dst->scale = (unsigned)(-exp);
    }
    
    dst->low = significand;                           // !!! здесь лучше заменить на побитовое представление
    return res;
}

// Преобразование из s21_decimal в int
int s21_from_decimal_to_int(s21_decimal src, int *dst);     

// Преобразование из s21_decimal в float
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int main()
{
    printf("main func:\n");
    float flt = 0.0003429853520f;         // 3.429854E-04   3429854     5536755857757  5647734600000000E+10 
    printf("float numb = %+.6E\n", flt);
    s21_decimal dec = {0, 0, 0, 0};
    if (s21_from_float_to_decimal(flt, &dec) == OK)
    {
        
    }

    return 0;
}