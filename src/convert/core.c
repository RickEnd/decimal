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
  if (src < 0) src = -src;
  if (src > 79228162514264337593543950336.0) return CONV_ERROR;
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
  double dtmp = atof(buf);
  dtmp *= pow(10, lenfract);
  dtmp = (double)truncl(dtmp);

  int ind = 0;
  while (dtmp >= 1) {
    double b = fmodl(dtmp, 2);
    b = round(b);
    int ib = (int)b;

    if (ib) {
      set_bit(&tmp.bits[ind / 32], ind % 32, 1);
    }

    dtmp /= 2.0;
    dtmp = trunc(dtmp);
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

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (dst == NULL) {
    return CONV_ERROR;
  }
  int scale = get_scale(src);
  if (scale > 28) {
    return CONV_ERROR;
  }

  int sign_res = get_sign_decimal(src);
  set_sign(&src, PLUS);
  s21_decimal tmp_int = src;
  set_scale(0, &tmp_int);
  for (int i = 0; i < scale; i++) {
    s21_div_mantissa_10(&tmp_int);
  }
  s21_decimal tmp_fract;
  s21_sub(src, tmp_int, &tmp_fract);

  double tmp_dint = 0;
  double tmp_dfract = 0;

  for (int i = 0; i < 95; i++) {
    int bit_i = get_bit(tmp_int.bits[i / 32], i % 32);
    int bit_f = get_bit(tmp_fract.bits[i / 32], i % 32);

    if (bit_i) tmp_dint += pow(2, i);
    if (bit_f) tmp_dfract += pow(2, i);
  }

  double tmp_full = tmp_dint + tmp_dfract / pow(10, scale);
  *dst = (float)tmp_full;
  if (sign_res == MINUS) {
    *dst = -*dst;
  }
  return OK;
}
