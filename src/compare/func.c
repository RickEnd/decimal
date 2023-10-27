#include "func.h"

// void get_sign(s21_decimal *a, s21_decimal *b, int *signA, int *signB) {
//   *signA = (a->bits[3] & (1 << 31)) ? (-1) : 1;
//   *signB = (b->bits[3] & (1 << 31)) ? (-1) : 1;
// }

// void get_degree(s21_decimal *a, s21_decimal *b, int *scaleA, int *scaleB) {
//   *scaleA = (a->bits[3] >> 16) & 0x000000FF;
//   *scaleB = (b->bits[3] >> 16) & 0x000000FF;
// }

int s21_is_less(s21_decimal a, s21_decimal b) {
  int signA = get_sign_decimal(a);
  int signB = get_sign_decimal(b);

  int res = 0;
  if (signA == MINUS && signB == PLUS)
    res = 1;
  else if (signA == signB) {
    int res_trans = translation(&a, &b);
    if (res_trans == 2)
      res = 1;
    else if (res_trans == 1)
      res = 0;
    else if (signA) {
      if ((unsigned int)a.bits[2] > (unsigned int)b.bits[2])
        res = 1;
      else if ((unsigned int)a.bits[1] > (unsigned int)b.bits[1])
        res = 1;
      else if ((unsigned int)a.bits[0] > (unsigned int)b.bits[0])
        res = 1;
    } else {
      if ((unsigned int)a.bits[2] < (unsigned int)b.bits[2])
        res = 1;
      else if ((unsigned int)a.bits[1] < (unsigned int)b.bits[1])
        res = 1;
      else if ((unsigned int)a.bits[0] < (unsigned int)b.bits[0])
        res = 1;
    }
  }
  return res;
}

int s21_is_greater(s21_decimal a, s21_decimal b) {
  int signA = get_sign_decimal(a);
  int signB = get_sign_decimal(b);

  int res = 0;
  if (signA == PLUS && signB == MINUS)
    res = 1;
  else if (signA == signB) {
    int res_trans = translation(&a, &b);
    if (res_trans == 1)
      res = 1;
    else if (res_trans == 2)
      res = 0;
    else if (!signA) {
      if ((unsigned int)a.bits[2] > (unsigned int)b.bits[2])
        res = 1;
      else if ((unsigned int)a.bits[1] > (unsigned int)b.bits[1])
        res = 1;
      else if ((unsigned int)a.bits[0] > (unsigned int)b.bits[0])
        res = 1;
    } else {
      if ((unsigned int)a.bits[2] < (unsigned int)b.bits[2])
        res = 1;
      else if ((unsigned int)a.bits[1] < (unsigned int)b.bits[1])
        res = 1;
      else if ((unsigned int)a.bits[0] < (unsigned int)b.bits[0])
        res = 1;
    }
  }
  return res;
}

int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  return s21_is_less(a, b) || s21_is_equal(a, b);
}

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  return s21_is_greater(a, b) || s21_is_equal(a, b);
}

int s21_is_equal(s21_decimal a, s21_decimal b) {
  int signA = get_sign_decimal(a);
  int signB = get_sign_decimal(b);

  int res = 0;
  if (!a.bits[0] && !a.bits[1] && !a.bits[2] && !b.bits[0] && !b.bits[1] &&
      !b.bits[2])
    res = 1;
  else if (signA == signB) {
    int res_trans = translation(&a, &b);
    if (!res_trans)
      if ((unsigned int)a.bits[2] == (unsigned int)b.bits[2] &&
          (unsigned int)a.bits[1] == (unsigned int)b.bits[1] &&
          (unsigned int)a.bits[0] == (unsigned int)b.bits[0])
        res = 1;
  }
  return res;
}

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  return !s21_is_equal(a, b);
}
