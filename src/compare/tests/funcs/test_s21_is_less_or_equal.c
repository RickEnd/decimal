#include "compare.h"

START_TEST(test_1_ioe) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  int result = s21_is_less_or_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_2_ioe) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  set_sign(&src2, MINUS);
  int result = s21_is_less_or_equal(src1, src2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_3_ioe) {
  s21_decimal src1 = {{0x00000183, 0x00000000, 0x00000000, 0x80020000}};
  s21_decimal src2 = {{0x0098967e, 0x00000000, 0x00000000, 0x00060000}};
  int result = s21_is_less_or_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_4_ioe) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  //-1E-28
  s21_decimal src2 = {{0x80000000, 0x80000000, 0x80000000,
                       0x001c0000}};  // 3.9614081266355540835774234624
  int result = s21_is_less_or_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_5_ioe) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  // -1E-28
  s21_decimal src2 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  //  -1E-28
  int result = s21_is_less_or_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_6_ioe) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  int result = s21_is_less_or_equal(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

TCase *test_s21_is_less_or_equal(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_S21_IS_LESS_OR_EQUAL");
  tcase_add_test(tcase, test_1_ioe);
  tcase_add_test(tcase, test_2_ioe);
  tcase_add_test(tcase, test_3_ioe);
  tcase_add_test(tcase, test_4_ioe);
  tcase_add_test(tcase, test_5_ioe);
  tcase_add_test(tcase, test_6_ioe);
  return tcase;
}
