#include "./NRPy_basic_defines.h"
#include "./NRPy_function_prototypes.h"

// ADM variables in the Cartesian basis:
typedef struct __ADM_Cart_basis_struct__ {
  REAL alpha, betaU0,betaU1,betaU2, BU0,BU1,BU2;
  REAL gammaDD00,gammaDD01,gammaDD02,gammaDD11,gammaDD12,gammaDD22;
  REAL KDD00,KDD01,KDD02,KDD11,KDD12,KDD22;
} ADM_Cart_basis_struct;

// BSSN variables in the Cartesian basis:
typedef struct __BSSN_Cart_basis_struct__ {
  REAL alpha, betaU0,betaU1,betaU2, BU0,BU1,BU2;
  REAL cf, trK;
  REAL gammabarDD00,gammabarDD01,gammabarDD02,gammabarDD11,gammabarDD12,gammabarDD22;
  REAL AbarDD00,AbarDD01,AbarDD02,AbarDD11,AbarDD12,AbarDD22;
} BSSN_Cart_basis_struct;

// Rescaled BSSN variables in the rfm basis:
typedef struct __rescaled_BSSN_rfm_basis_struct__ {
  REAL alpha, vetU0,vetU1,vetU2, betU0,betU1,betU2;
  REAL cf, trK;
  REAL hDD00,hDD01,hDD02,hDD11,hDD12,hDD22;
  REAL aDD00,aDD01,aDD02,aDD11,aDD12,aDD22;
} rescaled_BSSN_rfm_basis_struct;
/*
 * Convert ADM variables from the spherical or Cartesian basis to the Cartesian basis
 */
static void ADM_SphorCart_to_Cart(paramstruct *restrict params, const REAL xCart[3], const initial_data_struct *restrict initial_data,
                                  ADM_Cart_basis_struct *restrict ADM_Cart_basis) {


  // Unpack initial_data for ADM vectors/tensors
  const REAL betaSphorCartU0 = initial_data->betaSphorCartU0;
  const REAL betaSphorCartU1 = initial_data->betaSphorCartU1;
  const REAL betaSphorCartU2 = initial_data->betaSphorCartU2;

  const REAL BSphorCartU0 = initial_data->BSphorCartU0;
  const REAL BSphorCartU1 = initial_data->BSphorCartU1;
  const REAL BSphorCartU2 = initial_data->BSphorCartU2;

  const REAL gammaSphorCartDD00 = initial_data->gammaSphorCartDD00;
  const REAL gammaSphorCartDD01 = initial_data->gammaSphorCartDD01;
  const REAL gammaSphorCartDD02 = initial_data->gammaSphorCartDD02;
  const REAL gammaSphorCartDD11 = initial_data->gammaSphorCartDD11;
  const REAL gammaSphorCartDD12 = initial_data->gammaSphorCartDD12;
  const REAL gammaSphorCartDD22 = initial_data->gammaSphorCartDD22;

  const REAL KSphorCartDD00 = initial_data->KSphorCartDD00;
  const REAL KSphorCartDD01 = initial_data->KSphorCartDD01;
  const REAL KSphorCartDD02 = initial_data->KSphorCartDD02;
  const REAL KSphorCartDD11 = initial_data->KSphorCartDD11;
  const REAL KSphorCartDD12 = initial_data->KSphorCartDD12;
  const REAL KSphorCartDD22 = initial_data->KSphorCartDD22;


  // Perform the basis transform on ADM vectors/tensors from Cartesian to Cartesian:

  // Set destination xx[3] based on desired xCart[3]
  REAL xx0,xx1,xx2;
  /*
 *  Original SymPy expressions:
 *  "[xx0 = xCart[0],
 *    xx1 = xCart[1],
 *    xx2 = xCart[2]]"
 */
{
  xx0 = xCart[0];
  xx1 = xCart[1];
  xx2 = xCart[2];
}
  ADM_Cart_basis->BU0 = BSphorCartU0;
  ADM_Cart_basis->BU1 = BSphorCartU1;
  ADM_Cart_basis->BU2 = BSphorCartU2;
  ADM_Cart_basis->KDD00 = KSphorCartDD00;
  ADM_Cart_basis->KDD01 = KSphorCartDD01;
  ADM_Cart_basis->KDD02 = KSphorCartDD02;
  ADM_Cart_basis->KDD11 = KSphorCartDD11;
  ADM_Cart_basis->KDD12 = KSphorCartDD12;
  ADM_Cart_basis->KDD22 = KSphorCartDD22;
  ADM_Cart_basis->alpha = initial_data->alpha;
  ADM_Cart_basis->betaU0 = betaSphorCartU0;
  ADM_Cart_basis->betaU1 = betaSphorCartU1;
  ADM_Cart_basis->betaU2 = betaSphorCartU2;
  ADM_Cart_basis->gammaDD00 = gammaSphorCartDD00;
  ADM_Cart_basis->gammaDD01 = gammaSphorCartDD01;
  ADM_Cart_basis->gammaDD02 = gammaSphorCartDD02;
  ADM_Cart_basis->gammaDD11 = gammaSphorCartDD11;
  ADM_Cart_basis->gammaDD12 = gammaSphorCartDD12;
  ADM_Cart_basis->gammaDD22 = gammaSphorCartDD22;
}
/*
 * Convert ADM variables in the Cartesian basis to BSSN variables in the Cartesian basis
 */
