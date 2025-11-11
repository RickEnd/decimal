#ifndef S21_DECIMAL_H_
#define S21_DECIMAL_H_

#include <math.h>
#include <stdio.h>

#include "../s21_decimal.h"

enum bits { LOW, MID, HIGH, SCALE };

// Блок вспомогательных функций
void s21_set_bit_decimal(s21_decimal *a, int value);
int s21_get_bit_decimal(s21_decimal *a, int value);
void s21_set_zero_decimal(s21_decimal *a, int value);
void s21_set_sign(s21_decimal *a);
void s21_clear_sign(s21_decimal *a);
int s21_get_scale(s21_decimal *a);
void s21_set_zero_full_decimal(s21_decimal *a);
void s21_set_scale(s21_decimal *value, int scale);
int s21_get_sign(s21_decimal value);
void s21_copy_decimal(s21_decimal value, s21_decimal *result);
unsigned int s21_divide_by_10(s21_decimal *number);
void s21_shift_left(s21_decimal *number);
int s21_get_highest_bit(s21_decimal number);
void s21_methods_set_bit(int *source_number, int bit_position, int bit);
int s21_methods_get_bit(s21_decimal number, int bit_position);

#endif  // S21_DECIMAL_H_
