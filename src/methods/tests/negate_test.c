#include "tests_suite.h"

START_TEST(negate_1) {
  s21_decimal value = {{1, 0, 0, 0}};
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_decimal result = {{1, 0, 0, 2147483648}};
  s21_negate(value, &buffer);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(negate_2) {
  s21_decimal value = {{1, 0, 0, 2147483648}};
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_decimal result = {{1, 0, 0, 0}};
  s21_negate(value, &buffer);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

START_TEST(negate_3) {
  s21_decimal value = {{0, 0, 0, 0}};
  s21_decimal buffer = {{0, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 2147483648}};
  s21_negate(value, &buffer);
  ck_assert_int_eq(buffer.bits[SCALE], result.bits[SCALE]);
}
END_TEST

TCase *tcase_negate(void) {
  TCase *tc1;
  tc1 = tcase_create("case_negate");
  tcase_add_test(tc1, negate_1);
  tcase_add_test(tc1, negate_2);
  tcase_add_test(tc1, negate_3);
  return tc1;
}
