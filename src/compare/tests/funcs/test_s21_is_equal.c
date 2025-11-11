#include "compare.h"

START_TEST(test_1_ie) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  int result = s21_is_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_2_ie) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  set_sign(&src2, MINUS);
  int result = s21_is_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_3_ie) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x000e0000}};  // 1E-14
  s21_decimal src2 = {
      {0x00000001, 0x00000000, 0x00000000, 0x000e0000}};  // 1E-14
  int result = s21_is_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_4_ie) {
  s21_decimal src1 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src2 = {
      {0x00000033, 0x00000000, 0x00000000, 0x00020000}};  // 0.51
  set_sign(&src2, MINUS);
  int result = s21_is_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_5_ie) {
  s21_decimal src1 = {
      {0x001BF394, 0x00000000, 0x00000000, 0x00060000}};  // 1.831828
  s21_decimal src2 = {{0x001BF394, 0x00000000, 0x00000000, 0x00060000}};
  set_sign(&src2, MINUS);
  int result = s21_is_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}

TCase *test_s21_is_equal(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_21_IS_EQUAL");
  tcase_add_test(tcase, test_1_ie);
  tcase_add_test(tcase, test_2_ie);
  tcase_add_test(tcase, test_3_ie);
  tcase_add_test(tcase, test_4_ie);
  tcase_add_test(tcase, test_5_ie);

  return tcase;
}
