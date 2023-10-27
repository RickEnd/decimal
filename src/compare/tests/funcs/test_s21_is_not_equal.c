#include "compare.h"

START_TEST(test_1_ine) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_2_ine) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  set_sign(&src2, MINUS);
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_3_ine) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  // -1E-28
  s21_decimal src2 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  //  -1E-28
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_4_ine) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  // -1E-28
  s21_decimal src2 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  //  -1E-28
  // set_sign(&src2, MINUS);
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_5_ine) {
  s21_decimal src1 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src2 = {
      {0x00000033, 0x00000000, 0x00000000, 0x00020000}};  // 0.51
  set_sign(&src2, MINUS);
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_6_ine) {
  s21_decimal src1 = {{20, 0, 4, 0}};
  s21_decimal src2 = {{20, 0, 0, 2}};
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_7_ine) {
  s21_decimal src1 = {{0, 0, 0, 0}};
  s21_decimal src2 = {{0, 0, 0, 0}};
  int result = s21_is_not_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}

TCase *test_s21_is_not_equal(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_S21_IS_NOT_EQUAL");
  tcase_add_test(tcase, test_1_ine);
  tcase_add_test(tcase, test_2_ine);
  tcase_add_test(tcase, test_3_ine);
  tcase_add_test(tcase, test_4_ine);
  tcase_add_test(tcase, test_5_ine);
  tcase_add_test(tcase, test_6_ine);
  tcase_add_test(tcase, test_7_ine);
  return tcase;
}
