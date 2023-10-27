#include "compare.h"

START_TEST(test_1_il) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_2_il) {
  s21_decimal src1 = {{10, 0, 0, 0}};
  s21_decimal src2 = {{20, 0, 0, 0}};
  set_sign(&src2, MINUS);
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_3_il) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  //-1E-28
  s21_decimal src2 = {{0x80000000, 0x80000000, 0x80000000,
                       0x001c0000}};  // 3.9614081266355540835774234624
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_4_il) {
  s21_decimal src1 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  // -1E-28
  s21_decimal src2 = {
      {0x00000001, 0x00000000, 0x00000000, 0x801c0000}};  //  -1E-28
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_5_il) {
  s21_decimal src1 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src2 = {
      {0x00000033, 0x00000000, 0x00000000, 0x00020000}};  // 0.51
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_6_il) {
  s21_decimal src1 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src2 = {
      {0x00000033, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}};  // max decimal scale 2
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 0);
}

START_TEST(test_7_il) {
  s21_decimal src1 = {{20, 20, 0, 0}};
  s21_decimal src2 = {{20, 10, 0, 0}};
  set_sign(&src1, MINUS);
  set_sign(&src2, MINUS);
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_8_il) {
  s21_decimal src1 = {{20, 10, 2, 0}};
  s21_decimal src2 = {{20, 10, 1, 0}};
  set_sign(&src1, MINUS);
  set_sign(&src2, MINUS);
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_9_il) {
  s21_decimal src1 = {{20, 10, 0, 0}};
  s21_decimal src2 = {{20, 20, 0, 0}};
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_10_il) {
  s21_decimal src1 = {{20, 10, 1, 0}};
  s21_decimal src2 = {{20, 10, 2, 0}};
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_11_il) {
  s21_decimal src1 = {{10, 10, 1, 0}};
  s21_decimal src2 = {{20, 10, 1, 0}};
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_12_il) {
  s21_decimal src1 = {{20, 10, 2, 0}};
  s21_decimal src2 = {{10, 10, 2, 0}};
  set_sign(&src1, MINUS);
  set_sign(&src2, MINUS);
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_13_il) {
  s21_decimal src2 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src1 = {
      {0x00000033, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF}};  // max decimal scale 2
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

START_TEST(test_14_il) {
  s21_decimal src2 = {
      {0x14490831, 0x00048E23, 0x00000000, 0x00070000}};  // 128218122.2172721
  s21_decimal src1 = {
      {0x00000033, 0x00000000, 0x00000000, 0x00020000}};  // 0.51
  int result = s21_is_less(src1, src2);
  ck_assert_int_eq(result, 1);
}

TCase *test_s21_is_less(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_S21_IS_LESS");
  tcase_add_test(tcase, test_1_il);
  tcase_add_test(tcase, test_2_il);
  tcase_add_test(tcase, test_3_il);
  tcase_add_test(tcase, test_4_il);
  tcase_add_test(tcase, test_5_il);
  tcase_add_test(tcase, test_6_il);
  tcase_add_test(tcase, test_7_il);
  tcase_add_test(tcase, test_8_il);
  tcase_add_test(tcase, test_9_il);
  tcase_add_test(tcase, test_10_il);
  tcase_add_test(tcase, test_11_il);
  tcase_add_test(tcase, test_12_il);
  tcase_add_test(tcase, test_13_il);
  tcase_add_test(tcase, test_14_il);
  return tcase;
}
