#include "./NRPy_basic_defines.h"
/*
 * Compute tetrad for psi4
 */
void psi4_tetrad(const paramstruct *restrict params,
                  const REAL cf,const REAL hDD00,const REAL hDD01,const REAL hDD02,const REAL hDD11,const REAL hDD12,const REAL hDD22,
                  REAL *mre4U0,REAL *mre4U1,REAL *mre4U2,REAL *mre4U3,REAL *mim4U0,REAL *mim4U1,REAL *mim4U2,REAL *mim4U3,REAL *n4U0,REAL *n4U1,REAL *n4U2,REAL *n4U3,
                  REAL *restrict xx[3], const int i0,const int i1,const int i2) {
#include "./set_Cparameters.h"

  const REAL xx0 = xx[0][i0];
  const REAL xx1 = xx[1][i1];
  const REAL xx2 = xx[2][i2];
  // Compute tetrads:
  {
  const double tmp0 = sin(xx2);
  const double tmp2 = (1.0/(SINHW));
  const double tmp14 = xx0 - 1;
  const double tmp23 = cos(xx2);
  const double tmp27 = ((cf)*(cf));
  const double tmp29 = sin(xx1);
  const double tmp36 = cos(xx1);
  const double tmp67 = hDD00 + 1;
  const double tmp72 = hDD22 + 1;
  const double tmp74 = hDD11 + 1;
  const double tmp79 = fabs(AMPL);
  const double tmp1 = ((tmp0)*(tmp0));
  const double tmp3 = 2*tmp2;
  const double tmp8 = exp(tmp2) - exp(-tmp2);
  const double tmp15 = exp(tmp14*tmp2);
  const double tmp28 = (1.0/(tmp27));
  const double tmp30 = ((tmp29)*(tmp29));
  const double tmp46 = -tmp14*tmp2;
  const double tmp66 = (1.0/(tmp29));
  const double tmp76 = ((hDD01)*(hDD01))*tmp72 - 2*hDD01*hDD02*hDD12 + ((hDD02)*(hDD02))*tmp74 + ((hDD12)*(hDD12))*tmp67 - tmp67*tmp72*tmp74;
  const double tmp80 = fabs(tmp29);
  const double tmp88 = hDD01*tmp72 - hDD02*hDD12;
  const double tmp4 = exp(tmp3*xx0);
  const double tmp7 = exp(tmp3) - 1;
  const double tmp9 = (1.0/(tmp8));
  const double tmp11 = exp(tmp2*xx0);
  const double tmp12 = exp(-tmp2*xx0);
  const double tmp31 = ((AMPL)*(AMPL))/((tmp8)*(tmp8));
  const double tmp78 = (1.0/(tmp76));
  const double tmp81 = exp(tmp14*tmp3);
  const double tmp13 = tmp11 - tmp12;
  const double tmp42 = tmp11*tmp2 + tmp12*tmp2;
  const double tmp84 = ((tmp7)*(tmp7));
  const double tmp6 = (1.0/(tmp4 - 1));
  const double tmp16 = tmp13*tmp15*tmp9;
  const double tmp19 = 1 - tmp4;
  const double tmp32 = ((tmp13)*(tmp13))*tmp31;
  const double tmp38 = (1.0/(tmp4 + 1));
  const double tmp43 = tmp31*((tmp42)*(tmp42));
  const double tmp52 = tmp13*tmp31*tmp42;
  const double tmp71 = ((tmp4 + 1)*(tmp4 + 1));
  const double tmp20 = (1.0/(tmp19));
  const double tmp25 = tmp16*((tmp23)*(tmp23));
  const double tmp39 = SINHW*tmp38;
  const double tmp44 = tmp28*(hDD00*tmp43 + tmp43);
  const double tmp49 = tmp28*(hDD11*tmp32 + tmp32);
  const double tmp58 = hDD12*tmp32;
  const double tmp68 = (1.0/((tmp19)*(tmp19)));
  const double tmp77 = pow(-((tmp19)*(tmp19)*(tmp19)*(tmp19))*tmp71*tmp76*exp(6*tmp46)/(((SINHW)*(SINHW))*pow(cf, 6)*pow(tmp7, 6)), 1.0/2.0);
  const double tmp18 = tmp16*tmp6*tmp7;
  const double tmp22 = -tmp20*tmp7;
  const double tmp34 = tmp28*(hDD22*tmp30*tmp32 + tmp30*tmp32);
  const double tmp40 = tmp16*tmp39*tmp7;
  const double tmp26 = tmp1*tmp18 + tmp22*tmp25;
  const double tmp41 = tmp1*tmp30*tmp40 + tmp25*tmp30*tmp39*tmp7 + ((tmp36)*(tmp36))*tmp40;
  const double tmp47 = tmp13*tmp22*tmp29*tmp36*tmp9*exp(-tmp46);
  const double tmp55 = tmp0*tmp18*tmp23;
  const double tmp35 = tmp26/pow(((tmp26)*(tmp26))*tmp34, 1.0/2.0);
  const double tmp48 = tmp1*tmp47 - tmp18*tmp29*tmp36 + ((tmp23)*(tmp23))*tmp47;
  const double tmp53 = tmp41*tmp52;
  const double tmp82 = tmp26*tmp27*tmp77*tmp78*tmp79*tmp80*tmp81;
  const double tmp51 = tmp28*tmp48;
  const double tmp57 = tmp29*tmp35;
  const double tmp61 = hDD02*tmp28*tmp53;
  const double tmp83 = ((tmp7)*(tmp7))*tmp82;
  const double tmp89 = -tmp26*tmp27*tmp41*tmp68*((tmp7)*(tmp7))*tmp77*tmp78*tmp79*tmp80*tmp81*(((hDD02)*(hDD02)) - tmp67*tmp72) + tmp39*tmp48*tmp6*tmp82*tmp84*tmp88;
  const double tmp59 = tmp51*tmp58;
  const double tmp85 = tmp39*tmp48*tmp6*tmp66*tmp82*tmp84*(hDD01*hDD12 - hDD02*tmp74) + tmp41*tmp66*tmp68*tmp83*(-hDD01*hDD02 + hDD12*tmp67);
  const double tmp93 = ((SINHW)*(SINHW))*tmp48*tmp83*(((hDD12)*(hDD12)) - tmp72*tmp74)/tmp71 - SINHW*tmp26*tmp27*tmp38*tmp41*tmp6*tmp77*tmp78*tmp79*tmp80*tmp81*tmp84*tmp88;
  const double tmp62 = -tmp0*tmp13*tmp15*tmp20*tmp23*tmp7*tmp9 - tmp35*(tmp34*tmp35*(tmp0*tmp16*tmp22*tmp23 - tmp55) + tmp57*tmp59 + tmp57*tmp61) - tmp55;
  const double tmp63 = tmp29*tmp62;
  const double tmp65 = pow(2*hDD01*tmp51*tmp53 + tmp34*((tmp62)*(tmp62)) + ((tmp41)*(tmp41))*tmp44 + ((tmp48)*(tmp48))*tmp49 + 2*tmp59*tmp63 + 2*tmp61*tmp63, -1.0/2.0);
  const double tmp91 = -tmp65*tmp89;
  const double tmp95 = -tmp65*tmp93;
  const double tmp106 = M_SQRT1_2*tmp65;
  const double tmp87 = tmp29*tmp65*tmp85;
  const double tmp97 = tmp65*(hDD01*tmp28*tmp53*tmp91 + hDD01*tmp51*tmp52*tmp95 + hDD02*tmp28*tmp52*tmp63*tmp95 + tmp28*tmp58*tmp63*tmp91 + tmp34*tmp62*tmp65*tmp85 + tmp41*tmp44*tmp95 + tmp48*tmp49*tmp91 + tmp59*tmp87 + tmp61*tmp87);
  const double tmp98 = -tmp41*tmp97 - tmp93;
  const double tmp99 = -tmp48*tmp97 - tmp89;
  const double tmp102 = -tmp35*(-hDD02*tmp28*tmp52*tmp57*tmp93 - tmp28*tmp57*tmp58*tmp89 + tmp34*tmp35*tmp85) - tmp62*tmp97 + tmp85;
  const double tmp103 = tmp28*tmp52*tmp98;
  const double tmp104 = 2*tmp102*tmp29;
  const double tmp105 = M_SQRT1_2/pow(2*hDD01*tmp103*tmp99 + hDD02*tmp103*tmp104 + ((tmp102)*(tmp102))*tmp34 + tmp104*tmp28*tmp58*tmp99 + tmp44*((tmp98)*(tmp98)) + tmp49*((tmp99)*(tmp99)), 1.0/2.0);
  *mim4U0 = 0;
  *mim4U1 = 0;
  *mim4U2 = 0;
  *mim4U3 = M_SQRT1_2*tmp35;
  *mre4U0 = 0;
  *mre4U1 = tmp105*tmp98;
  *mre4U2 = tmp105*tmp99;
  *mre4U3 = tmp102*tmp105;
  *n4U0 = M_SQRT1_2;
  *n4U1 = -tmp106*tmp41;
  *n4U2 = -tmp106*tmp48;
  *n4U3 = -tmp106*tmp62;
  }
}
