#include "common.h"

#include "stdio.h"

int get_scale(s21_decimal src) {
  int scale = src.bits[3] >> 16;
  scale &= (1 << 8) - 1;
  return scale;
}

void set_scale(int scale, s21_decimal *dst) {
  place_bits(scale, 8, &(dst->bits[3]), 23);
}

void set_sign(s21_decimal *dst, int sign) {
  set_bit(&(dst->bits[3]), 31, sign);
}

int get_sign_decimal(s21_decimal src) {
  return is_bit_set(src.bits[3], 31) ? MINUS : PLUS;
}

// void flip_decimal(s21_decimal *src) {
//   int tmp = src->bits[0];
//   src->bits[0] = src->bits[2];
//   src->bits[2] = tmp;
// }

void set_bit(int *num, int pos, int bit) {
  if (bit) {
    *num |= 1 << pos;
  } else {
    *num &= ~(1 << pos);
  }
}

int is_bit_set(int num, int pos) { return num & 1 << pos; }

int get_bit(int num, int pos) { return is_bit_set(num, pos) ? 1 : 0; }

int get_sign(int src) { return src < 0 ? MINUS : PLUS; }

// int get_sign_float(float src) { return get_sign((int)src); }

int remove_sign(int src) { return src < 0 ? -src : src; }

void place_bits(int src, int n, int *dst, int pos) {
  for (int i = n - 1; i >= 0; i--) {
    int bit = get_bit(src, i);
    set_bit(dst, pos--, bit);
  }
}

// void print_decimal_byte(s21_decimal src) {
//   int bit;
//   C_BLACK;
//   for (int i = 0; i < 4; i++) {
//     for (int j = 31; j >= 0; j--) {
//       bit = get_bit(src.bits[i], j);
//       if (bit) {
//         B_GREEN;
//       } else {
//         B_RED;
//       }
//       printf("%3d", bit);
//     }
//     RESET;
//     C_BLACK;
//     printf("\n");
//   }
//   RESET;

//   for (int i = 31; i >= 0; i--) {
//     printf("%3d", i);
//   }
//   printf("\n");
// }

int s21_mul10(s21_decimal *a) {
  unsigned long int ac;
  unsigned int cr;

  ac = a->bits[0];
  ac *= 10;
  a->bits[0] = ac % 0xFFFFFFFF;
  cr = (unsigned int)(ac / 0xFFFFFFFF);

  ac = a->bits[1] + cr;
  ac *= 10;
  a->bits[1] = ac % 0xFFFFFFFF;
  cr = (unsigned int)(ac / 0xFFFFFFFF);

  ac = a->bits[2] + cr;
  ac *= 10;
  a->bits[2] = ac % 0xFFFFFFFF;
  cr = (unsigned int)(ac / 0xFFFFFFFF);
  return (int)cr;
}

int translation(s21_decimal *val_a, s21_decimal *val_b) {
  int res = 0;
  while (get_scale(*val_a) != get_scale(*val_b)) {
    if (get_scale(*val_a) > get_scale(*val_b)) {
      if (!s21_mul10(val_b))
        set_scale(get_scale(*val_b) + 1, val_b);
      else {
        res = 2;
        break;
      }
    }
    if (get_scale(*val_a) < get_scale(*val_b)) {
      if (!s21_mul10(val_a))
        set_scale(get_scale(*val_a) + 1, val_a);
      else {
        res = 1;
        break;
      }
    }
  }
  return res;
}