#include "s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int status = CALC_ERROR;
  if (result) {
    status = OK;
    s21_set_zero_full_decimal(result);
    int scale = s21_get_scale(&value);
    int sign = s21_get_sign(value);

    if (scale) {
      for (int i = 0; i < scale; i++) {
        s21_divide_by_10(&value);
      }

      *result = value;

      if (sign) {
        s21_set_sign(result);
      }

      s21_set_scale(result, 0);

    } else {
      s21_copy_decimal(value, result);
    }
  }
  return status;
}
