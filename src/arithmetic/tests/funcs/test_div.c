#include "arithmetic.h"
// 79,228,162,514,264,337,593,543,950,335 / 0 деление на 0
START_TEST(test_1_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000000", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 3);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 / -0 деление на -0
START_TEST(test_2_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000000", 0, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 3);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 / -0 деление на -0 со скейлом 28
START_TEST(test_3_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000000", 28, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 3);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 / 0 деление на 0 со скейлом 28
START_TEST(test_4_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000000", 28, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 3);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 / 0.1 по факту умножение на 10, в
// итоге переполнение
START_TEST(test_5_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 1, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 1);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 / -0.1 по факту умножение на 10, в
// итоге переполнение и < min decimal
START_TEST(test_6_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000001", 1, 1);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 2);
}
END_TEST

// 79,228,162,514,264,337,593,543,950,335 / 10 деление на 10
START_TEST(test_7_div) {
  s21_decimal value_1 = set_decimal("FFFFFFFFFFFFFFFFFFFFFFFF", 0, 0);
  s21_decimal value_2 = set_decimal("00000000000000000000000A", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], -1);
  ck_assert_int_eq(dst.bits[1], -1);
  ck_assert_int_eq(dst.bits[2], -1);
  ck_assert_int_eq(dst.bits[3], 65536);
}
END_TEST

// 1 / 3 = 0.(3)
START_TEST(test_8_div) {
  s21_decimal value_1 = set_decimal("000000000000000000000001", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000003", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 89478485);
  ck_assert_int_eq(dst.bits[1], 347537611);
  ck_assert_int_eq(dst.bits[2], 180700362);
  ck_assert_int_eq(dst.bits[3], 1835008);
}
END_TEST

// 50000 / 20000 = 2.5
START_TEST(test_9_div) {
  s21_decimal value_1 = set_decimal("00000000000000000000C350", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000004E20", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(dst.bits[0], 25);
  ck_assert_int_eq(dst.bits[1], 0);
  ck_assert_int_eq(dst.bits[2], 0);
  ck_assert_int_eq(dst.bits[3], 65536);
}
END_TEST

// 50000 / 0.5 / 3 = 33333.(3)
START_TEST(test_10_div) {
  s21_decimal value_1 = set_decimal("00000000000000000000C350", 0, 0);
  s21_decimal value_2 = set_decimal("000000000000000000000005", 1, 0);
  s21_decimal value_3 = set_decimal("000000000000000000000003", 0, 0);
  s21_decimal dst = {{0, 0, 0, 0}};
  int err = s21_div(value_1, value_2, &dst);
  int err1 = s21_div(dst, value_3, &dst);
  ck_assert_int_eq(err, 0);
  ck_assert_int_eq(err1, 0);
  ck_assert_int_eq(dst.bits[0], 894784853);
  ck_assert_int_eq(dst.bits[1], -819591186);
  ck_assert_int_eq(dst.bits[2], 1807003620);
  ck_assert_int_eq(dst.bits[3], 1572864);
}
END_TEST

TCase *tcase_div(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_DIV");
  tcase_add_test(tcase, test_1_div);
  tcase_add_test(tcase, test_2_div);
  tcase_add_test(tcase, test_3_div);
  tcase_add_test(tcase, test_4_div);
  tcase_add_test(tcase, test_5_div);
  tcase_add_test(tcase, test_6_div);
  tcase_add_test(tcase, test_7_div);
  tcase_add_test(tcase, test_8_div);
  tcase_add_test(tcase, test_9_div);
  tcase_add_test(tcase, test_10_div);
  return tcase;
}
