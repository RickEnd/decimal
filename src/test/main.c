#include "main.h"

#include <check.h>

int main() {
  // // {{1552527476, 3110399020, 2917496604, 0}};
  // // scale = 24, sign = MINUS
  // // dst = -53818
  // // need = -53818.313203

  // s21_decimal dec = {{-1, -1, -1, 0}};
  // float num;
  // set_scale(28, &dec);
  // set_sign(&dec, MINUS);
  // s21_from_decimal_to_float(dec, &num);
  // printf("%f", num);
  // return 0;

  // ========================

  int result = 0;
  SRunner *runner = srunner_create(suite_create("s21_decimal"));
  srunner_add_suite(runner, suite_convertations());
  srunner_add_suite(runner, suite_methods());
  srunner_add_suite(runner, suite_compare());
  srunner_add_suite(runner, suite_arithmetic());

  srunner_run_all(runner, CK_NORMAL);
  result = srunner_ntests_failed(runner) > 0;
  srunner_free(runner);
  return result;
}

Suite *suite_convertations(void) {
  Suite *suite;
  suite = suite_create("TEST_CONVERTATIONS");
  suite_add_tcase(suite, tcase_decToFloat());
  suite_add_tcase(suite, tcase_floatToDec());
  suite_add_tcase(suite, tcase_decToInt());
  suite_add_tcase(suite, tcase_intToDec());

  return suite;
}

Suite *suite_methods(void) {
  Suite *suite;
  suite = suite_create("TEST_METHODS");
  suite_add_tcase(suite, tcase_negate());
  suite_add_tcase(suite, tcase_truncate());
  suite_add_tcase(suite, tcase_round());
  suite_add_tcase(suite, tcase_floor());

  return suite;
}

Suite *suite_compare(void) {
  Suite *suite;
  suite = suite_create("TEST_COMPARE");
  suite_add_tcase(suite, test_s21_is_less());
  suite_add_tcase(suite, test_s21_is_less_or_equal());
  suite_add_tcase(suite, test_s21_is_greater());
  suite_add_tcase(suite, test_s21_is_greater_or_equal());
  suite_add_tcase(suite, test_s21_is_equal());
  suite_add_tcase(suite, test_s21_is_not_equal());

  return suite;
}

Suite *suite_arithmetic(void) {
  Suite *suite;
  suite = suite_create("TEST_ARITHMETIC");
  suite_add_tcase(suite, tcase_add());
  suite_add_tcase(suite, tcase_sub());
  suite_add_tcase(suite, tcase_mul());
  suite_add_tcase(suite, tcase_div());

  return suite;
}