static void ADM_Cart_to_BSSN_Cart(paramstruct *restrict params, const REAL xCart[3], const ADM_Cart_basis_struct *restrict ADM_Cart_basis,
                                  BSSN_Cart_basis_struct *restrict BSSN_Cart_basis) {


  // *In the Cartesian basis*, convert ADM quantities gammaDD & KDD
  //   into BSSN gammabarDD, AbarDD, cf, and trK.
  BSSN_Cart_basis->alpha = ADM_Cart_basis->alpha;
  BSSN_Cart_basis->betaU0 = ADM_Cart_basis->betaU0;
  BSSN_Cart_basis->betaU1 = ADM_Cart_basis->betaU1;
  BSSN_Cart_basis->betaU2 = ADM_Cart_basis->betaU2;
  BSSN_Cart_basis->BU0 = ADM_Cart_basis->BU0;
  BSSN_Cart_basis->BU1 = ADM_Cart_basis->BU1;
  BSSN_Cart_basis->BU2 = ADM_Cart_basis->BU2;
  const double tmp1 = ADM_Cart_basis->gammaDD00*((ADM_Cart_basis->gammaDD12)*(ADM_Cart_basis->gammaDD12));
  const double tmp3 = ((ADM_Cart_basis->gammaDD01)*(ADM_Cart_basis->gammaDD01))*ADM_Cart_basis->gammaDD22;
  const double tmp5 = ((ADM_Cart_basis->gammaDD02)*(ADM_Cart_basis->gammaDD02))*ADM_Cart_basis->gammaDD11;
  const double tmp6 = ADM_Cart_basis->gammaDD00*ADM_Cart_basis->gammaDD11*ADM_Cart_basis->gammaDD22 + 2*ADM_Cart_basis->gammaDD01*ADM_Cart_basis->gammaDD02*ADM_Cart_basis->gammaDD12 - tmp1 - tmp3 - tmp5;
  const double tmp7 = (1.0/(tmp6));
  const double tmp8 = cbrt(tmp7);
  const double tmp9 = 2*tmp7;
  const double tmp10 = ADM_Cart_basis->KDD00*tmp7*(ADM_Cart_basis->gammaDD11*ADM_Cart_basis->gammaDD22 - ((ADM_Cart_basis->gammaDD12)*(ADM_Cart_basis->gammaDD12))) + ADM_Cart_basis->KDD01*tmp9*(-ADM_Cart_basis->gammaDD01*ADM_Cart_basis->gammaDD22 + ADM_Cart_basis->gammaDD02*ADM_Cart_basis->gammaDD12) + ADM_Cart_basis->KDD02*tmp9*(ADM_Cart_basis->gammaDD01*ADM_Cart_basis->gammaDD12 - ADM_Cart_basis->gammaDD02*ADM_Cart_basis->gammaDD11) + ADM_Cart_basis->KDD11*tmp7*(ADM_Cart_basis->gammaDD00*ADM_Cart_basis->gammaDD22 - ((ADM_Cart_basis->gammaDD02)*(ADM_Cart_basis->gammaDD02))) + ADM_Cart_basis->KDD12*tmp9*(-ADM_Cart_basis->gammaDD00*ADM_Cart_basis->gammaDD12 + ADM_Cart_basis->gammaDD01*ADM_Cart_basis->gammaDD02) + ADM_Cart_basis->KDD22*tmp7*(ADM_Cart_basis->gammaDD00*ADM_Cart_basis->gammaDD11 - ((ADM_Cart_basis->gammaDD01)*(ADM_Cart_basis->gammaDD01)));
  const double tmp11 = (1.0/3.0)*tmp10;
  BSSN_Cart_basis->AbarDD00 = tmp8*(ADM_Cart_basis->KDD00 - ADM_Cart_basis->gammaDD00*tmp11);
  BSSN_Cart_basis->AbarDD01 = tmp8*(ADM_Cart_basis->KDD01 - ADM_Cart_basis->gammaDD01*tmp11);
  BSSN_Cart_basis->AbarDD02 = tmp8*(ADM_Cart_basis->KDD02 - ADM_Cart_basis->gammaDD02*tmp11);
  BSSN_Cart_basis->AbarDD11 = tmp8*(ADM_Cart_basis->KDD11 - ADM_Cart_basis->gammaDD11*tmp11);
  BSSN_Cart_basis->AbarDD12 = tmp8*(ADM_Cart_basis->KDD12 - ADM_Cart_basis->gammaDD12*tmp11);
  BSSN_Cart_basis->AbarDD22 = tmp8*(ADM_Cart_basis->KDD22 - ADM_Cart_basis->gammaDD22*tmp11);
  BSSN_Cart_basis->cf = pow(tmp6/(ADM_Cart_basis->gammaDD00*ADM_Cart_basis->gammaDD11*ADM_Cart_basis->gammaDD22*tmp7 + 2*ADM_Cart_basis->gammaDD01*ADM_Cart_basis->gammaDD02*ADM_Cart_basis->gammaDD12*tmp7 - tmp1*tmp7 - tmp3*tmp7 - tmp5*tmp7), -1.0/6.0);
  BSSN_Cart_basis->gammabarDD00 = ADM_Cart_basis->gammaDD00*tmp8;
  BSSN_Cart_basis->gammabarDD01 = ADM_Cart_basis->gammaDD01*tmp8;
  BSSN_Cart_basis->gammabarDD02 = ADM_Cart_basis->gammaDD02*tmp8;
  BSSN_Cart_basis->gammabarDD11 = ADM_Cart_basis->gammaDD11*tmp8;
  BSSN_Cart_basis->gammabarDD12 = ADM_Cart_basis->gammaDD12*tmp8;
  BSSN_Cart_basis->gammabarDD22 = ADM_Cart_basis->gammaDD22*tmp8;
  BSSN_Cart_basis->trK = tmp10;
}
/*
 * Convert Cartesian-basis BSSN vectors/tensors *except* lambda^i,
 * to the basis specified by `reference_metric::CoordSystem`, then rescale these BSSN quantities
 */
