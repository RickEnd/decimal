#include "convertations.h"

START_TEST(test_1_itd) {
  int src = 1;
  s21_decimal *dst = NULL;
  int err = s21_from_int_to_decimal(src, dst);
  ck_assert_int_eq(err, CONV_ERROR);
}
END_TEST

START_TEST(test_2_itd) {
  int src = 100;
  s21_decimal dst;
  int err = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(dst.bits[0], 100);
  ck_assert_int_eq(arith_get_scale(dst), 0);
}
END_TEST

START_TEST(test_3_itd) {
  int src = 1 << 31;
  s21_decimal dst;
  int err = s21_from_int_to_decimal(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(dst.bits[0], 1 << 31);
  ck_assert_int_eq(arith_get_scale(dst), 0);
  ck_assert_int_eq(get_sign_decimal(dst), MINUS);
}
END_TEST

TCase *tcase_intToDec(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_INT_TO_DEC");
  tcase_add_test(tcase, test_1_itd);
  tcase_add_test(tcase, test_2_itd);
  tcase_add_test(tcase, test_3_itd);
  return tcase;
}
