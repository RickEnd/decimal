#include "convertations.h"

START_TEST(test_1_dti) {
  s21_decimal src = {{0, 0, 0, 0}};
  int dst;
  int err = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_2_dti) {
  s21_decimal src = {{~(1 << 31), 0, 0, 0}};
  int dst;
  int err = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(dst, ~(1 << 31));
}
END_TEST

START_TEST(test_3_dti) {
  s21_decimal src = {{1 << 31, 0, 0, 0}};
  int dst;
  int err = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
}
END_TEST

START_TEST(test_4_dti) {
  s21_decimal src = {{1, 1, 1, 0}};
  int dst;
  int err = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(err, CONV_ERROR);
}
END_TEST

START_TEST(test_5_dti) {
  s21_decimal src = {{1, 1, 1, 0}};
  int dst;
  set_scale(18, &src);
  set_sign(&src, MINUS);
  int err = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_int_eq(dst, -18);
}
END_TEST

TCase *tcase_decToInt(void) {
  TCase *tcase;
  tcase = tcase_create("TEEST_DEC_TO_INT");
  tcase_add_test(tcase, test_1_dti);
  tcase_add_test(tcase, test_2_dti);
  tcase_add_test(tcase, test_3_dti);
  tcase_add_test(tcase, test_4_dti);
  tcase_add_test(tcase, test_5_dti);
  return tcase;
}
