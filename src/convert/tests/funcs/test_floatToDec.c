#include "convertations.h"

START_TEST(test_1_ftd) {
  float src = 7.28;
  s21_decimal *dst = NULL;

  int err = s21_from_float_to_decimal(src, dst);
  ck_assert_int_eq(err, CONV_ERROR);
}
END_TEST

START_TEST(test_2_ftd) {
  float src = 7.28;
  s21_decimal dst;

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 2);
  ck_assert_int_eq(get_sign_decimal(dst), PLUS);
  ck_assert_int_eq(dst.bits[0], 728);
}
END_TEST

START_TEST(test_3_ftd) {
  float src = -7.28;
  s21_decimal dst;

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 2);
  ck_assert_int_eq(get_sign_decimal(dst), MINUS);
  ck_assert_int_eq(dst.bits[0], 728);
}
END_TEST

START_TEST(test_4_ftd) {
  float src = 10;
  s21_decimal dst;

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 10);
}
END_TEST

START_TEST(test_5_ftd) {
  float src = 1.23456789;
  s21_decimal dst;

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 6);
  ck_assert_int_eq(dst.bits[0], 1234568);
}
END_TEST
// 79,228,162,514,264,337,593,543,950,335
START_TEST(test_6_ftd) {
  float src = 80228162514264337593543950335.0;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_7_ftd) {
  float src = -80228162514264337593543950335.0;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_8_ftd) {
  float src = INFINITY;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_9_ftd) {
  float src = -INFINITY;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_10_ftd) {
  float src = 1e-28;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_11_ftd) {
  float src = 1e-29;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_12_ftd) {
  float src = 1e-27;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

START_TEST(test_13_ftd) {
  float src = 0.5e-6;
  s21_decimal dst = {{0}};

  int err = s21_from_float_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(dst.bits[0], 0);
}
END_TEST

TCase *tcase_floatToDec(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_FLOAT_TO_DEC");
  tcase_add_test(tcase, test_1_ftd);
  tcase_add_test(tcase, test_2_ftd);
  tcase_add_test(tcase, test_3_ftd);
  tcase_add_test(tcase, test_4_ftd);
  tcase_add_test(tcase, test_5_ftd);
  tcase_add_test(tcase, test_6_ftd);
  tcase_add_test(tcase, test_7_ftd);
  tcase_add_test(tcase, test_8_ftd);
  tcase_add_test(tcase, test_9_ftd);
  tcase_add_test(tcase, test_10_ftd);
  tcase_add_test(tcase, test_11_ftd);
  tcase_add_test(tcase, test_12_ftd);
  tcase_add_test(tcase, test_13_ftd);
  return tcase;
}
