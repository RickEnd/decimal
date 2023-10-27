#ifndef C5_S21_DECIMAL_ARITHMETIC_SUPPORT_FUNC_H
#define C5_S21_DECIMAL_ARITHMETIC_SUPPORT_FUNC_H

#include "arithmetic.h"
// add
char s21_summator(char value_1, char value_2, char *carry);
int s21_add_mantissa_big(s21_bigdecimal value_1, s21_bigdecimal value_2,
                         s21_bigdecimal *result);
// mul
int s21_scale_increase_big(s21_bigdecimal *value);
int s21_mul_mantissa_10_big(s21_bigdecimal *value);
// SUB
int s21_sub_mantissa_big(s21_bigdecimal value_1, s21_bigdecimal value_2,
                         s21_bigdecimal *result);
// UTILITS
int s21_get_bit_big(s21_bigdecimal decl, int index);
void s21_set_bit_big(s21_bigdecimal *decl, int index, int bit);
int s21_get_bit(s21_decimal decl, int index);
void s21_set_bit(s21_decimal *decl, int index, int bit);
int s21_unzero_decimal(s21_decimal value);
int s21_unzero_decimal_big(s21_bigdecimal value);
void set_scale_big(int scale, s21_bigdecimal *dst);
int get_scale_big(s21_bigdecimal src);
int shift_decimal_big(s21_bigdecimal *deci, int shift);
void arith_set_scale(int scale, s21_decimal *dst);
int arith_get_scale(s21_decimal src);
int shift_decimal(s21_decimal *deci, int shift);
void print_bigdec(s21_bigdecimal decl);
void print_dec(s21_decimal decl);
s21_decimal set_decimal(const char *hex, int scale, int sign);
void s21_invert_mantissa_big(s21_bigdecimal *value);
s21_bigdecimal s21_to_big(s21_decimal src);
int s21_to_simple_dec(s21_bigdecimal src, s21_decimal *res);
int s21_scale_decrease_big(s21_bigdecimal *src);
s21_bigdecimal s21_div_mantissa_10_big(s21_bigdecimal *src);
int unshift_decimal_big(s21_bigdecimal *deci, int unshift);
int s21_divider_big(s21_bigdecimal value_1, s21_bigdecimal value_2);
s21_bigdecimal s21_div_mantissa_big(s21_bigdecimal value_1,
                                    s21_bigdecimal value_2,
                                    s21_bigdecimal *result);
int s21_mul_mantissa_big(s21_bigdecimal value_1, s21_bigdecimal value_2,
                         s21_bigdecimal *result);
int s21_divider(s21_decimal value_1, s21_decimal value_2);
s21_decimal s21_div_mantissa_10(s21_decimal *src);
int s21_sub_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result);
int s21_add_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result);
void s21_invert_mantissa(s21_decimal *value);
void s21_norm_decimal(s21_decimal *src);

#endif  // C5_S21_DECIMAL_ARITHMETIC_SUPPORT_FUNC_H
