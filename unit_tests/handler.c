void test_add(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
    s21_decimal result;
    int code = s21_add(decimal1, decimal2, &result);

    ck_assert_int_eq(s21_is_equal(result, check), 1);
    ck_assert_int_eq(code, OK);
}

void test_add_fail(s21_decimal decimal1, s21_decimal decimal2, int check) {
    s21_decimal result;
    int code = s21_add(decimal1, decimal2, &result);

    ck_assert_int_eq(code, check);
}

void test_sub(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
    s21_decimal result;
    int code = s21_sub(decimal1, decimal2, &result);

    ck_assert_int_eq(s21_is_equal(result, check), 1);
    ck_assert_int_eq(code, OK);
}

void test_sub_fail(s21_decimal decimal1, s21_decimal decimal2, int check) {
    s21_decimal result;
    int code = s21_sub(decimal1, decimal2, &result);

    ck_assert_int_eq(code, check);
}

void test_mul(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
    s21_decimal result;
    int code = s21_mul(decimal1, decimal2, &result);

    ck_assert_int_eq(s21_is_equal(result, check), 1);
    ck_assert_int_eq(code, OK);
}

void test_mul_fail(s21_decimal decimal1, s21_decimal decimal2, int check) {
    s21_decimal result;
    int code = s21_mul(decimal1, decimal2, &result);

    ck_assert_int_eq(code, check);
}

void test_mul_fail2(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check, int code_check) {
    s21_decimal result;
    int code = s21_mul(decimal1, decimal2, &result);

    ck_assert_int_eq(s21_is_equal(result, check), 1);
    ck_assert_int_eq(code, code_check);
}

void test_div(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
    s21_decimal result;
    int code = s21_div(decimal1, decimal2, &result);

    ck_assert_int_eq(s21_is_equal(result, check), 1);
    ck_assert_int_eq(code, OK);
}

void test_div_fail(s21_decimal decimal1, s21_decimal decimal2, int check) {
    s21_decimal result;
    int code = s21_div(decimal1, decimal2, &result);

    ck_assert_int_eq(code, check);
}

void test_div_fail2(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check, int code_check) {
    s21_decimal result;
    int code = s21_div(decimal1, decimal2, &result);

    ck_assert_int_eq(s21_is_equal(result, check), 1);
    ck_assert_int_eq(code, code_check);
}