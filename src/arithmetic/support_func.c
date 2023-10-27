#include "support_func.h"

#include "../s21_decimal.h"

int s21_add_mantissa_big(s21_bigdecimal value_1, s21_bigdecimal value_2,
                         s21_bigdecimal *result) {
  char carry = 0;
  for (int i = 0; i < 192; i++) {
    s21_set_bit_big(result, i,
                    s21_summator(s21_get_bit_big(value_1, i),
                                 s21_get_bit_big(value_2, i), &carry));
  }
  return (int)carry;
}

int s21_add_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  char carry = 0;
  for (int i = 0; i < 96; i++) {
    s21_set_bit(
        result, i,
        s21_summator(s21_get_bit(value_1, i), s21_get_bit(value_2, i), &carry));
  }
  return (int)carry;
}

char s21_summator(char value_1, char value_2, char *carry) {
  char per = *carry;
  *carry = (value_1 & value_2) | ((value_1 ^ value_2) & per);
  return (value_1 ^ value_2) ^ per;
}

// mul

int s21_scale_increase_big(s21_bigdecimal *value) {
  int res = 0;
  int scale = get_scale_big(*value);
  if (scale < 48) {
    res = s21_mul_mantissa_10_big(value);
    set_scale_big(scale + 1, value);
  } else {
    res = 1;
  }
  return res;
}

int s21_mul_mantissa_10_big(s21_bigdecimal *value) {
  int res = 0;
  s21_bigdecimal shift_one = *value;
  s21_bigdecimal shift_three = *value;
  if (!shift_decimal_big(&shift_one, 1) &&
      !shift_decimal_big(&shift_three, 3)) {
    res = s21_add_mantissa_big(shift_one, shift_three, value);
  } else {
    res = 1;
  }
  return res;
}

int s21_mul_mantissa_big(s21_bigdecimal value_1, s21_bigdecimal value_2,
                         s21_bigdecimal *result) {
  int res = 0;
  if (s21_unzero_decimal_big(value_1) + s21_unzero_decimal_big(value_2) > 192)
    res = 1;
  else {
    for (int i = 0; i <= s21_unzero_decimal_big(value_1); i++) {
      if (s21_get_bit_big(value_1, i)) {
        s21_bigdecimal shifted_2 = value_2;
        shift_decimal_big(&shifted_2, i);
        res = s21_add_mantissa_big(*result, shifted_2, result);
        if (res) break;
      }
    }
  }
  return res;
}

// SUB

int s21_sub_mantissa_big(s21_bigdecimal value_1, s21_bigdecimal value_2,
                         s21_bigdecimal *result) {
  s21_bigdecimal invert_val_2 = value_2;
  int res = 0;
  s21_invert_mantissa_big(&invert_val_2);
  s21_bigdecimal one = {{1, 0, 0, 0, 0, 0, 0}};
  s21_add_mantissa_big(invert_val_2, one, &invert_val_2);
  res = s21_add_mantissa_big(value_1, invert_val_2, result);
  if (!res) {
    s21_invert_mantissa_big(result);
    s21_add_mantissa_big(*result, one, result);
  }
  return res;
}

int s21_sub_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  s21_decimal invert_val_2 = value_2;
  int res = 0;
  s21_invert_mantissa(&invert_val_2);

  s21_decimal one = {{1, 0, 0, 0}};
  s21_add_mantissa(invert_val_2, one, &invert_val_2);
  res = s21_add_mantissa(value_1, invert_val_2, result);
  if (!res) {
    s21_invert_mantissa(result);
    s21_add_mantissa(*result, one, result);
  }
  return res;
}

// UTILITS

int s21_get_bit_big(s21_bigdecimal decl, int index) {
  int num_int = index / 32;
  int num_bit = index % 32;
  return (decl.bits[num_int] & (1u << num_bit)) >> num_bit;
}