static void BSSN_Cart_to_rescaled_BSSN_rfm(paramstruct *restrict params, const REAL xCart[3],
                                           const BSSN_Cart_basis_struct *restrict BSSN_Cart_basis,
                                           rescaled_BSSN_rfm_basis_struct *restrict rescaled_BSSN_rfm_basis) {
#include "./set_Cparameters.h"


  REAL xx0,xx1,xx2 __attribute__((unused));  // xx2 might be unused in the case of axisymmetric initial data.
  {
    int unused_Cart_to_i0i1i2[3];
    REAL xx[3];
    Cart_to_xx_and_nearest_i0i1i2(params, xCart, xx, unused_Cart_to_i0i1i2);
    xx0=xx[0];  xx1=xx[1];  xx2=xx[2];
  }
  const double tmp0 = cos(xx1);
  const double tmp2 = (1.0/(SINHW));
  const double tmp8 = ((AMPL)*(AMPL));
  const double tmp15 = sin(xx1);
  const double tmp18 = cos(xx2);
  const double tmp21 = sin(xx2);
  const double tmp1 = ((tmp0)*(tmp0));
  const double tmp9 = exp(tmp2) - exp(-tmp2);
  const double tmp16 = tmp0*tmp15;
  const double tmp19 = 2*tmp18;
  const double tmp24 = ((tmp15)*(tmp15));
  const double tmp26 = ((tmp18)*(tmp18));
  const double tmp28 = ((tmp21)*(tmp21));
  const double tmp51 = (1.0/(tmp15));
  const double tmp4 = exp(tmp2*xx0);
  const double tmp5 = exp(-tmp2*xx0);
  const double tmp23 = 2*BSSN_Cart_basis->AbarDD12*tmp21;
  const double tmp27 = BSSN_Cart_basis->AbarDD00*tmp26;
  const double tmp29 = BSSN_Cart_basis->AbarDD11*tmp28;
  const double tmp30 = BSSN_Cart_basis->AbarDD01*tmp19;
  const double tmp76 = AMPL/tmp9;
  const double tmp86 = 2*BSSN_Cart_basis->gammabarDD12*tmp21;
  const double tmp89 = BSSN_Cart_basis->gammabarDD01*tmp19;
  const double tmp6 = tmp2*tmp4 + tmp2*tmp5;
  const double tmp11 = (1.0/((tmp9)*(tmp9)));
  const double tmp32 = ((tmp9)*(tmp9))/tmp8;
  const double tmp34 = tmp4 - tmp5;
  const double tmp12 = tmp11*tmp8;
  const double tmp39 = tmp18*tmp6;
  const double tmp41 = tmp21*tmp6;
  const double tmp47 = tmp32/(tmp34*tmp6);
  const double tmp48 = tmp28*tmp6;
  const double tmp53 = ((tmp34)*(tmp34));
  const double tmp69 = tmp26*tmp6;
  const double tmp81 = tmp34*tmp76;
  const double tmp13 = tmp12*((tmp6)*(tmp6));
  const double tmp33 = tmp32/((tmp6)*(tmp6));
  const double tmp35 = tmp12*tmp34;
  const double tmp54 = tmp12*tmp53;
  const double tmp58 = tmp32/tmp53;
  const double tmp67 = ((AMPL)*(AMPL)*(AMPL))*tmp53/((tmp9)*(tmp9)*(tmp9));
  const double tmp17 = tmp13*tmp16;
  const double tmp25 = tmp13*tmp24;
  const double tmp36 = tmp16*tmp35;
  const double tmp43 = tmp24*tmp35;
  const double tmp55 = tmp24*tmp54;
  const double tmp56 = tmp16*tmp54;
  const double tmp57 = tmp1*tmp54;
  const double tmp66 = tmp58/tmp24;
  const double tmp68 = ((tmp15)*(tmp15)*(tmp15))*tmp67;
  const double tmp70 = tmp1*tmp15*tmp67;
  const double tmp37 = tmp36*tmp6;
  const double tmp40 = tmp1*tmp35*tmp39;
  const double tmp42 = tmp1*tmp35*tmp41;
  const double tmp44 = tmp39*tmp43;
  const double tmp45 = tmp41*tmp43;
  const double tmp46 = tmp36*tmp41;
  const double tmp49 = tmp43*tmp48;
  const double tmp59 = tmp18*tmp55;
  const double tmp60 = tmp28*tmp56;
  const double tmp61 = tmp18*tmp21*tmp56;
  const double tmp65 = tmp21*tmp55;
  const double tmp71 = (1.0/(tmp48*tmp68 + tmp48*tmp70 + tmp68*tmp69 + tmp69*tmp70));
  const double tmp74 = tmp26*tmp56 + tmp60;
  const double tmp78 = tmp36*tmp39*tmp71;
  const double tmp80 = -tmp43*tmp69 - tmp49;
  const double tmp82 = tmp71*(tmp40 + tmp44);
  const double tmp83 = tmp71*(-tmp42 - tmp45);
  rescaled_BSSN_rfm_basis->aDD00 = tmp33*(BSSN_Cart_basis->AbarDD02*tmp17*tmp19 + BSSN_Cart_basis->AbarDD22*tmp1*tmp13 + tmp17*tmp23 + tmp21*tmp25*tmp30 + tmp25*tmp27 + tmp25*tmp29);
  rescaled_BSSN_rfm_basis->aDD01 = tmp47*(BSSN_Cart_basis->AbarDD02*tmp40 - BSSN_Cart_basis->AbarDD02*tmp44 + BSSN_Cart_basis->AbarDD12*tmp42 - BSSN_Cart_basis->AbarDD12*tmp45 - BSSN_Cart_basis->AbarDD22*tmp37 + tmp27*tmp37 + tmp29*tmp37 + tmp30*tmp46);
  rescaled_BSSN_rfm_basis->aDD02 = tmp47*tmp51*(-BSSN_Cart_basis->AbarDD00*tmp18*tmp45 + BSSN_Cart_basis->AbarDD01*tmp11*tmp24*tmp26*tmp34*tmp6*tmp8 - BSSN_Cart_basis->AbarDD01*tmp49 - BSSN_Cart_basis->AbarDD02*tmp46 + BSSN_Cart_basis->AbarDD11*tmp11*tmp18*tmp21*tmp24*tmp34*tmp6*tmp8 + BSSN_Cart_basis->AbarDD12*tmp0*tmp11*tmp15*tmp18*tmp34*tmp6*tmp8);
  rescaled_BSSN_rfm_basis->aDD11 = tmp58*(-BSSN_Cart_basis->AbarDD02*tmp19*tmp56 + BSSN_Cart_basis->AbarDD22*tmp55 + tmp21*tmp30*tmp57 - tmp23*tmp56 + tmp27*tmp57 + tmp29*tmp57);
  rescaled_BSSN_rfm_basis->aDD12 = tmp51*tmp58*(-BSSN_Cart_basis->AbarDD00*tmp61 + BSSN_Cart_basis->AbarDD01*tmp0*tmp11*tmp15*tmp26*tmp53*tmp8 - BSSN_Cart_basis->AbarDD01*tmp60 + BSSN_Cart_basis->AbarDD02*tmp11*tmp21*tmp24*tmp53*tmp8 + BSSN_Cart_basis->AbarDD11*tmp0*tmp11*tmp15*tmp18*tmp21*tmp53*tmp8 - BSSN_Cart_basis->AbarDD12*tmp59);
  rescaled_BSSN_rfm_basis->aDD22 = tmp66*(BSSN_Cart_basis->AbarDD00*tmp28*tmp55 + BSSN_Cart_basis->AbarDD11*tmp26*tmp55 - tmp30*tmp65);
  rescaled_BSSN_rfm_basis->alpha = BSSN_Cart_basis->alpha;
  rescaled_BSSN_rfm_basis->betU0 = tmp6*tmp76*(BSSN_Cart_basis->BU0*tmp59*tmp71 + BSSN_Cart_basis->BU1*tmp65*tmp71 + BSSN_Cart_basis->BU2*tmp71*tmp74);
  rescaled_BSSN_rfm_basis->betU1 = tmp81*(BSSN_Cart_basis->BU0*tmp78 + BSSN_Cart_basis->BU1*tmp46*tmp71 + BSSN_Cart_basis->BU2*tmp71*tmp80);
  rescaled_BSSN_rfm_basis->betU2 = tmp15*tmp81*(BSSN_Cart_basis->BU0*tmp83 + BSSN_Cart_basis->BU1*tmp82);
  rescaled_BSSN_rfm_basis->cf = BSSN_Cart_basis->cf;
  rescaled_BSSN_rfm_basis->hDD00 = tmp33*(BSSN_Cart_basis->gammabarDD00*tmp25*tmp26 + BSSN_Cart_basis->gammabarDD02*tmp17*tmp19 + BSSN_Cart_basis->gammabarDD11*tmp25*tmp28 + BSSN_Cart_basis->gammabarDD22*tmp1*tmp13 - tmp13 + tmp17*tmp86 + tmp21*tmp25*tmp89);
  rescaled_BSSN_rfm_basis->hDD01 = tmp47*(BSSN_Cart_basis->gammabarDD00*tmp36*tmp69 + BSSN_Cart_basis->gammabarDD02*tmp40 - BSSN_Cart_basis->gammabarDD02*tmp44 + BSSN_Cart_basis->gammabarDD11*tmp36*tmp48 + BSSN_Cart_basis->gammabarDD12*tmp42 - BSSN_Cart_basis->gammabarDD12*tmp45 - BSSN_Cart_basis->gammabarDD22*tmp37 + tmp46*tmp89);
  rescaled_BSSN_rfm_basis->hDD02 = tmp47*tmp51*(-BSSN_Cart_basis->gammabarDD00*tmp18*tmp45 + BSSN_Cart_basis->gammabarDD01*tmp11*tmp24*tmp26*tmp34*tmp6*tmp8 - BSSN_Cart_basis->gammabarDD01*tmp49 - BSSN_Cart_basis->gammabarDD02*tmp46 + BSSN_Cart_basis->gammabarDD11*tmp11*tmp18*tmp21*tmp24*tmp34*tmp6*tmp8 + BSSN_Cart_basis->gammabarDD12*tmp0*tmp11*tmp15*tmp18*tmp34*tmp6*tmp8);
  rescaled_BSSN_rfm_basis->hDD11 = tmp58*(BSSN_Cart_basis->gammabarDD00*tmp26*tmp57 - BSSN_Cart_basis->gammabarDD02*tmp19*tmp56 + BSSN_Cart_basis->gammabarDD11*tmp28*tmp57 + BSSN_Cart_basis->gammabarDD22*tmp55 + tmp21*tmp57*tmp89 - tmp54 - tmp56*tmp86);
  rescaled_BSSN_rfm_basis->hDD12 = tmp51*tmp58*(-BSSN_Cart_basis->gammabarDD00*tmp61 + BSSN_Cart_basis->gammabarDD01*tmp0*tmp11*tmp15*tmp26*tmp53*tmp8 - BSSN_Cart_basis->gammabarDD01*tmp60 + BSSN_Cart_basis->gammabarDD02*tmp11*tmp21*tmp24*tmp53*tmp8 + BSSN_Cart_basis->gammabarDD11*tmp0*tmp11*tmp15*tmp18*tmp21*tmp53*tmp8 - BSSN_Cart_basis->gammabarDD12*tmp59);
  rescaled_BSSN_rfm_basis->hDD22 = tmp66*(BSSN_Cart_basis->gammabarDD00*tmp28*tmp55 + BSSN_Cart_basis->gammabarDD11*tmp26*tmp55 - tmp55 - tmp65*tmp89);
  rescaled_BSSN_rfm_basis->trK = BSSN_Cart_basis->trK;
  rescaled_BSSN_rfm_basis->vetU0 = tmp6*tmp76*(BSSN_Cart_basis->betaU0*tmp59*tmp71 + BSSN_Cart_basis->betaU1*tmp65*tmp71 + BSSN_Cart_basis->betaU2*tmp71*tmp74);
  rescaled_BSSN_rfm_basis->vetU1 = tmp81*(BSSN_Cart_basis->betaU0*tmp78 + BSSN_Cart_basis->betaU1*tmp46*tmp71 + BSSN_Cart_basis->betaU2*tmp71*tmp80);
  rescaled_BSSN_rfm_basis->vetU2 = tmp15*tmp81*(BSSN_Cart_basis->betaU0*tmp83 + BSSN_Cart_basis->betaU1*tmp82);
}
/*
 * Compute lambdaU in SinhSpherical coordinates
 */
