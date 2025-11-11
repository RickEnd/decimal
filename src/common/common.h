#ifndef CORE_COMMON_H_
#define CORE_COMMON_H_

#ifndef S21_DECIMAL
#define S21_DECIMAL 1
typedef struct s21_decimal_s {
  int bits[4];
} s21_decimal;
#endif

#define C_BLACK printf("\033[30m")
#define B_RED printf("\033[41m")
#define B_GREEN printf("\033[102m")
#define RESET printf("\033[0m")

#define MINUS 1
#define PLUS 0
#define OK 0
#define CONV_ERROR 1

#define MAX_FLOAT 3.4e38

void print_decimal_byte(s21_decimal src);
void set_sign(s21_decimal *dst, int sign);
int get_sign_decimal(s21_decimal src);
s21_decimal remove_fractal_part(s21_decimal src);
int get_scale(s21_decimal src);
void set_scale(int scale, s21_decimal *dst);
void flip_decimal(s21_decimal *src);

void set_bit(int *num, int pos, int bit);
int is_bit_set(int num, int pos);
int get_bit(int num, int pos);
int get_sign(int src);
int get_sign_float(float src);
int remove_sign(int src);
void place_bits(int src, int n, int *dst, int pos);

// ===============

int s21_mul10(s21_decimal *a);
int translation(s21_decimal *val_a, s21_decimal *val_b);

#endif
