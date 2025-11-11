#include "convertations.h"

START_TEST(test_1_dtf) {
  s21_decimal src = {{728123, 0, 0, 0}};
  float dst;
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 728123);
}
END_TEST

START_TEST(test_2_dtf) {
  s21_decimal src = {{728123, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -728123);
}
END_TEST

START_TEST(test_3_dtf) {
  s21_decimal src = {{728123, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -728.123);
}
END_TEST

START_TEST(test_4_dtf) {
  s21_decimal src = {{123456789, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(7, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -12.345679);
}
END_TEST

START_TEST(test_5_dtf) {
  s21_decimal src = {{0, 0, 0, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(2, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 0);
}
END_TEST

START_TEST(test_6_dtf) {
  s21_decimal src = {{0, 0, 0, 0}};
  float *dst = NULL;
  int err = s21_from_decimal_to_float(src, dst);
  ck_assert_int_eq(err, CONV_ERROR);
}
END_TEST

START_TEST(test_7_dtf) {
  s21_decimal src = {{1, 1, 1, 0}};
  float dst;
  set_scale(18, &src);
  set_sign(&src, MINUS);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -18.446744);
}
END_TEST

START_TEST(test_8_dtf) {
  s21_decimal src = {{1, 1, 1, 0}};
  float dst;
  set_scale(18, &src);
  set_sign(&src, PLUS);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 18.446744);
}
END_TEST

START_TEST(test_9_dtf) {
  s21_decimal src = {{-1, -1, -1, 0}};
  float dst;
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq_tol(dst, 7.922816, 0.000001);
}
END_TEST

START_TEST(test_10_dtf) {
  s21_decimal src = {{-1, -1, -1, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq_tol(dst, -7.922816, 0.000001);
}
END_TEST

START_TEST(test_11_dtf) {
  s21_decimal src = {{1441622361, 2185650278, 2540096633, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(24, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -46856.51252082963);
}
END_TEST

START_TEST(test_12_dtf) {
  s21_decimal src = {{1260204763, 1930599436, 1018948910, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(21, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 18796289.775247168);
}
END_TEST

START_TEST(test_13_dtf) {
  s21_decimal src = {{440945896, 2989270757, 2116162937, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(14, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -390363161299473.7);
}
END_TEST

START_TEST(test_14_dtf) {
  s21_decimal src = {{476225567, 387763913, 860022031, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(23, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 158646.06305274332);
}
END_TEST

START_TEST(test_15_dtf) {
  s21_decimal src = {{1142355461, 1603957330, 2077365085, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(0, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -3.8320622077543835e+28);
}
END_TEST

START_TEST(test_16_dtf) {
  s21_decimal src = {{4174048176, 246126447, 2757273868, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -50.86272538518032);
}
END_TEST

START_TEST(test_17_dtf) {
  s21_decimal src = {{280040355, 2254136012, 4294761935, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(4, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -7.922437428213605e+24);
}
END_TEST

START_TEST(test_18_dtf) {
  s21_decimal src = {{3633227677, 2109474689, 2259604218, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 41.68234072638073);
}
END_TEST

START_TEST(test_19_dtf) {
  s21_decimal src = {{425311979, 4186630554, 3448501411, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(17, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 636136229845.2472);
}
END_TEST

START_TEST(test_20_dtf) {
  s21_decimal src = {{3984767187, 3592920687, 1616059947, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(18, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -29811044265.5131);
}
END_TEST

START_TEST(test_21_dtf) {
  s21_decimal src = {{934996680, 2424378707, 564302038, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(17, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -104095352856.7135);
}
END_TEST

START_TEST(test_22_dtf) {
  s21_decimal src = {{509449726, 4273305259, 1219162208, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(16, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 2248957325366.836);
}
END_TEST

START_TEST(test_23_dtf) {
  s21_decimal src = {{3080635686, 2848920433, 1126386797, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -20.778168984500454);
}
END_TEST

START_TEST(test_24_dtf) {
  s21_decimal src = {{1142349203, 2635751476, 3684467001, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(11, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 6.796641982679562e+17);
}
END_TEST

START_TEST(test_25_dtf) {
  s21_decimal src = {{77214366, 1131274500, 6495270, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(5, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -1.1981658823843043e+21);
}
END_TEST

START_TEST(test_26_dtf) {
  s21_decimal src = {{3126352557, 1582914862, 1278885041, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(7, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 2.3591265057821114e+21);
}
END_TEST

START_TEST(test_27_dtf) {
  s21_decimal src = {{1011256444, 1577903687, 66745165, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(9, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -1.2312309836895608e+18);
}
END_TEST

START_TEST(test_28_dtf) {
  s21_decimal src = {{2607703146, 1498756507, 2332164118, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.302083462907167);
}
END_TEST

START_TEST(test_29_dtf) {
  s21_decimal src = {{1702877085, 122792839, 3624517400, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(17, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 668605448690.3453);
}
END_TEST

START_TEST(test_30_dtf) {
  s21_decimal src = {{1576256089, 4153968001, 1003291127, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -1.8507454669033785);
}
END_TEST

START_TEST(test_31_dtf) {
  s21_decimal src = {{1299399654, 2409512356, 4129963609, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(13, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -7618438173930564.0);
}
END_TEST

START_TEST(test_32_dtf) {
  s21_decimal src = {{1478723070, 3656140962, 1248378384, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(21, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -23028516.572502114);
}
END_TEST

START_TEST(test_33_dtf) {
  s21_decimal src = {{452633964, 494702557, 208270794, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(26, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 38.419180370710144);
}
END_TEST

START_TEST(test_34_dtf) {
  s21_decimal src = {{1752175891, 1370607796, 1718299882, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(12, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 3.1697038171026036e+16);
}
END_TEST

START_TEST(test_35_dtf) {
  s21_decimal src = {{1615757691, 1792205372, 201752385, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -3.721674620052981);
}
END_TEST

START_TEST(test_36_dtf) {
  s21_decimal src = {{294180523, 1102719454, 1993751922, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(1, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 3.677823145633667e+27);
}
END_TEST

START_TEST(test_37_dtf) {
  s21_decimal src = {{3547089842, 3471566302, 3736052302, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(22, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 6891800.067589769);
}
END_TEST

START_TEST(test_38_dtf) {
  s21_decimal src = {{3707886830, 699367669, 3450837240, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(1, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 6.365671140930998e+27);
}
END_TEST

START_TEST(test_39_dtf) {
  s21_decimal src = {{826330222, 1790874597, 3622686649, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(13, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -6682677348103921.0);
}
END_TEST

START_TEST(test_40_dtf) {
  s21_decimal src = {{759877951, 267314122, 2239002890, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(11, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.130231329327416e+17);
}
END_TEST

START_TEST(test_41_dtf) {
  s21_decimal src = {{1087751103, 807876404, 1225399299, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(5, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -2.2604627260225893e+23);
}
END_TEST

START_TEST(test_42_dtf) {
  s21_decimal src = {{1713633026, 3139494182, 45295343, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(26, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -8.355516135359162);
}
END_TEST

START_TEST(test_43_dtf) {
  s21_decimal src = {{3006185691, 2520513169, 1521056906, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -28.058547477356008);
}
END_TEST

START_TEST(test_44_dtf) {
  s21_decimal src = {{3686937951, 2541513136, 662530203, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(11, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -1.2221525106759552e+17);
}
END_TEST

START_TEST(test_45_dtf) {
  s21_decimal src = {{1190361686, 1737489275, 1701952016, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(24, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -31395.473272348485);
}
END_TEST

START_TEST(test_46_dtf) {
  s21_decimal src = {{749591094, 1342959965, 1923044561, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(6, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -3.5473910864874104e+22);
}
END_TEST

START_TEST(test_47_dtf) {
  s21_decimal src = {{4185596303, 2781410676, 2603211067, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(21, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -48020768.33474344);
}
END_TEST

START_TEST(test_48_dtf) {
  s21_decimal src = {{264378374, 2467685864, 3211249602, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(14, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 592370995754942.9);
}
END_TEST

START_TEST(test_49_dtf) {
  s21_decimal src = {{999281273, 757638086, 3047671143, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(15, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -56219609599004.89);
}
END_TEST

START_TEST(test_50_dtf) {
  s21_decimal src = {{2970063504, 4101044067, 2193768321, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(28, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.046788279211236);
}
END_TEST

START_TEST(test_51_dtf) {
  s21_decimal src = {{920733039, 385737001, 3038916543, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(5, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -5.605811573173989e+23);
}
END_TEST

START_TEST(test_52_dtf) {
  s21_decimal src = {{6878601, 749939320, 820038820, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(13, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 1512704624626773.8);
}
END_TEST

START_TEST(test_53_dtf) {
  s21_decimal src = {{854562459, 2813582453, 2795474200, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(18, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -51567397144.1422);
}
END_TEST

START_TEST(test_54_dtf) {
  s21_decimal src = {{986205506, 3537765988, 4039099182, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(14, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -745082289138781.9);
}
END_TEST

START_TEST(test_55_dtf) {
  s21_decimal src = {{1670224878, 2748061307, 3788807318, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(20, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -698911589.5154672);
}
END_TEST

START_TEST(test_56_dtf) {
  s21_decimal src = {{353504757, 1235988626, 2817339522, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(15, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -51970741136389.734);
}
END_TEST

START_TEST(test_57_dtf) {
  s21_decimal src = {{3092744898, 284129324, 1235447399, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(2, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 2.2789981987103454e+26);
}
END_TEST

START_TEST(test_58_dtf) {
  s21_decimal src = {{1971277513, 2263002992, 3380112387, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -6.235206815308402e+25);
}
END_TEST

START_TEST(test_59_dtf) {
  s21_decimal src = {{1563007219, 718758331, 3999869979, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(10, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -7.378457783381404e+18);
}
END_TEST

START_TEST(test_60_dtf) {
  s21_decimal src = {{465128074, 1834659312, 3890803045, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(12, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 7.177264802020463e+16);
}
END_TEST

START_TEST(test_61_dtf) {
  s21_decimal src = {{746314621, 2830800578, 2409446793, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(26, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -444.4644836184943);
}
END_TEST

START_TEST(test_62_dtf) {
  s21_decimal src = {{3476020821, 1611401566, 3607264598, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(23, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 665422.8685237968);
}
END_TEST

START_TEST(test_63_dtf) {
  s21_decimal src = {{1925573584, 3069936046, 719325114, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(0, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 1.3269206296935223e+28);
}
END_TEST

START_TEST(test_64_dtf) {
  s21_decimal src = {{3955273869, 3723808861, 757609349, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(9, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 1.3975425784846338e+19);
}
END_TEST

START_TEST(test_65_dtf) {
  s21_decimal src = {{1395571305, 2162954762, 2292760745, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.2293970694552465e+25);
}
END_TEST

START_TEST(test_66_dtf) {
  s21_decimal src = {{4196442052, 1895877355, 4008760133, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(25, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -7394.857223448358);
}
END_TEST

START_TEST(test_67_dtf) {
  s21_decimal src = {{653464615, 2896196663, 3714968720, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(16, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 6852907723211.543);
}
END_TEST

START_TEST(test_68_dtf) {
  s21_decimal src = {{284800392, 3811773123, 1144199293, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(11, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -2.110675154366185e+17);
}
END_TEST

START_TEST(test_69_dtf) {
  s21_decimal src = {{2178408141, 416035153, 2036393182, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(15, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -37564823863587.89);
}
END_TEST

START_TEST(test_70_dtf) {
  s21_decimal src = {{3199066895, 2974425780, 1422761870, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 26.24532410649748);
}
END_TEST

START_TEST(test_71_dtf) {
  s21_decimal src = {{2368377030, 2359502379, 1667213841, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 3.0754667051207277e+25);
}
END_TEST

START_TEST(test_72_dtf) {
  s21_decimal src = {{886248410, 94749722, 1183112845, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(10, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -2.1824579862440343e+18);
}
END_TEST

START_TEST(test_73_dtf) {
  s21_decimal src = {{2195737361, 2263650525, 2247180918, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(12, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.145317129139199e+16);
}
END_TEST

START_TEST(test_74_dtf) {
  s21_decimal src = {{1172566601, 974958781, 1306277453, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(25, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -2409.6565868935572);
}
END_TEST

START_TEST(test_75_dtf) {
  s21_decimal src = {{852651954, 3498694, 105070584, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(16, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 193821017273.82285);
}
END_TEST

START_TEST(test_76_dtf) {
  s21_decimal src = {{3170293743, 4138461393, 213616374, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(17, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -39405265989.0638);
}
END_TEST

START_TEST(test_77_dtf) {
  s21_decimal src = {{3896103486, 3415763795, 1120006273, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(14, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -206604690936508.66);
}
END_TEST

START_TEST(test_78_dtf) {
  s21_decimal src = {{959073235, 2960089451, 199283122, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(1, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -3.676124762457325e+26);
}
END_TEST

START_TEST(test_79_dtf) {
  s21_decimal src = {{3646184371, 1300676618, 834814660, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 15.399612387587217);
}
END_TEST

START_TEST(test_80_dtf) {
  s21_decimal src = {{2643784502, 655635332, 1895605069, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(13, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 3496774157548547.0);
}
END_TEST

START_TEST(test_81_dtf) {
  s21_decimal src = {{1110319512, 335527910, 2397442691, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(16, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 4422501175370.361);
}
END_TEST

START_TEST(test_82_dtf) {
  s21_decimal src = {{1552527476, 3110399020, 2917496604, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(24, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq_tol(dst, -53818.313203, 0.000001);
}
END_TEST

START_TEST(test_83_dtf) {
  s21_decimal src = {{959824755, 933594116, 1566583843, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(17, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 288983712258.3914);
}
END_TEST

START_TEST(test_84_dtf) {
  s21_decimal src = {{1323929172, 3550617873, 2364103051, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(20, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 436100039.60922706);
}
END_TEST

START_TEST(test_85_dtf) {
  s21_decimal src = {{227363930, 3494943320, 1763882881, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(4, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 3.253789609681515e+24);
}
END_TEST

START_TEST(test_86_dtf) {
  s21_decimal src = {{4165381728, 3130034515, 1767858037, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(24, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 32611.224780632947);
}
END_TEST

START_TEST(test_87_dtf) {
  s21_decimal src = {{3708135616, 587584276, 303954245, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(24, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -5606.966170156266);
}
END_TEST

START_TEST(test_88_dtf) {
  s21_decimal src = {{2583514031, 1207473012, 2966298233, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(9, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 5.471854435563392e+19);
}
END_TEST

START_TEST(test_89_dtf) {
  s21_decimal src = {{2493015467, 141889877, 2491244100, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(27, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -45.9553423384483);
}
END_TEST

START_TEST(test_90_dtf) {
  s21_decimal src = {{120442121, 2686328400, 2614700540, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(11, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 4.823271170230786e+17);
}
END_TEST

START_TEST(test_91_dtf) {
  s21_decimal src = {{3798489775, 2493274604, 1625706739, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 2.9988996163946462e+25);
}
END_TEST

START_TEST(test_92_dtf) {
  s21_decimal src = {{1215733917, 3325337169, 2907472777, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(9, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 5.363340623287882e+19);
}
END_TEST

START_TEST(test_93_dtf) {
  s21_decimal src = {{1291235254, 1489863260, 3858226312, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(17, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 711717133623.1517);
}
END_TEST

START_TEST(test_94_dtf) {
  s21_decimal src = {{2025628655, 702597547, 3808805457, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(18, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -70260059494.84499);
}
END_TEST

START_TEST(test_95_dtf) {
  s21_decimal src = {{947999794, 4097790714, 3665356635, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(20, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 676138958.0231811);
}
END_TEST

START_TEST(test_96_dtf) {
  s21_decimal src = {{3250694030, 2866533706, 910944021, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(7, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 1.6803951233174568e+21);
}
END_TEST

START_TEST(test_97_dtf) {
  s21_decimal src = {{2379610323, 1506718779, 1290168709, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(26, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -237.9941199330256);
}
END_TEST

START_TEST(test_98_dtf) {
  s21_decimal src = {{3204455049, 2735865715, 2677994051, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(23, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 494002.70901464135);
}
END_TEST

START_TEST(test_99_dtf) {
  s21_decimal src = {{780228329, 1133060311, 4270386578, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(11, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 7.877472830503676e+17);
}
END_TEST

START_TEST(test_100_dtf) {
  s21_decimal src = {{1064814912, 3541067644, 2242983608, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(9, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.137574459351044e+19);
}
END_TEST

START_TEST(test_101_dtf) {
  s21_decimal src = {{2612235341, 3453303938, 428255492, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(20, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 78999194.73916396);
}
END_TEST

START_TEST(test_102_dtf) {
  s21_decimal src = {{736786147, 310868528, 2091492899, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(19, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -3858123424.1169033);
}
END_TEST

START_TEST(test_103_dtf) {
  s21_decimal src = {{591331544, 153300766, 164333313, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(23, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 30314.145683542283);
}
END_TEST

START_TEST(test_104_dtf) {
  s21_decimal src = {{1974221118, 1081942668, 3616080156, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(10, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -6.670490519239861e+18);
}
END_TEST

START_TEST(test_105_dtf) {
  s21_decimal src = {{1770199308, 2370981585, 4041510670, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(19, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -7455271301.083971);
}
END_TEST

START_TEST(test_106_dtf) {
  s21_decimal src = {{2272075997, 808061714, 1799988150, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(9, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 3.320392074223052e+19);
}
END_TEST

START_TEST(test_107_dtf) {
  s21_decimal src = {{423632070, 675174031, 2604597407, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(8, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -4.8046341784876365e+20);
}
END_TEST

START_TEST(test_108_dtf) {
  s21_decimal src = {{1110962979, 3998571535, 3495164903, 0}};
  float dst;
  set_sign(&src, MINUS);
  set_scale(23, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, -644744.124782266);
}
END_TEST

START_TEST(test_109_dtf) {
  s21_decimal src = {{331158185, 4020793535, 4167989884, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(3, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 7.688584270922754e+25);
}
END_TEST

START_TEST(test_110_dtf) {
  s21_decimal src = {{2998769325, 1258660246, 3769328406, 0}};
  float dst;
  set_sign(&src, PLUS);
  set_scale(4, &src);
  int err = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(err, OK);
  ck_assert_float_eq(dst, 6.953183644065147e+24);
}
END_TEST

TCase *tcase_decToFloat(void) {
  TCase *tcase;
  tcase = tcase_create("TEST_DEC_TO_FLOAT");
  tcase_add_test(tcase, test_1_dtf);
  tcase_add_test(tcase, test_2_dtf);
  tcase_add_test(tcase, test_3_dtf);
  tcase_add_test(tcase, test_4_dtf);
  tcase_add_test(tcase, test_5_dtf);
  tcase_add_test(tcase, test_6_dtf);
  tcase_add_test(tcase, test_7_dtf);
  tcase_add_test(tcase, test_8_dtf);
  tcase_add_test(tcase, test_9_dtf);
  tcase_add_test(tcase, test_10_dtf);
  tcase_add_test(tcase, test_11_dtf);
  tcase_add_test(tcase, test_12_dtf);
  tcase_add_test(tcase, test_13_dtf);
  tcase_add_test(tcase, test_14_dtf);
  tcase_add_test(tcase, test_15_dtf);
  tcase_add_test(tcase, test_16_dtf);
  tcase_add_test(tcase, test_17_dtf);
  tcase_add_test(tcase, test_18_dtf);
  tcase_add_test(tcase, test_19_dtf);
  tcase_add_test(tcase, test_20_dtf);
  tcase_add_test(tcase, test_21_dtf);
  tcase_add_test(tcase, test_22_dtf);
  tcase_add_test(tcase, test_23_dtf);
  tcase_add_test(tcase, test_24_dtf);
  tcase_add_test(tcase, test_25_dtf);
  tcase_add_test(tcase, test_26_dtf);
  tcase_add_test(tcase, test_27_dtf);
  tcase_add_test(tcase, test_28_dtf);
  tcase_add_test(tcase, test_29_dtf);
  tcase_add_test(tcase, test_30_dtf);
  tcase_add_test(tcase, test_31_dtf);
  tcase_add_test(tcase, test_32_dtf);
  tcase_add_test(tcase, test_33_dtf);
  tcase_add_test(tcase, test_34_dtf);
  tcase_add_test(tcase, test_35_dtf);
  tcase_add_test(tcase, test_36_dtf);
  tcase_add_test(tcase, test_37_dtf);
  tcase_add_test(tcase, test_38_dtf);
  tcase_add_test(tcase, test_39_dtf);
  tcase_add_test(tcase, test_40_dtf);
  tcase_add_test(tcase, test_41_dtf);
  tcase_add_test(tcase, test_42_dtf);
  tcase_add_test(tcase, test_43_dtf);
  tcase_add_test(tcase, test_44_dtf);
  tcase_add_test(tcase, test_45_dtf);
  tcase_add_test(tcase, test_46_dtf);
  tcase_add_test(tcase, test_47_dtf);
  tcase_add_test(tcase, test_48_dtf);
  tcase_add_test(tcase, test_49_dtf);
  tcase_add_test(tcase, test_50_dtf);
  tcase_add_test(tcase, test_51_dtf);
  tcase_add_test(tcase, test_52_dtf);
  tcase_add_test(tcase, test_53_dtf);
  tcase_add_test(tcase, test_54_dtf);
  tcase_add_test(tcase, test_55_dtf);
  tcase_add_test(tcase, test_56_dtf);
  tcase_add_test(tcase, test_57_dtf);
  tcase_add_test(tcase, test_58_dtf);
  tcase_add_test(tcase, test_59_dtf);
  tcase_add_test(tcase, test_60_dtf);
  tcase_add_test(tcase, test_61_dtf);
  tcase_add_test(tcase, test_62_dtf);
  tcase_add_test(tcase, test_63_dtf);
  tcase_add_test(tcase, test_64_dtf);
  tcase_add_test(tcase, test_65_dtf);
  tcase_add_test(tcase, test_66_dtf);
  tcase_add_test(tcase, test_67_dtf);
  tcase_add_test(tcase, test_68_dtf);
  tcase_add_test(tcase, test_69_dtf);
  tcase_add_test(tcase, test_70_dtf);
  tcase_add_test(tcase, test_71_dtf);
  tcase_add_test(tcase, test_72_dtf);
  tcase_add_test(tcase, test_73_dtf);
  tcase_add_test(tcase, test_74_dtf);
  tcase_add_test(tcase, test_75_dtf);
  tcase_add_test(tcase, test_76_dtf);
  tcase_add_test(tcase, test_77_dtf);
  tcase_add_test(tcase, test_78_dtf);
  tcase_add_test(tcase, test_79_dtf);
  tcase_add_test(tcase, test_80_dtf);
  tcase_add_test(tcase, test_81_dtf);
  tcase_add_test(tcase, test_82_dtf);
  tcase_add_test(tcase, test_83_dtf);
  tcase_add_test(tcase, test_84_dtf);
  tcase_add_test(tcase, test_85_dtf);
  tcase_add_test(tcase, test_86_dtf);
  tcase_add_test(tcase, test_87_dtf);
  tcase_add_test(tcase, test_88_dtf);
  tcase_add_test(tcase, test_89_dtf);
  tcase_add_test(tcase, test_90_dtf);
  tcase_add_test(tcase, test_91_dtf);
  tcase_add_test(tcase, test_92_dtf);
  tcase_add_test(tcase, test_93_dtf);
  tcase_add_test(tcase, test_94_dtf);
  tcase_add_test(tcase, test_95_dtf);
  tcase_add_test(tcase, test_96_dtf);
  tcase_add_test(tcase, test_97_dtf);
  tcase_add_test(tcase, test_98_dtf);
  tcase_add_test(tcase, test_99_dtf);
  tcase_add_test(tcase, test_100_dtf);
  tcase_add_test(tcase, test_101_dtf);
  tcase_add_test(tcase, test_102_dtf);
  tcase_add_test(tcase, test_103_dtf);
  tcase_add_test(tcase, test_104_dtf);
  tcase_add_test(tcase, test_105_dtf);
  tcase_add_test(tcase, test_106_dtf);
  tcase_add_test(tcase, test_107_dtf);
  tcase_add_test(tcase, test_108_dtf);
  tcase_add_test(tcase, test_109_dtf);
  tcase_add_test(tcase, test_110_dtf);
  return tcase;
}
