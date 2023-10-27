#ifndef COMPARE_FUNC_H_
#define COMPARE_FUNC_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/common.h"

int s21_is_less(s21_decimal a, s21_decimal b);
int s21_is_less_or_equal(s21_decimal a, s21_decimal b);
int s21_is_greater(s21_decimal a, s21_decimal b);
int s21_is_greater_or_equal(s21_decimal a, s21_decimal b);
int s21_is_equal(s21_decimal a, s21_decimal b);
int s21_is_not_equal(s21_decimal a, s21_decimal b);

#endif  // COMPARE_FUNC_H_
