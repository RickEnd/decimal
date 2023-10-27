#include "arithmetic.h"
// 79,228,162,514,264,337,593,543,950,335 * 2 > max decimal
START_TEST(test_1_mul) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000002", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 1);
}
END_TEST

// -79,228,162,514,264,337,593,543,950,335 * 2 < min decimal
START_TEST(test_2_mul) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 1);
  s21_decimal value_2 = set_decimal("000000000000000000000002", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 2);
}
END_TEST

START_TEST(test_3_mul) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 1);
}
END_TEST

// 4 294 967 295 * 0.1 = 429496729,5
START_TEST(test_4_mul) {
  s21_decimal value_1 = set_decimal("0000000000000000FFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 1, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], value_1.bits[0]);
  ck_assert_int_eq(dst.bits[1], value_1.bits[1]);
  ck_assert_int_eq(dst.bits[2], value_1.bits[2]);
  ck_assert_int_eq(dst.bits[3], value_2.bits[3]);
}
END_TEST

// 4 294 967 295 * 0.5 = 2147483647,5
START_TEST(test_5_mul) {
  s21_decimal value_1 = set_decimal("0000000000000000FFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000005", 1, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], -5);
  ck_assert_int_eq(dst.bits[1], 4);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 65536);
}
END_TEST

// 4 294 967 295 * -0.5 = -2147483647,5
START_TEST(test_6_mul) {
  s21_decimal value_1 = set_decimal("0000000000000000FFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000005", 1, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], -5);
  ck_assert_int_eq(dst.bits[1], 4);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], -2147418112);
}
END_TEST

// мне лень писать что это, поверьте на слово что работает так
START_TEST(test_7_mul) {
  s21_decimal value_1 = set_decimal("000000000000FFFFFFFFFFFF", 5, 0);
  s21_decimal value_2 = set_decimal("000000000000FFFFFFFFFFFF", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 1);
  ck_assert_int_eq(dst.bits[1], -131072);
  ck_assert_int_eq(dst.bits[2], -1);
  ck_assert_int_eq(dst.bits[3], 327680);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 * 0,1 * 10 =
// 79,228,162,514,264,337,593,543,950,335
START_TEST(test_8_mul) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 1, 0);
  s21_decimal value_3 = set_decimal("00000000000000000000000A", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  int err1 = s21_mul(dst, value_3, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(err1, 0);
  ck_assert_int_eq(dst.bits[0], value_1.bits[0]);
  ck_assert_int_eq(dst.bits[1], value_1.bits[1]);
  ck_assert_int_eq(dst.bits[2], value_1.bits[2]);
  ck_assert_int_eq(dst.bits[3], value_1.bits[3]);
}

// 79,228,162,514,264,337,593,543,950,335 * 0 = 0
START_TEST(test_9_mul) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000000", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 0);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 0);
}

// 0 * 79,228,162,514,264,337,593,543,950,335 = 0
START_TEST(test_10_mul) {
  s21_decimal value_1 = set_decimal("000000000000000000000000", 0, 0);
  s21_decimal value_2 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_mul(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 0);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 0);
}

TCase *tcase_mul(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_MUL");
  tcase_add_test(tcase, test_1_mul);
  tcase_add_test(tcase, test_2_mul);
  tcase_add_test(tcase, test_3_mul);
  tcase_add_test(tcase, test_4_mul);
  tcase_add_test(tcase, test_5_mul);
  tcase_add_test(tcase, test_6_mul);
  tcase_add_test(tcase, test_7_mul);
  tcase_add_test(tcase, test_8_mul);
  tcase_add_test(tcase, test_9_mul);
  tcase_add_test(tcase, test_10_mul);
  return tcase;
}
