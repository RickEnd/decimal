#include "s21_decimal.h"

void s21_set_bit_decimal(s21_decimal *a, int value) {
  int mask = 1u << value % 32;
  a->bits[value / 32] |= mask;
}

int s21_get_bit_decimal(s21_decimal *a, int value) {
  int mask = 1u << value % 32;
  return (a->bits[value / 32] & mask) != 0;
}

void s21_set_zero_decimal(s21_decimal *a, int value) {
  int mask = ~(1u << value % 32);
  a->bits[value / 32] &= mask;
}

void s21_set_sign(s21_decimal *a) { s21_set_bit_decimal(a, 127); }

void s21_clear_sign(s21_decimal *a) { s21_set_zero_decimal(a, 127); }

int s21_get_scale(s21_decimal *a) {
  int mask = 31u << 16;  // 5 битов установленных в 1 сдвигаются вправо на 16
  return (a->bits[SCALE] & mask) >> 16;
}

void s21_set_scale(s21_decimal *value, int scale) {
  int sign = s21_get_sign(*value);

  value->bits[3] = scale;
  value->bits[3] <<= 16;

  if (sign == 1) {
    s21_set_sign(value);
  }
}

void s21_set_zero_full_decimal(s21_decimal *a) {
  if (a) {
    for (int i = 0; i < 4; i++) {
      a->bits[i] = 0;
    }
  }
}

int s21_get_sign(s21_decimal value) { return s21_get_bit_decimal(&value, 127); }

void s21_copy_decimal(s21_decimal value, s21_decimal *result) {
  for (int i = 0; i < 4; i++) {
    result->bits[i] = value.bits[i];
  }
}

unsigned int s21_divide_by_10(s21_decimal *number) {
  int buffer = 0;
  int scale_of_number = s21_get_scale(number);
  s21_decimal result = {{0, 0, 0, 0}};

  int highest_bit_position = s21_get_highest_bit(*number);

  for (int i = 0; i < highest_bit_position + 2; i++) {
    if (buffer >= 10) {
      // Записываем 1 в результат
      s21_shift_left(&result);
      s21_methods_set_bit(&result.bits[LOW], 0, 1);

      // Вычитаем 1010 из накопленных битов
      buffer = buffer - 10;

      // Берём ещё бит
      int new_bit = s21_methods_get_bit(*number, highest_bit_position - i);
      buffer = buffer << 1;
      s21_methods_set_bit(&buffer, 0, new_bit);
    } else {
      // Записываем 0 в результат
      s21_shift_left(&result);
      s21_methods_set_bit(&result.bits[LOW], 0, 0);

      // Берём ещё бит
      int new_bit = s21_methods_get_bit(*number, highest_bit_position - i);
      buffer = buffer << 1;
      s21_methods_set_bit(&buffer, 0, new_bit);
    }
  }

  buffer = buffer >> 1;
  *number = result;
  s21_set_scale(number, scale_of_number);

  return buffer;
}

void s21_shift_left(s21_decimal *number) {
  int low_last_bit = s21_methods_get_bit(*number, 31);
  int mid_last_bit = s21_methods_get_bit(*number, 63);

  number->bits[LOW] <<= 1;
  number->bits[MID] <<= 1;
  number->bits[HIGH] <<= 1;

  s21_methods_set_bit(&number->bits[MID], 0, low_last_bit);
  s21_methods_set_bit(&number->bits[HIGH], 0, mid_last_bit);
}

int s21_get_highest_bit(s21_decimal number) {
  int bit_position = -1;

  for (int i = 0; i < 96 && bit_position == -1; i++) {
    if (s21_methods_get_bit(number, (95 - i)) == 1) {
      bit_position = (95 - i);
    }
  }

  return bit_position;
}

void s21_methods_set_bit(int *source_number, int bit_position, int bit) {
  unsigned int mask = 1;
  mask <<= bit_position;

  if (bit == 0) {
    mask = ~mask;
    *source_number &= mask;
  }

  if (bit == 1) {
    *source_number |= mask;
  }
}

int s21_methods_get_bit(s21_decimal number, int bit_position) {
  int bit_number = bit_position / 32;
  bit_position = bit_position % 32;
  int bit = (int)((number.bits[bit_number] >> bit_position) & 1u);

  return bit;
}