void s21_set_bit_big(s21_bigdecimal *decl, int index, int bit) {
  int num_int = index / 32;
  int num_bit = index % 32;
  if (bit) {
    decl->bits[num_int] |= 1 << num_bit;
  } else {
    decl->bits[num_int] &= ~(1 << num_bit);
  }
}

int s21_get_bit(s21_decimal decl, int index) {
  int num_int = index / 32;
  int num_bit = index % 32;
  return (decl.bits[num_int] & (1u << num_bit)) >> num_bit;
}

void s21_set_bit(s21_decimal *decl, int index, int bit) {
  int num_int = index / 32;
  int num_bit = index % 32;
  if (bit) {
    decl->bits[num_int] |= 1 << num_bit;
  } else {
    decl->bits[num_int] &= ~(1 << num_bit);
  }
}

int s21_unzero_decimal(s21_decimal value) {
  int bit = 95;
  while (!s21_get_bit(value, bit) && bit != -1) bit--;
  return bit + 1;
}

int s21_unzero_decimal_big(s21_bigdecimal value) {
  int bit = 191;
  while (!s21_get_bit_big(value, bit) && bit != -1) bit--;
  return bit + 1;
}

void set_scale_big(int scale, s21_bigdecimal *dst) {
  int sign = s21_get_bit_big(*dst, 223);
  dst->bits[6] = scale << 16;
  s21_set_bit_big(dst, 223, sign);
}

int get_scale_big(s21_bigdecimal src) {
  s21_set_bit_big(&src, 223, 0);
  int scale = src.bits[6] >> 16;
  scale &= (1 << 8) - 1;
  return scale;
}

int shift_decimal_big(s21_bigdecimal *deci, int shift) {
  int res = 0;

  int unzero = s21_unzero_decimal_big(*deci);
  if ((unzero + shift) > 192)
    res = 1;
  else {
    while (shift > 0) {
      int carry[7] = {0, 0, 0, 0, 0, 0, 0};
      for (int i = 31; i < 192; i += 32)
        carry[(i / 32) + 1] = s21_get_bit_big(*deci, i);
      for (int i = 31; i < 192; i += 32) {
        deci->bits[i / 32] = deci->bits[i / 32] << 1;
        s21_set_bit_big(deci, i - 31, carry[i / 32]);
      }
      shift--;
    }
  }
  return res;
}

void arith_set_scale(int scale, s21_decimal *dst) {
  int sign = s21_get_bit(*dst, 127);
  dst->bits[3] = scale << 16;
  s21_set_bit(dst, 127, sign);
}

int arith_get_scale(s21_decimal src) {
  s21_set_bit(&src, 127, 0);
  int scale = src.bits[3] >> 16;
  scale &= (1 << 8) - 1;
  return scale;
}

int shift_decimal(s21_decimal *deci, int shift) {
  int res = 0;
  int unzero = s21_unzero_decimal(*deci);
  if ((unzero + shift) > 96)
    res = 1;
  else {
    while (shift > 0) {
      int carry = s21_get_bit(*deci, 31);
      deci->bits[0] = deci->bits[0] << 1;
      int carry_bit = s21_get_bit(*deci, 63);
      deci->bits[1] = deci->bits[1] << 1;
      if (carry) s21_set_bit(deci, 32, 1);
      deci->bits[2] = deci->bits[2] << 1;
      if (carry_bit) s21_set_bit(deci, 64, 1);
      shift--;
    }
  }
  return res;
}
// For see bits in decimal and bigdecimal !!

// void print_bigdec(s21_bigdecimal decl) {
//   for (int i = 223; i >= 0; i--) {
//     printf("%d", s21_get_bit_big(decl, i));
//     if (i % 32 == 0) {
//       printf(" ");
//     }
//   }
//   printf("\n");
// }

// void print_dec(s21_decimal decl) {
//   for (int i = 127; i >= 0; i--) {
//     printf("%d", s21_get_bit(decl, i));
//     if (i % 32 == 0) {
//       printf(" ");
//     }
//   }
//   printf("\n");
// }

