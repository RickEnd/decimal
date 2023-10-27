#include "core.h"

#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  if (dst == NULL) {
    return CONV_ERROR;
  }
  s21_decimal tmp = {0};
  set_sign(&tmp, get_sign(src));
  tmp.bits[0] = remove_sign(src);
  *dst = tmp;
  return OK;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  if (dst == NULL) {
    return CONV_ERROR;
  }
  int sign = get_sign(src);
  // if (src < 0) src = -src;
  src = fabsf(src);
  if (src > 79228162514264337593543950336.0) return CONV_ERROR;
  if (src < 1e-28) {
    dst->bits[0] = 0;
    return CONV_ERROR;
  }
  s21_decimal tmp = {0};
  char buf[128];
  snprintf(buf, 127, "%.6f", src);

  char *dot = strchr(buf, '.');
  char *zero = dot + 6;
  int trail_zero = 0;
  while (*zero == '0') {
    trail_zero++;
    zero--;
  }
  int lenfract = 6 - trail_zero;
  long double dtmp = atof(buf);
  dtmp *= pow(10, lenfract);
  dtmp = (double)truncl(dtmp);

  int ind = 0;
  while (dtmp >= 1) {
    long double b = fmodl(dtmp, 2);
    b = round(b);
    int ib = (int)b;

    if (ib) {
      set_bit(&tmp.bits[ind / 32], ind % 32, 1);
    }

    dtmp /= 2.0;
    dtmp = truncl(dtmp);
    ind++;
  }

  set_sign(&tmp, sign);
  set_scale(lenfract, &tmp);
  *dst = tmp;
  return OK;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (dst == NULL) {
    return CONV_ERROR;
  }
  int scale = get_scale(src);
  if (scale > 28) {
    return CONV_ERROR;
  }

  int sign_res = get_sign_decimal(src);
  set_sign(&src, PLUS);
  set_scale(0, &src);
  // s21_decimal tmp = {10, 0, 0, 0};
  for (int i = 0; i < scale; i++) {
    // s21_div_simple(src, tmp, &src);
    s21_div_mantissa_10(&src);
  }

  long ltmp = src.bits[0];
  if (src.bits[1] || src.bits[2]) {
    return CONV_ERROR;
  }
  if (get_bit(src.bits[0], 31) == 1) {
    return CONV_ERROR;
  }

  *dst = ltmp;
  *dst = sign_res == MINUS ? -*dst : *dst;
  return OK;
}

int shift_decimal_right(s21_decimal *deci, int shift) {
  int res = 0;
  int unzero = s21_unzero_decimal(*deci);
  if ((unzero - shift) < 0)
    res = 1;
  else {
    while (shift > 0) {
      int carry = s21_get_bit(*deci, 64);
      deci->bits[2] = deci->bits[2] >> 1;
      int carry_bit = s21_get_bit(*deci, 32);
      deci->bits[1] = deci->bits[1] >> 1;
      if (carry) s21_set_bit(deci, 63, 1);
      deci->bits[0] = deci->bits[0] << 1;
      if (carry_bit) s21_set_bit(deci, 31, 1);
      shift--;
    }
  }
  return res;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (dst == NULL) {
    return CONV_ERROR;
  }
  int scale = get_scale(src);
  if (scale > 28) {
    return CONV_ERROR;
  }

  long double tmp_result = 0;

  for (int i = 0; i < 96; i++) {
    int bit = get_bit(src.bits[i / 32], i % 32);

    if (bit) tmp_result += powl(2, i);
  }

  tmp_result /= powl(10, scale);
  *dst = (float)tmp_result;
  if (get_sign_decimal(src) == MINUS) {
    *dst = -*dst;
  }
  return OK;
}