#include "arithmetic.h"
#include "support_func.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 0;
  s21_bigdecimal val_1 = s21_to_big(value_1);
  s21_bigdecimal val_2 = s21_to_big(value_2);
  s21_bigdecimal big_res = {{0, 0, 0, 0, 0, 0, 0}};
  int sign_1 = s21_get_bit_big(val_1, 223);
  int sign_2 = s21_get_bit_big(val_2, 223);
  int scale_1 = get_scale_big(val_1);
  int scale_2 = get_scale_big(val_2);
  if (scale_1 != scale_2) {
    while (scale_1 > scale_2) {
      s21_scale_increase_big(&val_2);
      scale_2 = get_scale_big(val_2);
    };
    while (scale_2 > scale_1) {
      s21_scale_increase_big(&val_1);
      scale_1 = get_scale_big(val_1);
    };
  }

  if (sign_1 == sign_2) {
    s21_add_mantissa_big(val_1, val_2, &big_res);
    s21_set_bit_big(&big_res, 223, sign_1);
  } else {
    int carry = s21_sub_mantissa_big(val_1, val_2, &big_res);
    s21_set_bit_big(&big_res, 223, carry ? sign_1 : !sign_1);
  }
  set_scale_big(scale_1, &big_res);

  res = s21_to_simple_dec(big_res, result);
  // TODO ADD NORMALISE
  if (res) res += s21_get_bit_big(big_res, 223);
  s21_norm_decimal(result);
  return res;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 0;
  s21_bigdecimal val_1 = s21_to_big(value_1);
  s21_bigdecimal val_2 = s21_to_big(value_2);
  s21_bigdecimal big_res = {{0, 0, 0, 0, 0, 0, 0}};
  int sign_1 = s21_get_bit_big(val_1, 223);
  int sign_2 = s21_get_bit_big(val_2, 223);
  int scale_1 = get_scale_big(val_1);
  int scale_2 = get_scale_big(val_2);
  if (scale_1 != scale_2) {
    while (scale_1 > scale_2) {
      s21_scale_increase_big(&val_2);
      scale_2 = get_scale_big(val_2);
    };
    while (scale_2 > scale_1) {
      s21_scale_increase_big(&val_1);
      scale_1 = get_scale_big(val_1);
    };
  }

  if (sign_1 == sign_2) {
    int carry = s21_sub_mantissa_big(val_1, val_2, &big_res);
    s21_set_bit_big(&big_res, 223, carry ? sign_1 : !sign_1);
  } else {
    s21_add_mantissa_big(val_1, val_2, &big_res);
    s21_set_bit_big(&big_res, 223, sign_1);
  }
  set_scale_big(scale_1, &big_res);
  res = s21_to_simple_dec(big_res, result);

  if (res) res += s21_get_bit_big(big_res, 223);
  // TODO ADD NORMALISE
  s21_norm_decimal(result);
  return res;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 0;
  s21_bigdecimal val_1 = s21_to_big(value_1);
  s21_bigdecimal val_2 = s21_to_big(value_2);
  s21_bigdecimal big_res = {{0, 0, 0, 0, 0, 0, 0}};
  int sign_1 = s21_get_bit_big(val_1, 223);
  int sign_2 = s21_get_bit_big(val_2, 223);
  int scale_1 = get_scale_big(val_1);
  int scale_2 = get_scale_big(val_2);
  int scale_res = scale_1 + scale_2;
  //   if (scale_1 != scale_2) {
  //     while (scale_1 > scale_2) {
  //       s21_scale_increase_big(&val_2);
  //       scale_2 = get_scale_big(val_2);
  //     };
  //     while (scale_2 > scale_1) {
  //       s21_scale_increase_big(&val_1);
  //       scale_1 = get_scale_big(val_1);
  //     };
  //   }

  s21_mul_mantissa_big(val_1, val_2, &big_res);
  set_scale_big(scale_res, &big_res);
  s21_set_bit_big(&big_res, 223, sign_1 == sign_2 ? 0 : 1);
  res = s21_to_simple_dec(big_res, result);
  // TODO ADD NORMALISE
  if (res) res += s21_get_bit_big(big_res, 223);
  s21_norm_decimal(result);
  return res;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int res = 0;
  s21_bigdecimal val_1 = s21_to_big(value_1);
  s21_bigdecimal val_2 = s21_to_big(value_2);
  s21_bigdecimal big_res = {{0, 0, 0, 0, 0, 0, 0}};
  if (s21_unzero_decimal_big(val_2) == 0)
    res = 3;
  else {
    int sign_1 = s21_get_bit_big(val_1, 223);
    int sign_2 = s21_get_bit_big(val_2, 223);
    int scale_1 = get_scale_big(val_1);
    int scale_2 = get_scale_big(val_2);
    s21_bigdecimal val_1_tmp = val_1;
    while (scale_1 - scale_2 < 28 && !s21_scale_increase_big(&val_1_tmp)) {
      // printf("scale increase = %d\n", s21_scale_increase_big(&val_1));
      s21_scale_increase_big(&val_1);
      scale_1 = get_scale_big(val_1);
    };
    int scale_res = scale_1 - scale_2;
    s21_div_mantissa_big(val_1, val_2, &big_res);
    // if (scale_res < 0) {
    //   set_scale_big(-scale_res, &big_res);
    //   while (scale_res < 0) {
    //     s21_mul_mantissa_10_big(&big_res);
    //     scale_res++;
    //   }
    // } else
    set_scale_big(scale_res, &big_res);

    s21_set_bit_big(&big_res, 223, sign_1 == sign_2 ? 0 : 1);
    res = s21_to_simple_dec(big_res, result);
    if (res) res += s21_get_bit_big(big_res, 223);
    // TODO ADD NORMALISE
    s21_norm_decimal(result);
  }
  return res;
}