static void initial_data_lambdaU_grid_interior(const paramstruct *restrict params, REAL *restrict xx[3], REAL *restrict in_gfs) {
#include "./set_Cparameters.h"

  #pragma omp parallel for
  for (int i2 = NGHOSTS; i2 < NGHOSTS+Nxx2; i2++) {
    const REAL xx2 = xx[2][i2];
    for (int i1 = NGHOSTS; i1 < NGHOSTS+Nxx1; i1++) {
      const REAL xx1 = xx[1][i1];
      for (int i0 = NGHOSTS; i0 < NGHOSTS+Nxx0; i0++) {
        const REAL xx0 = xx[0][i0];
        /*
         * NRPy+ Finite Difference Code Generation, Step 1 of 2: Read from main memory and compute finite difference stencils:
         */
        const double hDD00_i0_i1m4_i2 = in_gfs[IDX4S(HDD00GF, i0,i1-4,i2)];
        const double hDD00_i0_i1m3_i2 = in_gfs[IDX4S(HDD00GF, i0,i1-3,i2)];
        const double hDD00_i0_i1m2_i2 = in_gfs[IDX4S(HDD00GF, i0,i1-2,i2)];
        const double hDD00_i0_i1m1_i2 = in_gfs[IDX4S(HDD00GF, i0,i1-1,i2)];
        const double hDD00_i0m4_i1_i2 = in_gfs[IDX4S(HDD00GF, i0-4,i1,i2)];
        const double hDD00_i0m3_i1_i2 = in_gfs[IDX4S(HDD00GF, i0-3,i1,i2)];
        const double hDD00_i0m2_i1_i2 = in_gfs[IDX4S(HDD00GF, i0-2,i1,i2)];
        const double hDD00_i0m1_i1_i2 = in_gfs[IDX4S(HDD00GF, i0-1,i1,i2)];
        const double hDD00 = in_gfs[IDX4S(HDD00GF, i0,i1,i2)];
        const double hDD00_i0p1_i1_i2 = in_gfs[IDX4S(HDD00GF, i0+1,i1,i2)];
        const double hDD00_i0p2_i1_i2 = in_gfs[IDX4S(HDD00GF, i0+2,i1,i2)];
        const double hDD00_i0p3_i1_i2 = in_gfs[IDX4S(HDD00GF, i0+3,i1,i2)];
        const double hDD00_i0p4_i1_i2 = in_gfs[IDX4S(HDD00GF, i0+4,i1,i2)];
        const double hDD00_i0_i1p1_i2 = in_gfs[IDX4S(HDD00GF, i0,i1+1,i2)];
        const double hDD00_i0_i1p2_i2 = in_gfs[IDX4S(HDD00GF, i0,i1+2,i2)];
        const double hDD00_i0_i1p3_i2 = in_gfs[IDX4S(HDD00GF, i0,i1+3,i2)];
        const double hDD00_i0_i1p4_i2 = in_gfs[IDX4S(HDD00GF, i0,i1+4,i2)];
        const double hDD01_i0_i1m4_i2 = in_gfs[IDX4S(HDD01GF, i0,i1-4,i2)];
        const double hDD01_i0_i1m3_i2 = in_gfs[IDX4S(HDD01GF, i0,i1-3,i2)];
        const double hDD01_i0_i1m2_i2 = in_gfs[IDX4S(HDD01GF, i0,i1-2,i2)];
        const double hDD01_i0_i1m1_i2 = in_gfs[IDX4S(HDD01GF, i0,i1-1,i2)];
        const double hDD01_i0m4_i1_i2 = in_gfs[IDX4S(HDD01GF, i0-4,i1,i2)];
        const double hDD01_i0m3_i1_i2 = in_gfs[IDX4S(HDD01GF, i0-3,i1,i2)];
        const double hDD01_i0m2_i1_i2 = in_gfs[IDX4S(HDD01GF, i0-2,i1,i2)];
        const double hDD01_i0m1_i1_i2 = in_gfs[IDX4S(HDD01GF, i0-1,i1,i2)];
        const double hDD01 = in_gfs[IDX4S(HDD01GF, i0,i1,i2)];
        const double hDD01_i0p1_i1_i2 = in_gfs[IDX4S(HDD01GF, i0+1,i1,i2)];
        const double hDD01_i0p2_i1_i2 = in_gfs[IDX4S(HDD01GF, i0+2,i1,i2)];
        const double hDD01_i0p3_i1_i2 = in_gfs[IDX4S(HDD01GF, i0+3,i1,i2)];
        const double hDD01_i0p4_i1_i2 = in_gfs[IDX4S(HDD01GF, i0+4,i1,i2)];
        const double hDD01_i0_i1p1_i2 = in_gfs[IDX4S(HDD01GF, i0,i1+1,i2)];
        const double hDD01_i0_i1p2_i2 = in_gfs[IDX4S(HDD01GF, i0,i1+2,i2)];
        const double hDD01_i0_i1p3_i2 = in_gfs[IDX4S(HDD01GF, i0,i1+3,i2)];
        const double hDD01_i0_i1p4_i2 = in_gfs[IDX4S(HDD01GF, i0,i1+4,i2)];
        const double hDD02_i0_i1m4_i2 = in_gfs[IDX4S(HDD02GF, i0,i1-4,i2)];
        const double hDD02_i0_i1m3_i2 = in_gfs[IDX4S(HDD02GF, i0,i1-3,i2)];
        const double hDD02_i0_i1m2_i2 = in_gfs[IDX4S(HDD02GF, i0,i1-2,i2)];
        const double hDD02_i0_i1m1_i2 = in_gfs[IDX4S(HDD02GF, i0,i1-1,i2)];
        const double hDD02_i0m4_i1_i2 = in_gfs[IDX4S(HDD02GF, i0-4,i1,i2)];
        const double hDD02_i0m3_i1_i2 = in_gfs[IDX4S(HDD02GF, i0-3,i1,i2)];
        const double hDD02_i0m2_i1_i2 = in_gfs[IDX4S(HDD02GF, i0-2,i1,i2)];
        const double hDD02_i0m1_i1_i2 = in_gfs[IDX4S(HDD02GF, i0-1,i1,i2)];
        const double hDD02 = in_gfs[IDX4S(HDD02GF, i0,i1,i2)];
        const double hDD02_i0p1_i1_i2 = in_gfs[IDX4S(HDD02GF, i0+1,i1,i2)];
        const double hDD02_i0p2_i1_i2 = in_gfs[IDX4S(HDD02GF, i0+2,i1,i2)];
        const double hDD02_i0p3_i1_i2 = in_gfs[IDX4S(HDD02GF, i0+3,i1,i2)];
        const double hDD02_i0p4_i1_i2 = in_gfs[IDX4S(HDD02GF, i0+4,i1,i2)];
        const double hDD02_i0_i1p1_i2 = in_gfs[IDX4S(HDD02GF, i0,i1+1,i2)];
        const double hDD02_i0_i1p2_i2 = in_gfs[IDX4S(HDD02GF, i0,i1+2,i2)];
        const double hDD02_i0_i1p3_i2 = in_gfs[IDX4S(HDD02GF, i0,i1+3,i2)];
        const double hDD02_i0_i1p4_i2 = in_gfs[IDX4S(HDD02GF, i0,i1+4,i2)];
        const double hDD11_i0_i1m4_i2 = in_gfs[IDX4S(HDD11GF, i0,i1-4,i2)];
        const double hDD11_i0_i1m3_i2 = in_gfs[IDX4S(HDD11GF, i0,i1-3,i2)];
        const double hDD11_i0_i1m2_i2 = in_gfs[IDX4S(HDD11GF, i0,i1-2,i2)];
        const double hDD11_i0_i1m1_i2 = in_gfs[IDX4S(HDD11GF, i0,i1-1,i2)];
        const double hDD11_i0m4_i1_i2 = in_gfs[IDX4S(HDD11GF, i0-4,i1,i2)];
        const double hDD11_i0m3_i1_i2 = in_gfs[IDX4S(HDD11GF, i0-3,i1,i2)];
        const double hDD11_i0m2_i1_i2 = in_gfs[IDX4S(HDD11GF, i0-2,i1,i2)];
        const double hDD11_i0m1_i1_i2 = in_gfs[IDX4S(HDD11GF, i0-1,i1,i2)];
        const double hDD11 = in_gfs[IDX4S(HDD11GF, i0,i1,i2)];
        const double hDD11_i0p1_i1_i2 = in_gfs[IDX4S(HDD11GF, i0+1,i1,i2)];
        const double hDD11_i0p2_i1_i2 = in_gfs[IDX4S(HDD11GF, i0+2,i1,i2)];
        const double hDD11_i0p3_i1_i2 = in_gfs[IDX4S(HDD11GF, i0+3,i1,i2)];
        const double hDD11_i0p4_i1_i2 = in_gfs[IDX4S(HDD11GF, i0+4,i1,i2)];
        const double hDD11_i0_i1p1_i2 = in_gfs[IDX4S(HDD11GF, i0,i1+1,i2)];
        const double hDD11_i0_i1p2_i2 = in_gfs[IDX4S(HDD11GF, i0,i1+2,i2)];
        const double hDD11_i0_i1p3_i2 = in_gfs[IDX4S(HDD11GF, i0,i1+3,i2)];
        const double hDD11_i0_i1p4_i2 = in_gfs[IDX4S(HDD11GF, i0,i1+4,i2)];
        const double hDD12_i0_i1m4_i2 = in_gfs[IDX4S(HDD12GF, i0,i1-4,i2)];
        const double hDD12_i0_i1m3_i2 = in_gfs[IDX4S(HDD12GF, i0,i1-3,i2)];
        const double hDD12_i0_i1m2_i2 = in_gfs[IDX4S(HDD12GF, i0,i1-2,i2)];
        const double hDD12_i0_i1m1_i2 = in_gfs[IDX4S(HDD12GF, i0,i1-1,i2)];
        const double hDD12_i0m4_i1_i2 = in_gfs[IDX4S(HDD12GF, i0-4,i1,i2)];
        const double hDD12_i0m3_i1_i2 = in_gfs[IDX4S(HDD12GF, i0-3,i1,i2)];
        const double hDD12_i0m2_i1_i2 = in_gfs[IDX4S(HDD12GF, i0-2,i1,i2)];
        const double hDD12_i0m1_i1_i2 = in_gfs[IDX4S(HDD12GF, i0-1,i1,i2)];
        const double hDD12 = in_gfs[IDX4S(HDD12GF, i0,i1,i2)];
        const double hDD12_i0p1_i1_i2 = in_gfs[IDX4S(HDD12GF, i0+1,i1,i2)];
        const double hDD12_i0p2_i1_i2 = in_gfs[IDX4S(HDD12GF, i0+2,i1,i2)];
        const double hDD12_i0p3_i1_i2 = in_gfs[IDX4S(HDD12GF, i0+3,i1,i2)];
        const double hDD12_i0p4_i1_i2 = in_gfs[IDX4S(HDD12GF, i0+4,i1,i2)];
        const double hDD12_i0_i1p1_i2 = in_gfs[IDX4S(HDD12GF, i0,i1+1,i2)];
        const double hDD12_i0_i1p2_i2 = in_gfs[IDX4S(HDD12GF, i0,i1+2,i2)];
        const double hDD12_i0_i1p3_i2 = in_gfs[IDX4S(HDD12GF, i0,i1+3,i2)];
        const double hDD12_i0_i1p4_i2 = in_gfs[IDX4S(HDD12GF, i0,i1+4,i2)];
        const double hDD22_i0_i1m4_i2 = in_gfs[IDX4S(HDD22GF, i0,i1-4,i2)];
        const double hDD22_i0_i1m3_i2 = in_gfs[IDX4S(HDD22GF, i0,i1-3,i2)];
        const double hDD22_i0_i1m2_i2 = in_gfs[IDX4S(HDD22GF, i0,i1-2,i2)];
        const double hDD22_i0_i1m1_i2 = in_gfs[IDX4S(HDD22GF, i0,i1-1,i2)];
        const double hDD22_i0m4_i1_i2 = in_gfs[IDX4S(HDD22GF, i0-4,i1,i2)];
        const double hDD22_i0m3_i1_i2 = in_gfs[IDX4S(HDD22GF, i0-3,i1,i2)];
        const double hDD22_i0m2_i1_i2 = in_gfs[IDX4S(HDD22GF, i0-2,i1,i2)];
        const double hDD22_i0m1_i1_i2 = in_gfs[IDX4S(HDD22GF, i0-1,i1,i2)];
        const double hDD22 = in_gfs[IDX4S(HDD22GF, i0,i1,i2)];
        const double hDD22_i0p1_i1_i2 = in_gfs[IDX4S(HDD22GF, i0+1,i1,i2)];
        const double hDD22_i0p2_i1_i2 = in_gfs[IDX4S(HDD22GF, i0+2,i1,i2)];
        const double hDD22_i0p3_i1_i2 = in_gfs[IDX4S(HDD22GF, i0+3,i1,i2)];
        const double hDD22_i0p4_i1_i2 = in_gfs[IDX4S(HDD22GF, i0+4,i1,i2)];
        const double hDD22_i0_i1p1_i2 = in_gfs[IDX4S(HDD22GF, i0,i1+1,i2)];
        const double hDD22_i0_i1p2_i2 = in_gfs[IDX4S(HDD22GF, i0,i1+2,i2)];
        const double hDD22_i0_i1p3_i2 = in_gfs[IDX4S(HDD22GF, i0,i1+3,i2)];
        const double hDD22_i0_i1p4_i2 = in_gfs[IDX4S(HDD22GF, i0,i1+4,i2)];
        const double FDPart1_Rational_4_5 = 4.0/5.0;
        const double FDPart1_Rational_4_105 = 4.0/105.0;
        const double FDPart1_Rational_1_5 = 1.0/5.0;
        const double FDPart1_Rational_1_280 = 1.0/280.0;
        const double hDD_dD000 = invdx0*(FDPart1_Rational_1_280*(hDD00_i0m4_i1_i2 - hDD00_i0p4_i1_i2) + FDPart1_Rational_1_5*(hDD00_i0m2_i1_i2 - hDD00_i0p2_i1_i2) + FDPart1_Rational_4_105*(-hDD00_i0m3_i1_i2 + hDD00_i0p3_i1_i2) + FDPart1_Rational_4_5*(-hDD00_i0m1_i1_i2 + hDD00_i0p1_i1_i2));
        const double hDD_dD001 = invdx1*(FDPart1_Rational_1_280*(hDD00_i0_i1m4_i2 - hDD00_i0_i1p4_i2) + FDPart1_Rational_1_5*(hDD00_i0_i1m2_i2 - hDD00_i0_i1p2_i2) + FDPart1_Rational_4_105*(-hDD00_i0_i1m3_i2 + hDD00_i0_i1p3_i2) + FDPart1_Rational_4_5*(-hDD00_i0_i1m1_i2 + hDD00_i0_i1p1_i2));
        const double hDD_dD010 = invdx0*(FDPart1_Rational_1_280*(hDD01_i0m4_i1_i2 - hDD01_i0p4_i1_i2) + FDPart1_Rational_1_5*(hDD01_i0m2_i1_i2 - hDD01_i0p2_i1_i2) + FDPart1_Rational_4_105*(-hDD01_i0m3_i1_i2 + hDD01_i0p3_i1_i2) + FDPart1_Rational_4_5*(-hDD01_i0m1_i1_i2 + hDD01_i0p1_i1_i2));
        const double hDD_dD011 = invdx1*(FDPart1_Rational_1_280*(hDD01_i0_i1m4_i2 - hDD01_i0_i1p4_i2) + FDPart1_Rational_1_5*(hDD01_i0_i1m2_i2 - hDD01_i0_i1p2_i2) + FDPart1_Rational_4_105*(-hDD01_i0_i1m3_i2 + hDD01_i0_i1p3_i2) + FDPart1_Rational_4_5*(-hDD01_i0_i1m1_i2 + hDD01_i0_i1p1_i2));
        const double hDD_dD020 = invdx0*(FDPart1_Rational_1_280*(hDD02_i0m4_i1_i2 - hDD02_i0p4_i1_i2) + FDPart1_Rational_1_5*(hDD02_i0m2_i1_i2 - hDD02_i0p2_i1_i2) + FDPart1_Rational_4_105*(-hDD02_i0m3_i1_i2 + hDD02_i0p3_i1_i2) + FDPart1_Rational_4_5*(-hDD02_i0m1_i1_i2 + hDD02_i0p1_i1_i2));
        const double hDD_dD021 = invdx1*(FDPart1_Rational_1_280*(hDD02_i0_i1m4_i2 - hDD02_i0_i1p4_i2) + FDPart1_Rational_1_5*(hDD02_i0_i1m2_i2 - hDD02_i0_i1p2_i2) + FDPart1_Rational_4_105*(-hDD02_i0_i1m3_i2 + hDD02_i0_i1p3_i2) + FDPart1_Rational_4_5*(-hDD02_i0_i1m1_i2 + hDD02_i0_i1p1_i2));
        const double hDD_dD110 = invdx0*(FDPart1_Rational_1_280*(hDD11_i0m4_i1_i2 - hDD11_i0p4_i1_i2) + FDPart1_Rational_1_5*(hDD11_i0m2_i1_i2 - hDD11_i0p2_i1_i2) + FDPart1_Rational_4_105*(-hDD11_i0m3_i1_i2 + hDD11_i0p3_i1_i2) + FDPart1_Rational_4_5*(-hDD11_i0m1_i1_i2 + hDD11_i0p1_i1_i2));
        const double hDD_dD111 = invdx1*(FDPart1_Rational_1_280*(hDD11_i0_i1m4_i2 - hDD11_i0_i1p4_i2) + FDPart1_Rational_1_5*(hDD11_i0_i1m2_i2 - hDD11_i0_i1p2_i2) + FDPart1_Rational_4_105*(-hDD11_i0_i1m3_i2 + hDD11_i0_i1p3_i2) + FDPart1_Rational_4_5*(-hDD11_i0_i1m1_i2 + hDD11_i0_i1p1_i2));
        const double hDD_dD120 = invdx0*(FDPart1_Rational_1_280*(hDD12_i0m4_i1_i2 - hDD12_i0p4_i1_i2) + FDPart1_Rational_1_5*(hDD12_i0m2_i1_i2 - hDD12_i0p2_i1_i2) + FDPart1_Rational_4_105*(-hDD12_i0m3_i1_i2 + hDD12_i0p3_i1_i2) + FDPart1_Rational_4_5*(-hDD12_i0m1_i1_i2 + hDD12_i0p1_i1_i2));
        const double hDD_dD121 = invdx1*(FDPart1_Rational_1_280*(hDD12_i0_i1m4_i2 - hDD12_i0_i1p4_i2) + FDPart1_Rational_1_5*(hDD12_i0_i1m2_i2 - hDD12_i0_i1p2_i2) + FDPart1_Rational_4_105*(-hDD12_i0_i1m3_i2 + hDD12_i0_i1p3_i2) + FDPart1_Rational_4_5*(-hDD12_i0_i1m1_i2 + hDD12_i0_i1p1_i2));
        const double hDD_dD220 = invdx0*(FDPart1_Rational_1_280*(hDD22_i0m4_i1_i2 - hDD22_i0p4_i1_i2) + FDPart1_Rational_1_5*(hDD22_i0m2_i1_i2 - hDD22_i0p2_i1_i2) + FDPart1_Rational_4_105*(-hDD22_i0m3_i1_i2 + hDD22_i0p3_i1_i2) + FDPart1_Rational_4_5*(-hDD22_i0m1_i1_i2 + hDD22_i0p1_i1_i2));
        const double hDD_dD221 = invdx1*(FDPart1_Rational_1_280*(hDD22_i0_i1m4_i2 - hDD22_i0_i1p4_i2) + FDPart1_Rational_1_5*(hDD22_i0_i1m2_i2 - hDD22_i0_i1p2_i2) + FDPart1_Rational_4_105*(-hDD22_i0_i1m3_i2 + hDD22_i0_i1p3_i2) + FDPart1_Rational_4_5*(-hDD22_i0_i1m1_i2 + hDD22_i0_i1p1_i2));
        /*
         * NRPy+ Finite Difference Code Generation, Step 2 of 2: Evaluate SymPy expressions and write to main memory:
         */
        const double FDPart30 = (1.0/(SINHW));
        const double FDPart37 = sin(xx1);
        const double FDPart311 = ((AMPL)*(AMPL));
        const double FDPart319 = cos(xx1);
        const double FDPart381 = (1.0/((SINHW)*(SINHW)));
        const double FDPart31 = FDPart30*xx0;
        const double FDPart38 = ((FDPart37)*(FDPart37));
        const double FDPart312 = exp(FDPart30) - exp(-FDPart30);
        const double FDPart321 = 2*FDPart30;
        const double FDPart32 = exp(FDPart31);
        const double FDPart34 = exp(-FDPart31);
        const double FDPart313 = ((FDPart312)*(FDPart312));
        const double FDPart322 = exp(FDPart321) - 1;
        const double FDPart323 = exp(2*FDPart31);
        const double FDPart328 = ((AMPL)*(AMPL)*(AMPL)*(AMPL))/((FDPart312)*(FDPart312)*(FDPart312)*(FDPart312));
        const double FDPart389 = AMPL/FDPart312;
        const double FDPart39 = FDPart32 - FDPart34;
        const double FDPart314 = (1.0/(FDPart313));
        const double FDPart36 = FDPart30*FDPart32 + FDPart30*FDPart34;
        const double FDPart310 = ((FDPart39)*(FDPart39));
        const double FDPart315 = FDPart311*FDPart314;
        const double FDPart326 = ((FDPart323 - 1)*(FDPart323 - 1))*exp(-FDPart321*(xx0 - 1))*sin(2*xx1)/((FDPart322)*(FDPart322));
        const double FDPart336 = ((FDPart39)*(FDPart39)*(FDPart39)*(FDPart39));
        const double FDPart359 = (FDPart323 - 1)*(FDPart323 + 1)*exp(-FDPart321*(xx0 - 1))/((FDPart322)*(FDPart322));
        const double FDPart316 = FDPart310*FDPart315;
        const double FDPart330 = FDPart36*((FDPart39)*(FDPart39)*(FDPart39));
        const double FDPart332 = FDPart315*FDPart39;
        const double FDPart337 = ((FDPart36)*(FDPart36));
        const double FDPart341 = FDPart328*FDPart336*FDPart38*((hDD12)*(hDD12));
        const double FDPart360 = FDPart311*FDPart321*FDPart359;
        const double FDPart380 = FDPart359/((SINHW)*(SINHW)*(SINHW));
        const double FDPart392 = FDPart313/FDPart310;
        const double FDPart317 = FDPart316*FDPart38;
        const double FDPart318 = FDPart316*FDPart37;
        const double FDPart331 = FDPart316*hDD11 + FDPart316;
        const double FDPart333 = FDPart332*FDPart36;
        const double FDPart338 = FDPart315*FDPart337;
        const double FDPart342 = FDPart310*FDPart328*FDPart337;
        const double FDPart350 = FDPart332*(2*FDPart30*FDPart32 + 2*FDPart30*FDPart34);
        const double FDPart366 = FDPart313/FDPart337;
        const double FDPart376 = FDPart316*hDD_dD111;
        const double FDPart386 = FDPart332*(FDPart32*FDPart381 - FDPart34*FDPart381);
        const double FDPart393 = (1.0/2.0)*FDPart326*FDPart392;
        const double FDPart394 = -FDPart30*FDPart359*FDPart392;
        const double FDPart327 = FDPart311*FDPart326 + FDPart317*hDD_dD221 + 2*FDPart318*FDPart319*hDD22;
        const double FDPart339 = FDPart338*hDD00 + FDPart338;
        const double FDPart343 = FDPart342*FDPart38*((hDD02)*(hDD02));
        const double FDPart344 = FDPart317*hDD22 + FDPart317;
        const double FDPart345 = FDPart342*((hDD01)*(hDD01));
        const double FDPart351 = FDPart350*FDPart37*hDD12;
        const double FDPart361 = FDPart317*hDD_dD220 + FDPart350*FDPart38*hDD22 + FDPart360*FDPart38;
        const double FDPart368 = FDPart30*FDPart359*FDPart366;
        const double FDPart372 = FDPart338*hDD_dD001;
        const double FDPart373 = FDPart316*hDD_dD110 + FDPart350*hDD11 + FDPart360;
        const double FDPart377 = 2*FDPart316*FDPart319*hDD12 + 2*FDPart318*hDD_dD121;
        const double FDPart384 = 2*FDPart311*FDPart380 + FDPart315*FDPart36*hDD00*(2*FDPart32*FDPart381 - 2*FDPart34*FDPart381) + FDPart338*hDD_dD000;
        const double FDPart335 = FDPart328*FDPart330*FDPart37*hDD01*hDD12 - FDPart331*FDPart333*FDPart37*hDD02;
        const double FDPart346 = (1.0/(2*pow(AMPL, 6)*FDPart336*FDPart337*FDPart38*hDD01*hDD02*hDD12/pow(FDPart312, 6) + FDPart331*FDPart339*FDPart344 - FDPart331*FDPart343 - FDPart339*FDPart341 - FDPart344*FDPart345));
        const double FDPart352 = FDPart319*FDPart333*hDD02 + FDPart333*FDPart37*hDD_dD021;
        const double FDPart356 = -FDPart318*FDPart339*hDD12 + FDPart342*FDPart37*hDD01*hDD02;
        const double FDPart363 = FDPart328*FDPart330*FDPart38*hDD02*hDD12 - FDPart333*FDPart344*hDD01;
        const double FDPart378 = 2*FDPart311*FDPart314*FDPart36*FDPart39*hDD_dD011 - FDPart373;
        const double FDPart387 = 2*FDPart333*FDPart37*hDD_dD020 + 2*hDD02*(FDPart338*FDPart37 + FDPart37*FDPart386);
        const double FDPart388 = 2*FDPart333*hDD_dD010 - FDPart372 + 2*hDD01*(FDPart338 + FDPart386);
        const double FDPart347 = (1.0/2.0)*FDPart346;
        const double FDPart353 = -FDPart318*hDD_dD120 - FDPart351 + FDPart352;
        const double FDPart354 = FDPart346*(FDPart331*FDPart344 - FDPart341);
        const double FDPart357 = 2*FDPart346;
        const double FDPart371 = FDPart346*(FDPart331*FDPart339 - FDPart345);
        const double FDPart374 = FDPart318*hDD_dD120 + FDPart351 + FDPart352;
        const double FDPart379 = FDPart346*(FDPart339*FDPart344 - FDPart343);
        const double FDPart348 = FDPart335*FDPart347;
        const double FDPart355 = (1.0/2.0)*FDPart354;
        const double FDPart358 = FDPart356*FDPart357;
        const double FDPart364 = FDPart347*FDPart363;
        const double FDPart365 = FDPart335*FDPart357;
        const double FDPart375 = FDPart357*FDPart363;
        const double FDPart390 = FDPart347*FDPart356;
        const double FDPart391 = (1.0/2.0)*FDPart379;
        const double FDPart396 = (1.0/2.0)*FDPart371;
        in_gfs[IDX4S(LAMBDAU0GF, i0, i1, i2)] = FDPart36*FDPart389*(FDPart354*(FDPart348*FDPart387 + FDPart355*FDPart384 + FDPart364*FDPart388 - FDPart366*FDPart380) + FDPart358*(FDPart327*FDPart348 + FDPart353*FDPart355) + FDPart365*(FDPart348*FDPart361 - FDPart353*FDPart364) + FDPart371*(-FDPart327*FDPart364 - FDPart355*FDPart361 + FDPart368*FDPart38) + FDPart375*(FDPart348*FDPart374 + FDPart355*FDPart372 + FDPart364*FDPart373) + FDPart379*(FDPart348*FDPart377 + FDPart355*FDPart378 + FDPart364*FDPart376 + FDPart368));
        in_gfs[IDX4S(LAMBDAU1GF, i0, i1, i2)] = FDPart389*FDPart39*(FDPart354*(FDPart364*FDPart384 + FDPart387*FDPart390 + FDPart388*FDPart391) + FDPart358*(FDPart327*FDPart390 + FDPart353*FDPart364) + FDPart365*(-FDPart353*FDPart391 + FDPart361*FDPart390) + FDPart371*(-FDPart327*FDPart391 - FDPart361*FDPart364 + FDPart393) + FDPart375*(FDPart364*FDPart372 + FDPart373*FDPart391 + FDPart374*FDPart390 + FDPart394) + FDPart379*(FDPart364*FDPart378 + FDPart376*FDPart391 + FDPart377*FDPart390));
        in_gfs[IDX4S(LAMBDAU2GF, i0, i1, i2)] = FDPart37*FDPart389*FDPart39*(FDPart354*(FDPart348*FDPart384 + FDPart387*FDPart396 + FDPart388*FDPart390) + FDPart358*(FDPart327*FDPart396 + FDPart348*FDPart353 - FDPart393/FDPart38) + FDPart365*(-FDPart353*FDPart390 + FDPart361*FDPart396 + FDPart394) + FDPart371*(-FDPart327*FDPart390 - FDPart348*FDPart361) + FDPart375*(FDPart348*FDPart372 + FDPart373*FDPart390 + FDPart374*FDPart396) + FDPart379*(FDPart348*FDPart378 + FDPart376*FDPart390 + FDPart377*FDPart396));
        
      } // END LOOP: for (int i0 = NGHOSTS; i0 < NGHOSTS+Nxx0; i0++)
    } // END LOOP: for (int i1 = NGHOSTS; i1 < NGHOSTS+Nxx1; i1++)
  } // END LOOP: for (int i2 = NGHOSTS; i2 < NGHOSTS+Nxx2; i2++)
}

