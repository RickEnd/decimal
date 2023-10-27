#include "tests_suite.h"

START_TEST(round_1) {
  s21_decimal value = {{21, 1, 1, 0}};
  s21_set_scale(&value, 1);
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_round(value, &buffer);
  s21_decimal result = {{3006477109, 429496729, 0, 0}};
  ck_assert_int_eq(buffer.bits[LOW], result.bits[LOW]);
  ck_assert_int_eq(buffer.bits[MID], result.bits[MID]);
  ck_assert_int_eq(buffer.bits[HIGH], result.bits[HIGH]);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(round_2) {
  s21_decimal value = {{3374924376, 201588308, 12, 0}};
  s21_set_scale(&value, 6);
  s21_set_sign(&value);
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_round(value, &buffer);
  s21_decimal result = {{841215670, 51741, 0, 2147483648}};
  ck_assert_int_eq(buffer.bits[LOW], result.bits[LOW]);
  ck_assert_int_eq(buffer.bits[MID], result.bits[MID]);
  ck_assert_int_eq(buffer.bits[HIGH], result.bits[HIGH]);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(round_3) {
  s21_decimal value = {{4294967295, 4294967295, 4294967295, 0}};
  s21_set_scale(&value, 1);
  s21_set_sign(&value);
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_round(value, &buffer);
  s21_decimal result = {{2576980378, 2576980377, 429496729, 2147483648}};
  ck_assert_int_eq(buffer.bits[LOW], result.bits[LOW]);
  ck_assert_int_eq(buffer.bits[MID], result.bits[MID]);
  ck_assert_int_eq(buffer.bits[HIGH], result.bits[HIGH]);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(round_4) {
  s21_decimal value = {{4294967295, 4294967295, 4294967295, 0}};
  s21_decimal *buffer = NULL;
  int error = s21_round(value, buffer);
  ck_assert_int_eq(error, CALC_ERROR);
}
END_TEST

TCase *tcase_round(void) {
  TCase *tc3;
  tc3 = tcase_create("case_round");
  tcase_add_test(tc3, round_1);
  tcase_add_test(tc3, round_2);
  tcase_add_test(tc3, round_3);
  tcase_add_test(tc3, round_4);
  return tc3;
}