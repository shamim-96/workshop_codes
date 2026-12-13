#include "./NRPy_basic_defines.h"
#include "./NRPy_function_prototypes.h"
#include "finite_difference_functions.h"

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
  const double tmp2 = sin(xx1);
  const double tmp4 = cos(xx2);
  const double tmp7 = sin(xx2);
  const double tmp16 = (1.0/(xx0));
  const double tmp32 = ((xx0)*(xx0));
  const double tmp1 = ((tmp0)*(tmp0));
  const double tmp3 = tmp0*tmp2;
  const double tmp5 = 2*tmp4;
  const double tmp8 = 2*tmp7;
  const double tmp9 = ((tmp2)*(tmp2));
  const double tmp10 = ((tmp4)*(tmp4));
  const double tmp12 = ((tmp7)*(tmp7));
  const double tmp17 = tmp2*xx0;
  const double tmp19 = tmp4*xx0;
  const double tmp21 = tmp7*xx0;
  const double tmp30 = (1.0/(tmp2));
  const double tmp33 = (1.0/(tmp32));
  const double tmp49 = ((tmp2)*(tmp2)*(tmp2))*tmp32;
  const double tmp11 = tmp10*tmp9;
  const double tmp13 = tmp12*tmp9;
  const double tmp14 = BSSN_Cart_basis->AbarDD01*tmp5;
  const double tmp18 = tmp0*tmp17;
  const double tmp20 = tmp1*tmp19;
  const double tmp22 = tmp1*tmp21;
  const double tmp23 = tmp19*tmp9;
  const double tmp24 = tmp21*tmp9;
  const double tmp27 = tmp21*tmp3;
  const double tmp34 = tmp32*tmp9;
  const double tmp36 = tmp0*tmp2*tmp32;
  const double tmp38 = tmp1*tmp32;
  const double tmp48 = tmp33/tmp9;
  const double tmp62 = BSSN_Cart_basis->gammabarDD01*tmp5;
  const double tmp28 = tmp13*xx0;
  const double tmp39 = tmp12*tmp38;
  const double tmp41 = tmp34*tmp4;
  const double tmp42 = tmp12*tmp36;
  const double tmp43 = tmp36*tmp4*tmp7;
  const double tmp47 = tmp34*tmp7;
  const double tmp51 = (1.0/(tmp10*tmp2*tmp38 + tmp10*tmp49 + tmp12*tmp49 + tmp2*tmp39));
  const double tmp54 = tmp0*tmp10*tmp2*tmp32 + tmp42;
  const double tmp58 = -tmp11*xx0 - tmp28;
  const double tmp56 = tmp19*tmp3*tmp51;
  const double tmp59 = tmp51*(tmp20 + tmp23);
  const double tmp60 = tmp51*(-tmp22 - tmp24);
  rescaled_BSSN_rfm_basis->aDD00 = BSSN_Cart_basis->AbarDD00*tmp11 + BSSN_Cart_basis->AbarDD02*tmp3*tmp5 + BSSN_Cart_basis->AbarDD11*tmp13 + BSSN_Cart_basis->AbarDD12*tmp3*tmp8 + BSSN_Cart_basis->AbarDD22*tmp1 + tmp14*tmp7*tmp9;
  rescaled_BSSN_rfm_basis->aDD01 = tmp16*(BSSN_Cart_basis->AbarDD00*tmp10*tmp18 + BSSN_Cart_basis->AbarDD02*tmp20 - BSSN_Cart_basis->AbarDD02*tmp23 + BSSN_Cart_basis->AbarDD11*tmp12*tmp18 + BSSN_Cart_basis->AbarDD12*tmp22 - BSSN_Cart_basis->AbarDD12*tmp24 - BSSN_Cart_basis->AbarDD22*tmp18 + tmp14*tmp27);
  rescaled_BSSN_rfm_basis->aDD02 = tmp16*tmp30*(-BSSN_Cart_basis->AbarDD00*tmp24*tmp4 + BSSN_Cart_basis->AbarDD01*tmp10*tmp9*xx0 - BSSN_Cart_basis->AbarDD01*tmp28 - BSSN_Cart_basis->AbarDD02*tmp27 + BSSN_Cart_basis->AbarDD11*tmp4*tmp7*tmp9*xx0 + BSSN_Cart_basis->AbarDD12*tmp0*tmp2*tmp4*xx0);
  rescaled_BSSN_rfm_basis->aDD11 = tmp33*(BSSN_Cart_basis->AbarDD00*tmp10*tmp38 - BSSN_Cart_basis->AbarDD02*tmp36*tmp5 + BSSN_Cart_basis->AbarDD11*tmp39 - BSSN_Cart_basis->AbarDD12*tmp36*tmp8 + BSSN_Cart_basis->AbarDD22*tmp34 + tmp14*tmp38*tmp7);
  rescaled_BSSN_rfm_basis->aDD12 = tmp30*tmp33*(-BSSN_Cart_basis->AbarDD00*tmp43 + BSSN_Cart_basis->AbarDD01*tmp0*tmp10*tmp2*tmp32 - BSSN_Cart_basis->AbarDD01*tmp42 + BSSN_Cart_basis->AbarDD02*tmp32*tmp7*tmp9 + BSSN_Cart_basis->AbarDD11*tmp0*tmp2*tmp32*tmp4*tmp7 - BSSN_Cart_basis->AbarDD12*tmp41);
  rescaled_BSSN_rfm_basis->aDD22 = tmp48*(BSSN_Cart_basis->AbarDD00*tmp12*tmp34 + BSSN_Cart_basis->AbarDD11*tmp10*tmp34 - tmp14*tmp47);
  rescaled_BSSN_rfm_basis->alpha = BSSN_Cart_basis->alpha;
  rescaled_BSSN_rfm_basis->betU0 = BSSN_Cart_basis->BU0*tmp41*tmp51 + BSSN_Cart_basis->BU1*tmp47*tmp51 + BSSN_Cart_basis->BU2*tmp51*tmp54;
  rescaled_BSSN_rfm_basis->betU1 = xx0*(BSSN_Cart_basis->BU0*tmp56 + BSSN_Cart_basis->BU1*tmp27*tmp51 + BSSN_Cart_basis->BU2*tmp51*tmp58);
  rescaled_BSSN_rfm_basis->betU2 = tmp17*(BSSN_Cart_basis->BU0*tmp60 + BSSN_Cart_basis->BU1*tmp59);
  rescaled_BSSN_rfm_basis->cf = BSSN_Cart_basis->cf;
  rescaled_BSSN_rfm_basis->hDD00 = BSSN_Cart_basis->gammabarDD00*tmp11 + BSSN_Cart_basis->gammabarDD02*tmp3*tmp5 + BSSN_Cart_basis->gammabarDD11*tmp13 + BSSN_Cart_basis->gammabarDD12*tmp3*tmp8 + BSSN_Cart_basis->gammabarDD22*tmp1 + tmp62*tmp7*tmp9 - 1;
  rescaled_BSSN_rfm_basis->hDD01 = tmp16*(BSSN_Cart_basis->gammabarDD00*tmp10*tmp18 + BSSN_Cart_basis->gammabarDD02*tmp20 - BSSN_Cart_basis->gammabarDD02*tmp23 + BSSN_Cart_basis->gammabarDD11*tmp12*tmp18 + BSSN_Cart_basis->gammabarDD12*tmp22 - BSSN_Cart_basis->gammabarDD12*tmp24 - BSSN_Cart_basis->gammabarDD22*tmp18 + tmp27*tmp62);
  rescaled_BSSN_rfm_basis->hDD02 = tmp16*tmp30*(-BSSN_Cart_basis->gammabarDD00*tmp24*tmp4 + BSSN_Cart_basis->gammabarDD01*tmp10*tmp9*xx0 - BSSN_Cart_basis->gammabarDD01*tmp28 - BSSN_Cart_basis->gammabarDD02*tmp27 + BSSN_Cart_basis->gammabarDD11*tmp4*tmp7*tmp9*xx0 + BSSN_Cart_basis->gammabarDD12*tmp0*tmp2*tmp4*xx0);
  rescaled_BSSN_rfm_basis->hDD11 = tmp33*(BSSN_Cart_basis->gammabarDD00*tmp10*tmp38 - BSSN_Cart_basis->gammabarDD02*tmp36*tmp5 + BSSN_Cart_basis->gammabarDD11*tmp39 - BSSN_Cart_basis->gammabarDD12*tmp36*tmp8 + BSSN_Cart_basis->gammabarDD22*tmp34 - tmp32 + tmp38*tmp62*tmp7);
  rescaled_BSSN_rfm_basis->hDD12 = tmp30*tmp33*(-BSSN_Cart_basis->gammabarDD00*tmp43 + BSSN_Cart_basis->gammabarDD01*tmp0*tmp10*tmp2*tmp32 - BSSN_Cart_basis->gammabarDD01*tmp42 + BSSN_Cart_basis->gammabarDD02*tmp32*tmp7*tmp9 + BSSN_Cart_basis->gammabarDD11*tmp0*tmp2*tmp32*tmp4*tmp7 - BSSN_Cart_basis->gammabarDD12*tmp41);
  rescaled_BSSN_rfm_basis->hDD22 = tmp48*(BSSN_Cart_basis->gammabarDD00*tmp12*tmp34 + BSSN_Cart_basis->gammabarDD11*tmp10*tmp34 - tmp34 - tmp47*tmp62);
  rescaled_BSSN_rfm_basis->trK = BSSN_Cart_basis->trK;
  rescaled_BSSN_rfm_basis->vetU0 = BSSN_Cart_basis->betaU0*tmp41*tmp51 + BSSN_Cart_basis->betaU1*tmp47*tmp51 + BSSN_Cart_basis->betaU2*tmp51*tmp54;
  rescaled_BSSN_rfm_basis->vetU1 = xx0*(BSSN_Cart_basis->betaU0*tmp56 + BSSN_Cart_basis->betaU1*tmp27*tmp51 + BSSN_Cart_basis->betaU2*tmp51*tmp58);
  rescaled_BSSN_rfm_basis->vetU2 = tmp17*(BSSN_Cart_basis->betaU0*tmp60 + BSSN_Cart_basis->betaU1*tmp59);
}
/*
 * Compute lambdaU in Spherical coordinates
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
        const double hDD00_i0_i1m2_i2 = in_gfs[IDX4S(HDD00GF, i0,i1-2,i2)];
        const double hDD00_i0_i1m1_i2 = in_gfs[IDX4S(HDD00GF, i0,i1-1,i2)];
        const double hDD00_i0m2_i1_i2 = in_gfs[IDX4S(HDD00GF, i0-2,i1,i2)];
        const double hDD00_i0m1_i1_i2 = in_gfs[IDX4S(HDD00GF, i0-1,i1,i2)];
        const double hDD00 = in_gfs[IDX4S(HDD00GF, i0,i1,i2)];
        const double hDD00_i0p1_i1_i2 = in_gfs[IDX4S(HDD00GF, i0+1,i1,i2)];
        const double hDD00_i0p2_i1_i2 = in_gfs[IDX4S(HDD00GF, i0+2,i1,i2)];
        const double hDD00_i0_i1p1_i2 = in_gfs[IDX4S(HDD00GF, i0,i1+1,i2)];
        const double hDD00_i0_i1p2_i2 = in_gfs[IDX4S(HDD00GF, i0,i1+2,i2)];
        const double hDD01_i0_i1m2_i2 = in_gfs[IDX4S(HDD01GF, i0,i1-2,i2)];
        const double hDD01_i0_i1m1_i2 = in_gfs[IDX4S(HDD01GF, i0,i1-1,i2)];
        const double hDD01_i0m2_i1_i2 = in_gfs[IDX4S(HDD01GF, i0-2,i1,i2)];
        const double hDD01_i0m1_i1_i2 = in_gfs[IDX4S(HDD01GF, i0-1,i1,i2)];
        const double hDD01 = in_gfs[IDX4S(HDD01GF, i0,i1,i2)];
        const double hDD01_i0p1_i1_i2 = in_gfs[IDX4S(HDD01GF, i0+1,i1,i2)];
        const double hDD01_i0p2_i1_i2 = in_gfs[IDX4S(HDD01GF, i0+2,i1,i2)];
        const double hDD01_i0_i1p1_i2 = in_gfs[IDX4S(HDD01GF, i0,i1+1,i2)];
        const double hDD01_i0_i1p2_i2 = in_gfs[IDX4S(HDD01GF, i0,i1+2,i2)];
        const double hDD02_i0_i1m2_i2 = in_gfs[IDX4S(HDD02GF, i0,i1-2,i2)];
        const double hDD02_i0_i1m1_i2 = in_gfs[IDX4S(HDD02GF, i0,i1-1,i2)];
        const double hDD02_i0m2_i1_i2 = in_gfs[IDX4S(HDD02GF, i0-2,i1,i2)];
        const double hDD02_i0m1_i1_i2 = in_gfs[IDX4S(HDD02GF, i0-1,i1,i2)];
        const double hDD02 = in_gfs[IDX4S(HDD02GF, i0,i1,i2)];
        const double hDD02_i0p1_i1_i2 = in_gfs[IDX4S(HDD02GF, i0+1,i1,i2)];
        const double hDD02_i0p2_i1_i2 = in_gfs[IDX4S(HDD02GF, i0+2,i1,i2)];
        const double hDD02_i0_i1p1_i2 = in_gfs[IDX4S(HDD02GF, i0,i1+1,i2)];
        const double hDD02_i0_i1p2_i2 = in_gfs[IDX4S(HDD02GF, i0,i1+2,i2)];
        const double hDD11_i0_i1m2_i2 = in_gfs[IDX4S(HDD11GF, i0,i1-2,i2)];
        const double hDD11_i0_i1m1_i2 = in_gfs[IDX4S(HDD11GF, i0,i1-1,i2)];
        const double hDD11_i0m2_i1_i2 = in_gfs[IDX4S(HDD11GF, i0-2,i1,i2)];
        const double hDD11_i0m1_i1_i2 = in_gfs[IDX4S(HDD11GF, i0-1,i1,i2)];
        const double hDD11 = in_gfs[IDX4S(HDD11GF, i0,i1,i2)];
        const double hDD11_i0p1_i1_i2 = in_gfs[IDX4S(HDD11GF, i0+1,i1,i2)];
        const double hDD11_i0p2_i1_i2 = in_gfs[IDX4S(HDD11GF, i0+2,i1,i2)];
        const double hDD11_i0_i1p1_i2 = in_gfs[IDX4S(HDD11GF, i0,i1+1,i2)];
        const double hDD11_i0_i1p2_i2 = in_gfs[IDX4S(HDD11GF, i0,i1+2,i2)];
        const double hDD12_i0_i1m2_i2 = in_gfs[IDX4S(HDD12GF, i0,i1-2,i2)];
        const double hDD12_i0_i1m1_i2 = in_gfs[IDX4S(HDD12GF, i0,i1-1,i2)];
        const double hDD12_i0m2_i1_i2 = in_gfs[IDX4S(HDD12GF, i0-2,i1,i2)];
        const double hDD12_i0m1_i1_i2 = in_gfs[IDX4S(HDD12GF, i0-1,i1,i2)];
        const double hDD12 = in_gfs[IDX4S(HDD12GF, i0,i1,i2)];
        const double hDD12_i0p1_i1_i2 = in_gfs[IDX4S(HDD12GF, i0+1,i1,i2)];
        const double hDD12_i0p2_i1_i2 = in_gfs[IDX4S(HDD12GF, i0+2,i1,i2)];
        const double hDD12_i0_i1p1_i2 = in_gfs[IDX4S(HDD12GF, i0,i1+1,i2)];
        const double hDD12_i0_i1p2_i2 = in_gfs[IDX4S(HDD12GF, i0,i1+2,i2)];
        const double hDD22_i0_i1m2_i2 = in_gfs[IDX4S(HDD22GF, i0,i1-2,i2)];
        const double hDD22_i0_i1m1_i2 = in_gfs[IDX4S(HDD22GF, i0,i1-1,i2)];
        const double hDD22_i0m2_i1_i2 = in_gfs[IDX4S(HDD22GF, i0-2,i1,i2)];
        const double hDD22_i0m1_i1_i2 = in_gfs[IDX4S(HDD22GF, i0-1,i1,i2)];
        const double hDD22 = in_gfs[IDX4S(HDD22GF, i0,i1,i2)];
        const double hDD22_i0p1_i1_i2 = in_gfs[IDX4S(HDD22GF, i0+1,i1,i2)];
        const double hDD22_i0p2_i1_i2 = in_gfs[IDX4S(HDD22GF, i0+2,i1,i2)];
        const double hDD22_i0_i1p1_i2 = in_gfs[IDX4S(HDD22GF, i0,i1+1,i2)];
        const double hDD22_i0_i1p2_i2 = in_gfs[IDX4S(HDD22GF, i0,i1+2,i2)];
        const double hDD_dD000 = order_4_f_dD0(invdx0,hDD00_i0m2_i1_i2,hDD00_i0m1_i1_i2,hDD00_i0p1_i1_i2,hDD00_i0p2_i1_i2);
        const double hDD_dD010 = order_4_f_dD0(invdx0,hDD01_i0m2_i1_i2,hDD01_i0m1_i1_i2,hDD01_i0p1_i1_i2,hDD01_i0p2_i1_i2);
        const double hDD_dD020 = order_4_f_dD0(invdx0,hDD02_i0m2_i1_i2,hDD02_i0m1_i1_i2,hDD02_i0p1_i1_i2,hDD02_i0p2_i1_i2);
        const double hDD_dD110 = order_4_f_dD0(invdx0,hDD11_i0m2_i1_i2,hDD11_i0m1_i1_i2,hDD11_i0p1_i1_i2,hDD11_i0p2_i1_i2);
        const double hDD_dD120 = order_4_f_dD0(invdx0,hDD12_i0m2_i1_i2,hDD12_i0m1_i1_i2,hDD12_i0p1_i1_i2,hDD12_i0p2_i1_i2);
        const double hDD_dD220 = order_4_f_dD0(invdx0,hDD22_i0m2_i1_i2,hDD22_i0m1_i1_i2,hDD22_i0p1_i1_i2,hDD22_i0p2_i1_i2);
        const double hDD_dD001 = order_4_f_dD1(invdx1,hDD00_i0_i1m2_i2,hDD00_i0_i1m1_i2,hDD00_i0_i1p1_i2,hDD00_i0_i1p2_i2);
        const double hDD_dD011 = order_4_f_dD1(invdx1,hDD01_i0_i1m2_i2,hDD01_i0_i1m1_i2,hDD01_i0_i1p1_i2,hDD01_i0_i1p2_i2);
        const double hDD_dD021 = order_4_f_dD1(invdx1,hDD02_i0_i1m2_i2,hDD02_i0_i1m1_i2,hDD02_i0_i1p1_i2,hDD02_i0_i1p2_i2);
        const double hDD_dD111 = order_4_f_dD1(invdx1,hDD11_i0_i1m2_i2,hDD11_i0_i1m1_i2,hDD11_i0_i1p1_i2,hDD11_i0_i1p2_i2);
        const double hDD_dD121 = order_4_f_dD1(invdx1,hDD12_i0_i1m2_i2,hDD12_i0_i1m1_i2,hDD12_i0_i1p1_i2,hDD12_i0_i1p2_i2);
        const double hDD_dD221 = order_4_f_dD1(invdx1,hDD22_i0_i1m2_i2,hDD22_i0_i1m1_i2,hDD22_i0_i1p1_i2,hDD22_i0_i1p2_i2);
        /*
         * NRPy+ Finite Difference Code Generation, Step 2 of 2: Evaluate SymPy expressions and write to main memory:
         */
        const double FDPart30 = sin(xx1);
        const double FDPart34 = ((xx0)*(xx0));
        const double FDPart37 = ((xx0)*(xx0)*(xx0));
        const double FDPart311 = ((xx0)*(xx0)*(xx0)*(xx0));
        const double FDPart312 = hDD00 + 1;
        const double FDPart322 = 2*xx0;
        const double FDPart325 = cos(xx1);
        const double FDPart334 = sin(2*xx1);
        const double FDPart357 = -1/xx0;
        const double FDPart31 = ((FDPart30)*(FDPart30));
        const double FDPart38 = FDPart34*hDD11 + FDPart34;
        const double FDPart316 = FDPart34*((hDD01)*(hDD01));
        const double FDPart320 = FDPart30*FDPart34;
        const double FDPart335 = 2*FDPart30;
        const double FDPart346 = FDPart322*hDD_dD010 + 2*hDD01 - hDD_dD001;
        const double FDPart347 = FDPart322*hDD11 + FDPart322 + FDPart34*hDD_dD110;
        const double FDPart350 = FDPart34*hDD_dD111;
        const double FDPart35 = FDPart31*FDPart34;
        const double FDPart310 = FDPart30*FDPart37*hDD01*hDD12 - FDPart30*FDPart38*hDD02*xx0;
        const double FDPart313 = FDPart31*FDPart311*((hDD12)*(hDD12));
        const double FDPart324 = FDPart30*FDPart322*hDD12;
        const double FDPart327 = FDPart30*hDD_dD021*xx0 + FDPart325*hDD02*xx0;
        const double FDPart340 = -FDPart312*FDPart320*hDD12 + FDPart320*hDD01*hDD02;
        const double FDPart345 = FDPart30*FDPart322*hDD_dD020 + FDPart335*hDD02;
        const double FDPart351 = 2*FDPart325*FDPart34*hDD12 + FDPart335*FDPart34*hDD_dD121;
        const double FDPart352 = -FDPart347 + 2*hDD_dD011*xx0;
        const double FDPart33 = 2*FDPart31*xx0;
        const double FDPart314 = FDPart35*((hDD02)*(hDD02));
        const double FDPart315 = FDPart35*hDD22 + FDPart35;
        const double FDPart328 = -FDPart320*hDD_dD120 - FDPart324 + FDPart327;
        const double FDPart337 = FDPart325*FDPart335*FDPart34*hDD22 + FDPart334*FDPart34 + FDPart35*hDD_dD221;
        const double FDPart348 = FDPart320*hDD_dD120 + FDPart324 + FDPart327;
        const double FDPart36 = FDPart33*hDD22 + FDPart33 + FDPart35*hDD_dD220;
        const double FDPart317 = (1.0/(2*FDPart31*FDPart311*hDD01*hDD02*hDD12 - FDPart312*FDPart313 + FDPart312*FDPart315*FDPart38 - FDPart314*FDPart38 - FDPart315*FDPart316));
        const double FDPart330 = FDPart31*FDPart37*hDD02*hDD12 - FDPart315*hDD01*xx0;
        const double FDPart318 = (1.0/2.0)*FDPart317;
        const double FDPart332 = 2*FDPart317;
        const double FDPart338 = FDPart317*(-FDPart313 + FDPart315*FDPart38);
        const double FDPart344 = FDPart317*(FDPart312*FDPart38 - FDPart316);
        const double FDPart353 = FDPart317*(FDPart312*FDPart315 - FDPart314);
        const double FDPart319 = FDPart310*FDPart318;
        const double FDPart331 = FDPart318*FDPart330;
        const double FDPart333 = FDPart310*FDPart332;
        const double FDPart339 = (1.0/2.0)*FDPart338;
        const double FDPart341 = FDPart332*FDPart340;
        const double FDPart349 = FDPart330*FDPart332;
        const double FDPart354 = FDPart318*FDPart340;
        const double FDPart355 = (1.0/2.0)*FDPart353;
        const double FDPart358 = (1.0/2.0)*FDPart344;
        in_gfs[IDX4S(LAMBDAU0GF, i0, i1, i2)] = FDPart333*(FDPart319*FDPart36 - FDPart328*FDPart331) + FDPart338*(FDPart319*FDPart345 + FDPart331*FDPart346 + FDPart339*hDD_dD000) + FDPart341*(FDPart319*FDPart337 + FDPart328*FDPart339) + FDPart344*(FDPart31*xx0 - FDPart331*FDPart337 - FDPart339*FDPart36) + FDPart349*(FDPart319*FDPart348 + FDPart331*FDPart347 + FDPart339*hDD_dD001) + FDPart353*(FDPart319*FDPart351 + FDPart331*FDPart350 + FDPart339*FDPart352 + xx0);
        in_gfs[IDX4S(LAMBDAU1GF, i0, i1, i2)] = xx0*(FDPart333*(-FDPart328*FDPart355 + FDPart354*FDPart36) + FDPart338*(FDPart331*hDD_dD000 + FDPart345*FDPart354 + FDPart346*FDPart355) + FDPart341*(FDPart328*FDPart331 + FDPart337*FDPart354) + FDPart344*(-FDPart331*FDPart36 + (1.0/2.0)*FDPart334 - FDPart337*FDPart355) + FDPart349*(FDPart331*hDD_dD001 + FDPart347*FDPart355 + FDPart348*FDPart354 + FDPart357) + FDPart353*(FDPart331*FDPart352 + FDPart350*FDPart355 + FDPart351*FDPart354));
        in_gfs[IDX4S(LAMBDAU2GF, i0, i1, i2)] = FDPart30*xx0*(FDPart333*(-FDPart328*FDPart354 + FDPart357 + FDPart358*FDPart36) + FDPart338*(FDPart319*hDD_dD000 + FDPart345*FDPart358 + FDPart346*FDPart354) + FDPart341*(FDPart319*FDPart328 + FDPart337*FDPart358 - 1.0/2.0*FDPart334/FDPart31) + FDPart344*(-FDPart319*FDPart36 - FDPart337*FDPart354) + FDPart349*(FDPart319*hDD_dD001 + FDPart347*FDPart354 + FDPart348*FDPart358) + FDPart353*(FDPart319*FDPart352 + FDPart350*FDPart354 + FDPart351*FDPart358));
        
      } // END LOOP: for (int i0 = NGHOSTS; i0 < NGHOSTS+Nxx0; i0++)
    } // END LOOP: for (int i1 = NGHOSTS; i1 < NGHOSTS+Nxx1; i1++)
  } // END LOOP: for (int i2 = NGHOSTS; i2 < NGHOSTS+Nxx2; i2++)
}

/*
 * Read in ADM initial data in the Cartesian basis, and convert to BSSN data in Spherical coordinates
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
