#include "arithmetic.h"
// 79,228,162,514,264,337,593,543,950,335 + 1 =
// 79,228,162,514,264,337,593,543,950,336 > max decimal
START_TEST(test_1_add) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 1);
}
END_TEST

// -79,228,162,514,264,337,593,543,950,335 + (-1) =
// -79,228,162,514,264,337,593,543,950,336 < min decimal
START_TEST(test_2_add) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 1);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 0, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 2);
}
END_TEST

// banker rounding 79,228,162,514,264,337,593,543,950,335 + 0.5 =
// 79,228,162,514,264,337,593,543,950,336 > max decimal
START_TEST(test_3_add) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000005", 1, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 1);
}
END_TEST

// banker rounding 79,228,162,514,264,337,593,543,950,335 + 0.4 =
// 79,228,162,514,264,337,593,543,950,335 == max decimal
START_TEST(test_4_add) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000004", 1, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], value_1.bits[0]);
  ck_assert_int_eq(dst.bits[1], value_1.bits[1]);
  ck_assert_int_eq(dst.bits[2], value_1.bits[2]);
  ck_assert_int_eq(dst.bits[3], value_1.bits[3]);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 +
// (-79,228,162,514,264,337,593,543,950,335) == 0
START_TEST(test_5_add) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 0);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 0);
}
END_TEST

// (-79,228,162,514,264,337,593,543,950,335) +
// 79,228,162,514,264,337,593,543,950,335 == 0
START_TEST(test_6_add) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 1);
  s21_decimal value_2 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 0);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 0);
}
END_TEST

// 1111111111111111 11111111111111111111111111111111 + 1111111111111111
// 11111111111111111111111111111111 == 111111111111111111
// 1111111111111111111111111111110
START_TEST(test_7_add) {
  s21_decimal value_1 = set_decimal("000000000000FFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000FFFFFFFFFFFF", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], -2);
  ck_assert_int_eq(dst.bits[1], 131071);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 0);
}
END_TEST

// 0 + (- 1) = -1
START_TEST(test_8_add) {
  s21_decimal value_1 = set_decimal("000000000000000000000000", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 0, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 1);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], -2147483648);
}

// 1 + (- 2) = -1
START_TEST(test_9_add) {
  s21_decimal value_1 = set_decimal("000000000000000000000001", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000002", 0, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 1);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], -2147483648);
}

// -1 + 2 = 1
START_TEST(test_10_add) {
  s21_decimal value_1 = set_decimal("000000000000000000000001", 0, 1);
  s21_decimal value_2 = set_decimal("000000000000000000000002", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 1);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 0);
}
END_TEST

// -2 + 1 = -1
START_TEST(test_11_add) {
  s21_decimal value_1 = set_decimal("000000000000000000000002", 0, 1);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_add(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 1);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], -2147483648);
}

TCase *tcase_add(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_ADD");
  tcase_add_test(tcase, test_1_add);
  tcase_add_test(tcase, test_2_add);
  tcase_add_test(tcase, test_3_add);
  tcase_add_test(tcase, test_4_add);
  tcase_add_test(tcase, test_5_add);
  tcase_add_test(tcase, test_6_add);
  tcase_add_test(tcase, test_7_add);
  tcase_add_test(tcase, test_8_add);
  tcase_add_test(tcase, test_9_add);
  tcase_add_test(tcase, test_10_add);
  tcase_add_test(tcase, test_11_add);
  return tcase;
}
