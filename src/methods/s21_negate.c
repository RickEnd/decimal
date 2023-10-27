#include "s21_decimal.h"

int s21_negate(s21_decimal value, s21_decimal *result) {
  int status = CALC_ERROR;
  if (result) {
    status = OK;
    s21_set_zero_full_decimal(result);

    result->bits[LOW] = value.bits[LOW];
    result->bits[MID] = value.bits[MID];
    result->bits[HIGH] = value.bits[HIGH];
    result->bits[SCALE] = value.bits[SCALE];

    int sign = s21_get_bit_decimal(result, 127);
    if (sign == 0) {
      s21_set_sign(result);
    } else {
      s21_clear_sign(result);
    }
  }
  return status;
}