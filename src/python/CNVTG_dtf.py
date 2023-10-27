from random import randint as rd
import math

def generate():
  pattern = """START_TEST(test_{0}_dtf){{
  s21_decimal src = {{{{{1}, {2}, {3}, 0}}}};
  float dst;
  set_sign(&src, {4});
  set_scale({5}, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq_tol(dst, {6}, 0.000001);
}}
END_TEST

"""
  startIndex = 11
  testIndex = startIndex
  intMin = 0
  intMax = 4294967295
  signs = ("MINUS", "PLUS")
  
  file = open("tests_dtf.txt", "w")
  for _ in range(100):
    one = rd(intMin, intMax)
    two = rd(intMin, intMax)
    three = rd(intMin, intMax)

    sign = signs[rd(0,1)]

    scale = rd(0, 28)
    result = float(one + (two << 32) + (three << 64)) / math.pow(10, scale)
    if sign == "MINUS": result = -result
    filledPattern = pattern.format(
      testIndex,
      one,
      two, 
      three, 
      sign, 
      scale, 
      result
    )
    testIndex += 1
    file.write(filledPattern)

  tcase = "tcase_add_test(tcase, test_{0}_dtf);\n"
  for _ in range(100):
    tcaseFilled = tcase.format(startIndex)
    startIndex += 1
    file.write(tcaseFilled)
  file.close()

if __name__ == "__main__":
  generate()