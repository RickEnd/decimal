#include "compare.h"

START_TEST(test_1_ig) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_2_ig) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  set_sign(&src2, MINUS);
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_3_ig) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x000e0000}};  // 1E-14
  s21_decimal src2 = {
      {0x00000001, 0x00000000, 0x00000000, 0x000e0000}};  // 1E-14
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_4_ig) {
  s21_decimal src1 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src2 = {
      {0x00000033, 0x00000000, 0x00000000, 0x00020000}};  // 0.51
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_5_ig) {
  s21_decimal src1 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src2 = {
      {0x00000033, 0x00000000, 0x00000000, 0x00020000}};  // 0.51
  set_sign(&src1, MINUS);
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_6_ig) {
  s21_decimal src1 = {{20, 10, 5, 0}};
  s21_decimal src2 = {{10, 10, 5, 0}};
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_7_ig) {
  s21_decimal src1 = {{20, 1, 47, 0}};
  s21_decimal src2 = {{20, 1, 46, 0}};
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_8_ig) {
  s21_decimal src1 = {{19, 1, 47, 0}};
  s21_decimal src2 = {{20, 1, 47, 0}};
  set_sign(&src1, MINUS);
  set_sign(&src2, MINUS);
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_9_ig) {
  s21_decimal src1 = {{20, 1, 47, 0}};
  s21_decimal src2 = {{20, 2, 47, 0}};
  set_sign(&src1, MINUS);
  set_sign(&src2, MINUS);
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_10_ig) {
  s21_decimal src1 = {{20, 1, 46, 0}};
  s21_decimal src2 = {{20, 1, 47, 0}};
  set_sign(&src1, MINUS);
  set_sign(&src2, MINUS);
  int result = s21_is_greater(src1, src2);
  ck_assert_int_eq(result, 1);
}

TCase *test_s21_is_greater(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_S21_IS_GREATER");
  tcase_add_test(tcase, test_1_ig);
  tcase_add_test(tcase, test_2_ig);
  tcase_add_test(tcase, test_3_ig);
  tcase_add_test(tcase, test_4_ig);
  tcase_add_test(tcase, test_5_ig);
  tcase_add_test(tcase, test_6_ig);
  tcase_add_test(tcase, test_7_ig);
  tcase_add_test(tcase, test_8_ig);
  tcase_add_test(tcase, test_9_ig);
  tcase_add_test(tcase, test_10_ig);

  return tcase;
}
