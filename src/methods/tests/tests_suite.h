#ifndef S21_DECIMAL_TEST_SUITE_H
#define S21_DECIMAL_TEST_SUITE_H

#include <check.h>
#include <limits.h>
#include <string.h>

#include "../s21_decimal.h"

TCase *tcase_negate(void);
TCase *tcase_truncate(void);
TCase *tcase_round(void);
TCase *tcase_floor(void);

#endif  // S21_DECIMAL_TEST_SUITE_H