/*
 * Read in ADM initial data in the Cartesian basis, and convert to BSSN data in SinhSpherical coordinates
 */
void initial_data_reader__convert_ADM_Cartesian_to_BSSN(griddata_struct *restrict griddata, ID_persist_struct *restrict ID_persist,
                                                             void ID_function(const paramstruct *params, const REAL xCart[3],
                                                                              const ID_persist_struct *restrict ID_persist,
                                                                              initial_data_struct *restrict initial_data)) {


  const int Nxx_plus_2NGHOSTS0 = griddata->params.Nxx_plus_2NGHOSTS0;
  const int Nxx_plus_2NGHOSTS1 = griddata->params.Nxx_plus_2NGHOSTS1;
  const int Nxx_plus_2NGHOSTS2 = griddata->params.Nxx_plus_2NGHOSTS2;

  LOOP_OMP("omp parallel for", i0,0,Nxx_plus_2NGHOSTS0, i1,0,Nxx_plus_2NGHOSTS1, i2,0,Nxx_plus_2NGHOSTS2) {
    // xCart is the global Cartesian coordinate, which accounts for any grid offsets from the origin.
    REAL xCart[3];  xx_to_Cart(&griddata->params, griddata->xx, i0,i1,i2, xCart);

    // Read or compute initial data at destination point xCart
    initial_data_struct initial_data;
    ID_function(&griddata->params, xCart, ID_persist, &initial_data);

    ADM_Cart_basis_struct ADM_Cart_basis;
    ADM_SphorCart_to_Cart(&griddata->params, xCart, &initial_data, &ADM_Cart_basis);

    BSSN_Cart_basis_struct BSSN_Cart_basis;
    ADM_Cart_to_BSSN_Cart(&griddata->params, xCart, &ADM_Cart_basis, &BSSN_Cart_basis);

    rescaled_BSSN_rfm_basis_struct rescaled_BSSN_rfm_basis;
    BSSN_Cart_to_rescaled_BSSN_rfm(&griddata->params, xCart, &BSSN_Cart_basis, &rescaled_BSSN_rfm_basis);

    const int idx3 = IDX3S(i0,i1,i2);

    // Output data to gridfunctions
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ADD00GF, idx3)] = rescaled_BSSN_rfm_basis.aDD00;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ADD01GF, idx3)] = rescaled_BSSN_rfm_basis.aDD01;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ADD02GF, idx3)] = rescaled_BSSN_rfm_basis.aDD02;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ADD11GF, idx3)] = rescaled_BSSN_rfm_basis.aDD11;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ADD12GF, idx3)] = rescaled_BSSN_rfm_basis.aDD12;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ADD22GF, idx3)] = rescaled_BSSN_rfm_basis.aDD22;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(ALPHAGF, idx3)] = rescaled_BSSN_rfm_basis.alpha;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(BETU0GF, idx3)] = rescaled_BSSN_rfm_basis.betU0;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(BETU1GF, idx3)] = rescaled_BSSN_rfm_basis.betU1;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(BETU2GF, idx3)] = rescaled_BSSN_rfm_basis.betU2;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(CFGF, idx3)] = rescaled_BSSN_rfm_basis.cf;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(HDD00GF, idx3)] = rescaled_BSSN_rfm_basis.hDD00;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(HDD01GF, idx3)] = rescaled_BSSN_rfm_basis.hDD01;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(HDD02GF, idx3)] = rescaled_BSSN_rfm_basis.hDD02;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(HDD11GF, idx3)] = rescaled_BSSN_rfm_basis.hDD11;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(HDD12GF, idx3)] = rescaled_BSSN_rfm_basis.hDD12;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(HDD22GF, idx3)] = rescaled_BSSN_rfm_basis.hDD22;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(TRKGF, idx3)] = rescaled_BSSN_rfm_basis.trK;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(VETU0GF, idx3)] = rescaled_BSSN_rfm_basis.vetU0;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(VETU1GF, idx3)] = rescaled_BSSN_rfm_basis.vetU1;
    griddata->gridfuncs.y_n_gfs[IDX4ptS(VETU2GF, idx3)] = rescaled_BSSN_rfm_basis.vetU2;

  } // END LOOP over all gridpoints on given grid

  initial_data_lambdaU_grid_interior(&griddata->params, griddata->xx, griddata->gridfuncs.y_n_gfs);
}
