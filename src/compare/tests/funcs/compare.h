#ifndef _CORE_TESTS_FUNCS_COMPARE_H_
#define _CORE_TESTS_FUNCS_COMPARE_H_

#include <check.h>
#include <stdio.h>

#include "../../func.h"

TCase *test_s21_is_less(void);
TCase *test_s21_is_less_or_equal(void);
TCase *test_s21_is_greater(void);
TCase *test_s21_is_greater_or_equal(void);
TCase *test_s21_is_equal(void);
TCase *test_s21_is_not_equal(void);

#endif  // _CORE_TESTS_FUNCS_COMPARE_H_
