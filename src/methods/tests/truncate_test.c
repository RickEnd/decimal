// int s21_truncate(s21_decimal value, s21_decimal *result)

#include "tests_suite.h"

START_TEST(truncate_1) {
  s21_decimal value = {{21, 1, 1, 0}};
  s21_set_scale(&value, 1);
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_truncate(value, &buffer);
  s21_decimal result = {{3006477109, 429496729, 0, 0}};
  // s21_equel = (buffer,result);
  ck_assert_int_eq(buffer.bits[LOW], result.bits[LOW]);
  ck_assert_int_eq(buffer.bits[MID], result.bits[MID]);
  ck_assert_int_eq(buffer.bits[HIGH], result.bits[HIGH]);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(truncate_2) {
  s21_decimal value = {{3956665, 0, 0, 0}};
  s21_set_scale(&value, 6);
  s21_set_sign(&value);
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_truncate(value, &buffer);
  s21_decimal result = {{3, 0, 0, 2147483648}};
  // s21_equel = (buffer,result);
  ck_assert_int_eq(buffer.bits[LOW], result.bits[LOW]);
  ck_assert_int_eq(buffer.bits[MID], result.bits[MID]);
  ck_assert_int_eq(buffer.bits[HIGH], result.bits[HIGH]);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(truncate_3) {
  s21_decimal value = {{4294967295, 4294967295, 4294967295, 0}};
  s21_set_scale(&value, 6);
  s21_set_sign(&value);
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_truncate(value, &buffer);
  s21_decimal result = {{2369172679, 4154504685, 4294, 2147483648}};
  ck_assert_int_eq(buffer.bits[LOW], result.bits[LOW]);
  ck_assert_int_eq(buffer.bits[MID], result.bits[MID]);
  ck_assert_int_eq(buffer.bits[HIGH], result.bits[HIGH]);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(truncate_4) {
  s21_decimal value = {{4294967295, 4294967295, 4294967295, 0}};
  s21_decimal *buffer = NULL;
  int error = s21_truncate(value, buffer);
  ck_assert_int_eq(error, CALC_ERROR);
}
END_TEST

TCase *tcase_truncate(void) {
  TCase *tc2;
  tc2 = tcase_create("case_truncate");
  tcase_add_test(tc2, truncate_1);
  tcase_add_test(tc2, truncate_2);
  tcase_add_test(tc2, truncate_3);
  tcase_add_test(tc2, truncate_4);
  return tc2;
}