s21_decimal set_decimal(const char *hex, int scale, int sign) {
  s21_decimal res = {{0, 0, 0, 0}};
  char hexadec[25] = {0};
  for (int i = 0; i < 25; i++) {
    hexadec[i] = hex[i];
  }

  if (scale >= 0 && scale < 29) {
    arith_set_scale(scale, &res);
  }
  if (sign) s21_set_bit(&res, 127, 1);
  int bit = 0;
  for (int i = 23; i >= 0; i--) {
    if (hexadec[i] > 47 && hexadec[i] < 58)
      hexadec[i] -= 48;
    else if (hexadec[i] > 64 && hexadec[i] < 71)
      hexadec[i] -= 55;
    else if (hexadec[i] > 96 && hexadec[i] < 103)
      hexadec[i] -= 87;
    for (int j = 0; j < 4; j++, bit++) {
      s21_set_bit(&res, bit, hexadec[i] % 2);
      hexadec[i] /= 2;
    }
  }
  return res;
}

void s21_invert_mantissa_big(s21_bigdecimal *value) {
  for (int i = 0; i < 7; i++) value->bits[i] = ~value->bits[i];
}

void s21_invert_mantissa(s21_decimal *value) {
  for (int i = 0; i < 4; i++) value->bits[i] = ~value->bits[i];
}

s21_bigdecimal s21_to_big(s21_decimal src) {
  s21_bigdecimal res = {0};
  for (int i = 0; i < 3; i++) res.bits[i] = src.bits[i];
  res.bits[6] = src.bits[3];
  return res;
}

int s21_to_simple_dec(s21_bigdecimal src, s21_decimal *res) {
  int result = 0;
  s21_bigdecimal carry = {{0, 0, 0, 0, 0, 0, 0}};
  while (get_scale_big(src) > 28 || src.bits[5] != 0 || src.bits[4] != 0 ||
         src.bits[3] != 0) {
    if (get_scale_big(src) < 30) {
      s21_bigdecimal temp = {{0, 0, 0, 0, 0, 0, 0}};
      for (int i = 0; i < 7; i++) temp.bits[i] = src.bits[i];
      carry = s21_div_mantissa_10_big(&temp);
    }
    if (s21_scale_decrease_big(&src)) {
      result = 1;
      break;
    }
  }
  if (!result) {
    s21_bigdecimal temp = {{0, 0, 0, 0, 0, 0, 0}};
    for (int i = 0; i < 7; i++) temp.bits[i] = src.bits[i];
    s21_bigdecimal last_digit = s21_div_mantissa_10_big(&temp);
    s21_bigdecimal one = {{1, 0, 0, 0, 0, 0, 0}};
    if (last_digit.bits[0] % 2 == 1) {
      if (carry.bits[0] >= 5) {
        s21_add_mantissa_big(src, one, &src);
      }
    } else {
      if (carry.bits[0] > 5) {
        s21_add_mantissa_big(src, one, &src);
      }
    }
    if (s21_unzero_decimal_big(src) <= 96) {
      for (int i = 0; i < 3; i++) res->bits[i] = src.bits[i];
      res->bits[3] = src.bits[6];
    } else {
      result = 1;
      for (int i = 0; i < 4; i++) res->bits[i] = 0;
    }
  } else {
    for (int i = 0; i < 4; i++) res->bits[i] = 0;
  }
  return result;
}

int s21_scale_decrease_big(s21_bigdecimal *src) {
  int res = 0;
  int scale = get_scale_big(*src);
  if (scale == 0)
    res = 1;
  else {
    s21_div_mantissa_10_big(src);
    set_scale_big(scale - 1, src);
  }
  return res;
}

int s21_scale_decrease(s21_decimal *src) {
  int res = 0;
  int scale = arith_get_scale(*src);
  if (scale == 0)
    res = 1;
  else {
    s21_div_mantissa_10(src);
    arith_set_scale(scale - 1, src);
  }
  return res;
}

