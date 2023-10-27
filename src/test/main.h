#ifndef _CORE_TESTS_MAIN_H_
#define _CORE_TESTS_MAIN_H_

#include "../arithmetic/tests/funcs/arithmetic.h"
#include "../compare/tests/funcs/compare.h"
#include "../convert/tests/funcs/convertations.h"
#include "../methods/tests/tests_suite.h"
#include "../s21_decimal.h"

Suite *suite_convertations(void);
Suite *suite_methods(void);
Suite *suite_compare(void);
Suite *suite_arithmetic(void);

#endif  // _CORE_TESTS_MAIN_H_
