#include "convertations.h"

START_TEST(test_1_dtf) {
  s21_decimal src = {{728123, 0, 0, 0}};
  float dst;
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 728123);
}
END_TEST

START_TEST(test_2_dtf) {
  s21_decimal src = {{728123, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -728123);
}
END_TEST

START_TEST(test_3_dtf) {
  s21_decimal src = {{728123, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -728.123);
}
END_TEST

START_TEST(test_4_dtf) {
  s21_decimal src = {{123456789, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(7, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -12.345679);
}
END_TEST

START_TEST(test_5_dtf) {
  s21_decimal src = {{0, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(2, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 0);
}
END_TEST

START_TEST(test_6_dtf) {
  s21_decimal src = {{0, 0, 0, 0}};
  float *dst = NULL;
  int err = s21_from_decimal_to_float(src, dst);
  ck_assert_int_eq(err, CONV_ERROR);
}
END_TEST

START_TEST(test_7_dtf) {
  s21_decimal src = {{1, 1, 1, 0}};
  float dst;
  set_scale(18, &src);
  set_sign(&src, MINUS);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -18.446744);
}
END_TEST

START_TEST(test_8_dtf) {
  s21_decimal src = {{1, 1, 1, 0}};
  float dst;
  set_scale(18, &src);
  set_sign(&src, PLUS);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 18.446744);
}
END_TEST

START_TEST(test_9_dtf) {
  s21_decimal src = {{-1, -1, -1, 0}};
  float dst;
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 7.922816);
}
END_TEST

START_TEST(test_10_dtf) {
  s21_decimal src = {{-1, -1, -1, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -7.922816);
}
END_TEST

TCase *tcase_decToFloat(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_DEC_TO_FLOAT");
  tcase_add_test(tcase, test_1_dtf);
  tcase_add_test(tcase, test_2_dtf);
  tcase_add_test(tcase, test_3_dtf);
  tcase_add_test(tcase, test_4_dtf);
  tcase_add_test(tcase, test_5_dtf);
  tcase_add_test(tcase, test_6_dtf);
  tcase_add_test(tcase, test_7_dtf);
  tcase_add_test(tcase, test_8_dtf);
  tcase_add_test(tcase, test_9_dtf);
  tcase_add_test(tcase, test_10_dtf);
  return tcase;
}