s21_bigdecimal s21_div_mantissa_10_big(s21_bigdecimal *src) {
  s21_bigdecimal res = {0};
  s21_bigdecimal ten = {{10, 0, 0, 0, 0, 0, 0}};
  s21_bigdecimal tmp = *src;

  int unzero = s21_unzero_decimal_big(tmp);
  for (int i = 0; i <= unzero - 4; i++) {
    s21_bigdecimal tmp_ten = ten;
    shift_decimal_big(&tmp_ten, unzero - 4 - i);
    if (s21_divider_big(tmp, tmp_ten)) {
      s21_set_bit_big(&res, 0, 1);
      s21_sub_mantissa_big(tmp, tmp_ten, &tmp);
    }
    if (i < unzero - 4) shift_decimal_big(&res, 1);
  }
  *src = res;
  return tmp;
}

s21_decimal s21_div_mantissa_10(s21_decimal *src) {
  s21_decimal res = {0};
  s21_decimal ten = {{10, 0, 0, 0}};
  s21_decimal tmp = *src;

  int unzero = s21_unzero_decimal(tmp);
  for (int i = 0; i <= unzero - 4; i++) {
    s21_decimal tmp_ten = ten;
    shift_decimal(&tmp_ten, unzero - 4 - i);
    if (s21_divider(tmp, tmp_ten)) {
      s21_set_bit(&res, 0, 1);
      s21_sub_mantissa(tmp, tmp_ten, &tmp);
    }
    if (i < unzero - 4) shift_decimal(&res, 1);
  }
  *src = res;
  return tmp;
}

void s21_norm_decimal(s21_decimal *src) {
  s21_decimal tmp = *src;
  while (s21_unzero_decimal(s21_div_mantissa_10(&tmp)) == 0)
    if (s21_scale_decrease(src)) break;
  if (s21_unzero_decimal(*src) == 0) s21_set_bit(src, 127, 0);
}

s21_bigdecimal s21_div_mantissa_big(s21_bigdecimal value_1,
                                    s21_bigdecimal value_2,
                                    s21_bigdecimal *result) {
  s21_bigdecimal tmp_val1 = value_1;

  int unzero_val1 = s21_unzero_decimal_big(value_1);
  int unzero_val2 = s21_unzero_decimal_big(value_2);
  for (int i = 0; i <= unzero_val1 - unzero_val2; i++) {
    s21_bigdecimal tmp_val2 = value_2;
    shift_decimal_big(&tmp_val2, unzero_val1 - unzero_val2 - i);
    if (s21_divider_big(tmp_val1, tmp_val2)) {
      s21_set_bit_big(result, 0, 1);
      s21_sub_mantissa_big(tmp_val1, tmp_val2, &tmp_val1);
    }
    if (i < unzero_val1 - unzero_val2) shift_decimal_big(result, 1);
  }
  return tmp_val1;
}

int s21_divider_big(s21_bigdecimal value_1, s21_bigdecimal value_2) {
  s21_bigdecimal invert_val_2 = value_2;
  int res = 0;
  s21_invert_mantissa_big(&invert_val_2);
  s21_bigdecimal one = {{1, 0, 0, 0, 0, 0, 0}};
  s21_add_mantissa_big(invert_val_2, one, &invert_val_2);
  s21_bigdecimal trash = {0};
  res = s21_add_mantissa_big(value_1, invert_val_2, &trash);
  return res;
}

int s21_divider(s21_decimal value_1, s21_decimal value_2) {
  s21_decimal invert_val_2 = value_2;
  int res = 0;
  s21_invert_mantissa(&invert_val_2);
  s21_decimal one = {{1, 0, 0, 0}};
  s21_add_mantissa(invert_val_2, one, &invert_val_2);
  s21_decimal trash = {0};
  res = s21_add_mantissa(value_1, invert_val_2, &trash);
  return res;
}
