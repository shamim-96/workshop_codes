#include "./NRPy_basic_defines.h"
#include "./SIMD/SIMD_intrinsics.h"
#include "finite_difference_functions.h"
/*
 * Evaluate the BSSN constraints
 */
void BSSN_constraints(const paramstruct *restrict params, const rfm_struct *restrict rfmstruct, 
                 const REAL *restrict in_gfs, const REAL *restrict auxevol_gfs, REAL *restrict aux_gfs) {
#include "./set_Cparameters-SIMD.h"

  for (int i2 = NGHOSTS; i2 < NGHOSTS+Nxx2; i2++) {
    #include "rfm_files/rfm_struct__SIMD_outer_read2.h"
    #pragma omp parallel for
    for (int i1 = NGHOSTS; i1 < NGHOSTS+Nxx1; i1++) {
      #include "rfm_files/rfm_struct__SIMD_outer_read1.h"
      for (int i0 = NGHOSTS; i0 < NGHOSTS+Nxx0; i0 += SIMD_width) {
        #include "rfm_files/rfm_struct__SIMD_inner_read0.h"
        {
          /*
           * NRPy+ Finite Difference Code Generation, Step 1 of 2: Read from main memory and compute finite difference stencils:
           */
          const REAL_SIMD_ARRAY hDD00_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD00 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY hDD00_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD00GF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD01 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY hDD01_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD01GF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD02 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY hDD02_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD02GF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD11 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY hDD11_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD11GF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD12 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY hDD12_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD12GF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD22 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY hDD22_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(HDD22GF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY aDD00 = ReadSIMD(&in_gfs[IDX4S(ADD00GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY aDD01 = ReadSIMD(&in_gfs[IDX4S(ADD01GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY aDD02 = ReadSIMD(&in_gfs[IDX4S(ADD02GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY aDD11 = ReadSIMD(&in_gfs[IDX4S(ADD11GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY aDD12 = ReadSIMD(&in_gfs[IDX4S(ADD12GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY aDD22 = ReadSIMD(&in_gfs[IDX4S(ADD22GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY trK = ReadSIMD(&in_gfs[IDX4S(TRKGF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m2_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-2,i1-2,i2)]);
          const REAL_SIMD_ARRAY cf_i0m1_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-1,i1-2,i2)]);
          const REAL_SIMD_ARRAY cf_i0_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0,i1-2,i2)]);
          const REAL_SIMD_ARRAY cf_i0p1_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+1,i1-2,i2)]);
          const REAL_SIMD_ARRAY cf_i0p2_i1m2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+2,i1-2,i2)]);
          const REAL_SIMD_ARRAY cf_i0m2_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-2,i1-1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m1_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-1,i1-1,i2)]);
          const REAL_SIMD_ARRAY cf_i0_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0,i1-1,i2)]);
          const REAL_SIMD_ARRAY cf_i0p1_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+1,i1-1,i2)]);
          const REAL_SIMD_ARRAY cf_i0p2_i1m1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+2,i1-1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-2,i1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-1,i1,i2)]);
          const REAL_SIMD_ARRAY cf = ReadSIMD(&in_gfs[IDX4S(CFGF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY cf_i0p1_i1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+1,i1,i2)]);
          const REAL_SIMD_ARRAY cf_i0p2_i1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+2,i1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m2_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-2,i1+1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m1_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-1,i1+1,i2)]);
          const REAL_SIMD_ARRAY cf_i0_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0,i1+1,i2)]);
          const REAL_SIMD_ARRAY cf_i0p1_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+1,i1+1,i2)]);
          const REAL_SIMD_ARRAY cf_i0p2_i1p1_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+2,i1+1,i2)]);
          const REAL_SIMD_ARRAY cf_i0m2_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-2,i1+2,i2)]);
          const REAL_SIMD_ARRAY cf_i0m1_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0-1,i1+2,i2)]);
          const REAL_SIMD_ARRAY cf_i0_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0,i1+2,i2)]);
          const REAL_SIMD_ARRAY cf_i0p1_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+1,i1+2,i2)]);
          const REAL_SIMD_ARRAY cf_i0p2_i1p2_i2 = ReadSIMD(&in_gfs[IDX4S(CFGF, i0+2,i1+2,i2)]);
          const REAL_SIMD_ARRAY RbarDD00 = ReadSIMD(&auxevol_gfs[IDX4S(RBARDD00GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY RbarDD01 = ReadSIMD(&auxevol_gfs[IDX4S(RBARDD01GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY RbarDD02 = ReadSIMD(&auxevol_gfs[IDX4S(RBARDD02GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY RbarDD11 = ReadSIMD(&auxevol_gfs[IDX4S(RBARDD11GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY RbarDD12 = ReadSIMD(&auxevol_gfs[IDX4S(RBARDD12GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY RbarDD22 = ReadSIMD(&auxevol_gfs[IDX4S(RBARDD22GF, i0,i1,i2)]);
          const REAL_SIMD_ARRAY cf_dD0 = SIMD_order_4_f_dD0(invdx0,cf_i0m2_i1_i2,cf_i0m1_i1_i2,cf_i0p1_i1_i2,cf_i0p2_i1_i2);
          const REAL_SIMD_ARRAY hDD_dD000 = SIMD_order_4_f_dD0(invdx0,hDD00_i0m2_i1_i2,hDD00_i0m1_i1_i2,hDD00_i0p1_i1_i2,hDD00_i0p2_i1_i2);
          const REAL_SIMD_ARRAY hDD_dD010 = SIMD_order_4_f_dD0(invdx0,hDD01_i0m2_i1_i2,hDD01_i0m1_i1_i2,hDD01_i0p1_i1_i2,hDD01_i0p2_i1_i2);
          const REAL_SIMD_ARRAY hDD_dD020 = SIMD_order_4_f_dD0(invdx0,hDD02_i0m2_i1_i2,hDD02_i0m1_i1_i2,hDD02_i0p1_i1_i2,hDD02_i0p2_i1_i2);
          const REAL_SIMD_ARRAY hDD_dD110 = SIMD_order_4_f_dD0(invdx0,hDD11_i0m2_i1_i2,hDD11_i0m1_i1_i2,hDD11_i0p1_i1_i2,hDD11_i0p2_i1_i2);
          const REAL_SIMD_ARRAY hDD_dD120 = SIMD_order_4_f_dD0(invdx0,hDD12_i0m2_i1_i2,hDD12_i0m1_i1_i2,hDD12_i0p1_i1_i2,hDD12_i0p2_i1_i2);
          const REAL_SIMD_ARRAY hDD_dD220 = SIMD_order_4_f_dD0(invdx0,hDD22_i0m2_i1_i2,hDD22_i0m1_i1_i2,hDD22_i0p1_i1_i2,hDD22_i0p2_i1_i2);
          const REAL_SIMD_ARRAY cf_dD1 = SIMD_order_4_f_dD1(invdx1,cf_i0_i1m2_i2,cf_i0_i1m1_i2,cf_i0_i1p1_i2,cf_i0_i1p2_i2);
          const REAL_SIMD_ARRAY hDD_dD001 = SIMD_order_4_f_dD1(invdx1,hDD00_i0_i1m2_i2,hDD00_i0_i1m1_i2,hDD00_i0_i1p1_i2,hDD00_i0_i1p2_i2);
          const REAL_SIMD_ARRAY hDD_dD011 = SIMD_order_4_f_dD1(invdx1,hDD01_i0_i1m2_i2,hDD01_i0_i1m1_i2,hDD01_i0_i1p1_i2,hDD01_i0_i1p2_i2);
          const REAL_SIMD_ARRAY hDD_dD021 = SIMD_order_4_f_dD1(invdx1,hDD02_i0_i1m2_i2,hDD02_i0_i1m1_i2,hDD02_i0_i1p1_i2,hDD02_i0_i1p2_i2);
          const REAL_SIMD_ARRAY hDD_dD111 = SIMD_order_4_f_dD1(invdx1,hDD11_i0_i1m2_i2,hDD11_i0_i1m1_i2,hDD11_i0_i1p1_i2,hDD11_i0_i1p2_i2);
          const REAL_SIMD_ARRAY hDD_dD121 = SIMD_order_4_f_dD1(invdx1,hDD12_i0_i1m2_i2,hDD12_i0_i1m1_i2,hDD12_i0_i1p1_i2,hDD12_i0_i1p2_i2);
          const REAL_SIMD_ARRAY hDD_dD221 = SIMD_order_4_f_dD1(invdx1,hDD22_i0_i1m2_i2,hDD22_i0_i1m1_i2,hDD22_i0_i1p1_i2,hDD22_i0_i1p2_i2);
          const REAL_SIMD_ARRAY cf_dDD00 = SIMD_order_4_f_dDD00(invdx0,cf_i0m2_i1_i2,cf_i0m1_i1_i2,cf,cf_i0p1_i1_i2,cf_i0p2_i1_i2);
          const REAL_SIMD_ARRAY cf_dDD01 = SIMD_order_4_f_dDD01(invdx0,invdx1,cf_i0m2_i1m2_i2,cf_i0m1_i1m2_i2,cf_i0p1_i1m2_i2,cf_i0p2_i1m2_i2,cf_i0m2_i1m1_i2,cf_i0m1_i1m1_i2,cf_i0p1_i1m1_i2,cf_i0p2_i1m1_i2,cf_i0m2_i1p1_i2,cf_i0m1_i1p1_i2,cf_i0p1_i1p1_i2,cf_i0p2_i1p1_i2,cf_i0m2_i1p2_i2,cf_i0m1_i1p2_i2,cf_i0p1_i1p2_i2,cf_i0p2_i1p2_i2);
          const REAL_SIMD_ARRAY cf_dDD11 = SIMD_order_4_f_dDD11(invdx1,cf_i0_i1m2_i2,cf_i0_i1m1_i2,cf,cf_i0_i1p1_i2,cf_i0_i1p2_i2);
          /*
           * NRPy+ Finite Difference Code Generation, Step 2 of 2: Evaluate SymPy expressions and write to main memory:
           */
          const double tmpFDPart3_Integer_1 = 1.0;
          const REAL_SIMD_ARRAY FDPart3_Integer_1 = ConstSIMD(tmpFDPart3_Integer_1);
          const double tmpFDPart3_Integer_16 = 16.0;
          const REAL_SIMD_ARRAY FDPart3_Integer_16 = ConstSIMD(tmpFDPart3_Integer_16);
          const double tmpFDPart3_Integer_2 = 2.0;
          const REAL_SIMD_ARRAY FDPart3_Integer_2 = ConstSIMD(tmpFDPart3_Integer_2);
          const double tmpFDPart3_Integer_4 = 4.0;
          const REAL_SIMD_ARRAY FDPart3_Integer_4 = ConstSIMD(tmpFDPart3_Integer_4);
          const double tmpFDPart3_Integer_8 = 8.0;
          const REAL_SIMD_ARRAY FDPart3_Integer_8 = ConstSIMD(tmpFDPart3_Integer_8);
          const double tmpFDPart3_NegativeOne_ = -1.0;
          const REAL_SIMD_ARRAY FDPart3_NegativeOne_ = ConstSIMD(tmpFDPart3_NegativeOne_);
          const double tmpFDPart3_Rational_1_2 = 1.0/2.0;
          const REAL_SIMD_ARRAY FDPart3_Rational_1_2 = ConstSIMD(tmpFDPart3_Rational_1_2);
          const double tmpFDPart3_Rational_2_3 = 2.0/3.0;
          const REAL_SIMD_ARRAY FDPart3_Rational_2_3 = ConstSIMD(tmpFDPart3_Rational_2_3);
          const REAL_SIMD_ARRAY FDPart30 = MulSIMD(f0_of_xx0, f0_of_xx0);
          const REAL_SIMD_ARRAY FDPart32 = AddSIMD(FDPart3_Integer_1, hDD00);
          const REAL_SIMD_ARRAY FDPart38 = MulSIMD(f1_of_xx1, f1_of_xx1);
          const REAL_SIMD_ARRAY FDPart322 = MulSIMD(hDD12, MulSIMD(MulSIMD(f0_of_xx0, f0_of_xx0), f0_of_xx0));
          const REAL_SIMD_ARRAY FDPart323 = MulSIMD(f0_of_xx0, f1_of_xx1);
          const REAL_SIMD_ARRAY FDPart330 = MulSIMD(FDPart3_Integer_2, f0_of_xx0);
          const REAL_SIMD_ARRAY FDPart370 = DivSIMD(FDPart3_Integer_1, cf);
          const REAL_SIMD_ARRAY FDPart376 = MulSIMD(f0_of_xx0, MulSIMD(f1_of_xx1__D1, hDD02));
          const REAL_SIMD_ARRAY FDPart31 = MulSIMD(FDPart30, f1_of_xx1);
          const REAL_SIMD_ARRAY FDPart39 = MulSIMD(FDPart38, MulSIMD(MulSIMD(MulSIMD(f0_of_xx0, f0_of_xx0), f0_of_xx0), f0_of_xx0));
          const REAL_SIMD_ARRAY FDPart311 = FusedMulAddSIMD(FDPart30, hDD11, FDPart30);
          const REAL_SIMD_ARRAY FDPart312 = MulSIMD(FDPart30, FDPart38);
          const REAL_SIMD_ARRAY FDPart336 = MulSIMD(FDPart330, f1_of_xx1);
          const REAL_SIMD_ARRAY FDPart352 = MulSIMD(FDPart323, aDD02);
          const REAL_SIMD_ARRAY FDPart366 = DivSIMD(FDPart3_Integer_1, MulSIMD(cf, cf));
          const REAL_SIMD_ARRAY FDPart387 = MulSIMD(FDPart370, FDPart3_Rational_1_2);
          const REAL_SIMD_ARRAY FDPart389 = FusedMulAddSIMD(FDPart3_Integer_2, hDD01, FusedMulSubSIMD(FDPart330, hDD_dD010, hDD_dD001));
          const REAL_SIMD_ARRAY FDPart34 = MulSIMD(FDPart30, MulSIMD(FDPart3_NegativeOne_, f1_of_xx1));
          const REAL_SIMD_ARRAY FDPart310 = MulSIMD(FDPart39, MulSIMD(FDPart3_NegativeOne_, MulSIMD(hDD12, hDD12)));
          const REAL_SIMD_ARRAY FDPart315 = FusedMulAddSIMD(FDPart312, hDD22, FDPart312);
          const REAL_SIMD_ARRAY FDPart316 = MulSIMD(FDPart30, MulSIMD(FDPart3_NegativeOne_, MulSIMD(hDD01, hDD01)));
          const REAL_SIMD_ARRAY FDPart324 = FusedMulSubSIMD(FDPart322, MulSIMD(f1_of_xx1, hDD01), MulSIMD(FDPart311, MulSIMD(FDPart323, hDD02)));
          const REAL_SIMD_ARRAY FDPart333 = MulSIMD(FDPart31, FDPart3_Integer_2);
          const REAL_SIMD_ARRAY FDPart377 = FusedMulAddSIMD(FDPart31, hDD_dD120, MulSIMD(FDPart336, hDD12));
          const REAL_SIMD_ARRAY FDPart382 = FusedMulAddSIMD(FDPart323, hDD_dD021, FDPart376);
          const REAL_SIMD_ARRAY FDPart388 = FusedMulAddSIMD(FDPart336, hDD_dD020, MulSIMD(FDPart3_Integer_2, MulSIMD(f1_of_xx1, hDD02)));
          const REAL_SIMD_ARRAY FDPart392 = FusedMulAddSIMD(FDPart30, hDD_dD110, FusedMulAddSIMD(FDPart330, hDD11, FDPart330));
          const REAL_SIMD_ARRAY FDPart394 = NegFusedMulAddSIMD(FDPart3_Integer_2, f0_of_xx0, NegFusedMulAddSIMD(FDPart3_Integer_2, MulSIMD(f0_of_xx0, hDD11), FusedMulSubSIMD(FDPart330, hDD_dD011, MulSIMD(FDPart30, hDD_dD110))));
          const REAL_SIMD_ARRAY FDPart35 = FusedMulAddSIMD(FDPart31, MulSIMD(hDD01, hDD02), MulSIMD(FDPart32, MulSIMD(FDPart34, hDD12)));
          const REAL_SIMD_ARRAY FDPart314 = MulSIMD(FDPart312, MulSIMD(FDPart3_NegativeOne_, MulSIMD(hDD02, hDD02)));
          const REAL_SIMD_ARRAY FDPart327 = FusedMulAddSIMD(FDPart311, FDPart32, FDPart316);
          const REAL_SIMD_ARRAY FDPart338 = MulSIMD(FDPart324, MulSIMD(FDPart336, aDD02));
          const REAL_SIMD_ARRAY FDPart339 = FusedMulSubSIMD(FDPart322, MulSIMD(FDPart38, hDD02), MulSIMD(FDPart315, MulSIMD(f0_of_xx0, hDD01)));
          const REAL_SIMD_ARRAY FDPart374 = FusedMulAddSIMD(FDPart330, FDPart38, FusedMulAddSIMD(FDPart330, MulSIMD(FDPart38, hDD22), MulSIMD(FDPart312, hDD_dD220)));
          const REAL_SIMD_ARRAY FDPart378 = NegFusedMulAddSIMD(FDPart323, hDD_dD021, SubSIMD(FDPart377, FDPart376));
          const REAL_SIMD_ARRAY FDPart383 = FusedMulAddSIMD(FDPart34, hDD_dD120, NegFusedMulAddSIMD(MulSIMD(FDPart3_Integer_2, f0_of_xx0), MulSIMD(f1_of_xx1, hDD12), FDPart382));
          const REAL_SIMD_ARRAY FDPart385 = SubSIMD(NegFusedMulSubSIMD(MulSIMD(FDPart38, FDPart3_Integer_2), f0_of_xx0, MulSIMD(FDPart312, hDD_dD220)), MulSIMD(MulSIMD(FDPart38, FDPart3_Integer_2), MulSIMD(f0_of_xx0, hDD22)));
          const REAL_SIMD_ARRAY FDPart386 = NegFusedMulAddSIMD(f1_of_xx1, MulSIMD(MulSIMD(FDPart30, FDPart3_Integer_2), MulSIMD(f1_of_xx1__D1, hDD22)), NegFusedMulSubSIMD(MulSIMD(FDPart30, FDPart3_Integer_2), MulSIMD(f1_of_xx1, f1_of_xx1__D1), MulSIMD(FDPart312, hDD_dD221)));
          const REAL_SIMD_ARRAY FDPart393 = FusedMulAddSIMD(FDPart333, hDD_dD121, MulSIMD(MulSIMD(FDPart30, FDPart3_Integer_2), MulSIMD(f1_of_xx1__D1, hDD12)));
          const REAL_SIMD_ARRAY FDPart36 = MulSIMD(FDPart35, FDPart35);
          const REAL_SIMD_ARRAY FDPart318 = FusedMulAddSIMD(FDPart315, FDPart316, FusedMulAddSIMD(FDPart311, MulSIMD(FDPart315, FDPart32), FusedMulAddSIMD(hDD01, MulSIMD(MulSIMD(FDPart39, FDPart3_Integer_2), MulSIMD(hDD02, hDD12)), FusedMulAddSIMD(FDPart310, FDPart32, MulSIMD(FDPart311, FDPart314)))));
          const REAL_SIMD_ARRAY FDPart332 = MulSIMD(FDPart324, FDPart35);
          const REAL_SIMD_ARRAY FDPart341 = FusedMulAddSIMD(FDPart315, FDPart32, FDPart314);
          const REAL_SIMD_ARRAY FDPart342 = MulSIMD(FDPart339, FDPart35);
          const REAL_SIMD_ARRAY FDPart344 = MulSIMD(FDPart330, MulSIMD(FDPart339, aDD01));
          const REAL_SIMD_ARRAY FDPart347 = FusedMulAddSIMD(FDPart311, FDPart315, FDPart310);
          const REAL_SIMD_ARRAY FDPart348 = MulSIMD(FDPart324, FDPart339);
          const REAL_SIMD_ARRAY FDPart381 = FusedMulAddSIMD(FDPart333, f1_of_xx1__D1, FusedMulAddSIMD(FDPart333, MulSIMD(f1_of_xx1__D1, hDD22), MulSIMD(FDPart312, hDD_dD221)));
          const REAL_SIMD_ARRAY FDPart319 = DivSIMD(FDPart3_Integer_1, MulSIMD(FDPart318, FDPart318));
          const REAL_SIMD_ARRAY FDPart364 = DivSIMD(FDPart3_Integer_1, FDPart318);
          const REAL_SIMD_ARRAY FDPart321 = MulSIMD(FDPart30, MulSIMD(FDPart319, aDD11));
          const REAL_SIMD_ARRAY FDPart326 = MulSIMD(FDPart319, aDD00);
          const REAL_SIMD_ARRAY FDPart329 = MulSIMD(FDPart312, MulSIMD(FDPart319, aDD22));
          const REAL_SIMD_ARRAY FDPart345 = MulSIMD(FDPart319, MulSIMD(FDPart324, FDPart324));
          const REAL_SIMD_ARRAY FDPart346 = MulSIMD(FDPart319, MulSIMD(FDPart339, FDPart339));
          const REAL_SIMD_ARRAY FDPart349 = MulSIMD(FDPart319, FDPart347);
          const REAL_SIMD_ARRAY FDPart353 = MulSIMD(FDPart319, FDPart352);
          const REAL_SIMD_ARRAY FDPart356 = MulSIMD(FDPart319, MulSIMD(aDD01, f0_of_xx0));
          const REAL_SIMD_ARRAY FDPart365 = MulSIMD(FDPart364, FDPart3_Integer_2);
          const REAL_SIMD_ARRAY FDPart335 = MulSIMD(FDPart319, MulSIMD(FDPart333, aDD12));
          const REAL_SIMD_ARRAY FDPart351 = MulSIMD(FDPart31, MulSIMD(FDPart319, aDD12));
          const REAL_SIMD_ARRAY __RHS_exp_0 = NegFusedMulAddSIMD(aDD12, MulSIMD(MulSIMD(FDPart30, FDPart3_Integer_2), MulSIMD(f1_of_xx1, FusedMulAddSIMD(FDPart327, MulSIMD(FDPart329, FDPart35), FusedMulAddSIMD(FDPart321, MulSIMD(FDPart341, FDPart35), FusedMulAddSIMD(FDPart324, MulSIMD(FDPart341, FDPart356), FusedMulAddSIMD(FDPart342, FDPart356, FusedMulAddSIMD(FDPart351, FDPart36, FusedMulAddSIMD(FDPart327, MulSIMD(FDPart339, FDPart353), FusedMulAddSIMD(FDPart327, MulSIMD(FDPart341, FDPart351), FusedMulAddSIMD(FDPart326, FDPart348, MulSIMD(FDPart332, FDPart353))))))))))), NegFusedMulAddSIMD(FDPart312, MulSIMD(aDD22, FusedMulAddSIMD(FDPart329, MulSIMD(FDPart327, FDPart327), FusedMulAddSIMD(FDPart319, MulSIMD(FDPart327, FDPart338), FusedMulAddSIMD(FDPart327, MulSIMD(FDPart335, FDPart35), FusedMulAddSIMD(MulSIMD(FDPart319, FDPart330), MulSIMD(FDPart332, aDD01), FusedMulAddSIMD(FDPart321, FDPart36, MulSIMD(FDPart326, MulSIMD(FDPart324, FDPart324)))))))), FusedMulAddSIMD(aDD01, MulSIMD(MulSIMD(FDPart3_Integer_2, FDPart3_NegativeOne_), MulSIMD(f0_of_xx0, FusedMulAddSIMD(FDPart341, MulSIMD(FDPart347, FDPart356), FusedMulAddSIMD(FDPart324, MulSIMD(FDPart341, FDPart351), FusedMulAddSIMD(FDPart326, MulSIMD(FDPart339, FDPart347), FusedMulAddSIMD(FDPart348, FDPart353, FusedMulAddSIMD(FDPart321, MulSIMD(FDPart339, FDPart341), FusedMulAddSIMD(FDPart346, MulSIMD(aDD01, f0_of_xx0), FusedMulAddSIMD(FDPart349, MulSIMD(FDPart35, FDPart352), FusedMulAddSIMD(FDPart329, FDPart332, MulSIMD(FDPart342, FDPart351))))))))))), FusedMulAddSIMD(MulSIMD(cf, cf), FusedMulAddSIMD(MulSIMD(FDPart366, FDPart3_Integer_2), MulSIMD(MulSIMD(FDPart341, FDPart364), MulSIMD(FDPart3_NegativeOne_, MulSIMD(cf_dD1, cf_dD1))), FusedMulAddSIMD(MulSIMD(FDPart366, FDPart3_Integer_2), MulSIMD(MulSIMD(FDPart347, FDPart364), MulSIMD(FDPart3_NegativeOne_, MulSIMD(cf_dD0, cf_dD0))), FusedMulAddSIMD(FDPart3_Integer_8, MulSIMD(MulSIMD(FDPart347, FDPart364), MulSIMD(FDPart3_NegativeOne_, FusedMulAddSIMD(FDPart3_Rational_1_2, MulSIMD(MulSIMD(FDPart370, FDPart3_NegativeOne_), MulSIMD(cf_dD1, FusedMulAddSIMD(FDPart388, MulSIMD(MulSIMD(FDPart35, FDPart364), MulSIMD(FDPart3_NegativeOne_, FDPart3_Rational_1_2)), NegFusedMulSubSIMD(FDPart389, MulSIMD(MulSIMD(FDPart341, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart3_Rational_1_2, hDD_dD000)))))), FusedMulSubSIMD(FDPart387, FusedMulSubSIMD(FDPart370, MulSIMD(cf_dD0, cf_dD0), cf_dDD00), MulSIMD(MulSIMD(FDPart370, FDPart3_Rational_1_2), MulSIMD(cf_dD0, SubSIMD(NegFusedMulSubSIMD(FDPart389, MulSIMD(MulSIMD(FDPart339, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart324, FDPart364), MulSIMD(FDPart388, FDPart3_Rational_1_2))), MulSIMD(MulSIMD(FDPart347, FDPart364), MulSIMD(FDPart3_Rational_1_2, hDD_dD000))))))))), FusedMulAddSIMD(FDPart3_Integer_16, MulSIMD(MulSIMD(FDPart35, FDPart364), MulSIMD(FDPart3_NegativeOne_, FusedMulSubSIMD(FDPart3_Rational_1_2, MulSIMD(MulSIMD(FDPart370, FDPart3_NegativeOne_), MulSIMD(cf_dD1, NegFusedMulSubSIMD(FDPart381, MulSIMD(MulSIMD(FDPart35, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart383, FDPart3_Rational_1_2))))), MulSIMD(MulSIMD(FDPart370, FDPart3_Rational_1_2), MulSIMD(cf_dD0, NegFusedMulSubSIMD(FDPart383, MulSIMD(MulSIMD(FDPart347, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart324, FDPart364), MulSIMD(FDPart381, FDPart3_Rational_1_2)))))))), FusedMulAddSIMD(FDPart3_Integer_16, MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart3_NegativeOne_, FusedMulAddSIMD(FDPart3_Rational_1_2, MulSIMD(MulSIMD(FDPart370, FDPart3_NegativeOne_), MulSIMD(cf_dD1, SubSIMD(NegFusedMulSubSIMD(FDPart392, MulSIMD(MulSIMD(FDPart341, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart3_Rational_1_2, hDD_dD001))), MulSIMD(MulSIMD(FDPart35, FDPart364), MulSIMD(FDPart3_Rational_1_2, AddSIMD(FDPart377, FDPart382)))))), FusedMulSubSIMD(FDPart387, FusedMulSubSIMD(FDPart370, MulSIMD(cf_dD0, cf_dD1), cf_dDD01), MulSIMD(MulSIMD(FDPart370, FDPart3_Rational_1_2), MulSIMD(cf_dD0, SubSIMD(NegFusedMulSubSIMD(FDPart392, MulSIMD(MulSIMD(FDPart339, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart324, FDPart364), MulSIMD(FDPart3_Rational_1_2, AddSIMD(FDPart377, FDPart382)))), MulSIMD(MulSIMD(FDPart347, FDPart364), MulSIMD(FDPart3_Rational_1_2, hDD_dD001))))))))), FusedMulAddSIMD(FDPart3_Integer_8, MulSIMD(MulSIMD(FDPart341, FDPart364), MulSIMD(FDPart3_NegativeOne_, FusedMulAddSIMD(FDPart3_Rational_1_2, MulSIMD(MulSIMD(FDPart370, FDPart3_NegativeOne_), MulSIMD(cf_dD1, NegFusedMulAddSIMD(FDPart364, MulSIMD(MulSIMD(FDPart30, FDPart341), MulSIMD(FDPart3_Rational_1_2, hDD_dD111)), NegFusedMulSubSIMD(FDPart393, MulSIMD(MulSIMD(FDPart35, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart394, FDPart3_Rational_1_2)))))), FusedMulSubSIMD(FDPart387, FusedMulSubSIMD(FDPart370, MulSIMD(cf_dD1, cf_dD1), cf_dDD11), MulSIMD(MulSIMD(FDPart370, FDPart3_Rational_1_2), MulSIMD(cf_dD0, NegFusedMulAddSIMD(FDPart364, MulSIMD(MulSIMD(FDPart30, FDPart339), MulSIMD(FDPart3_Rational_1_2, hDD_dD111)), NegFusedMulSubSIMD(FDPart394, MulSIMD(MulSIMD(FDPart347, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart324, FDPart364), MulSIMD(FDPart393, FDPart3_Rational_1_2)))))))))), FusedMulAddSIMD(FDPart35, MulSIMD(FDPart365, RbarDD12), FusedMulAddSIMD(FDPart3_Integer_8, MulSIMD(MulSIMD(FDPart327, FDPart364), MulSIMD(FDPart3_NegativeOne_, FusedMulSubSIMD(FDPart3_Rational_1_2, MulSIMD(MulSIMD(FDPart370, FDPart3_NegativeOne_), MulSIMD(cf_dD1, NegFusedMulSubSIMD(FDPart386, MulSIMD(MulSIMD(FDPart341, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart385, FDPart3_Rational_1_2))))), MulSIMD(MulSIMD(FDPart370, FDPart3_Rational_1_2), MulSIMD(cf_dD0, NegFusedMulSubSIMD(FDPart385, MulSIMD(MulSIMD(FDPart347, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(FDPart386, FDPart3_Rational_1_2)))))))), FusedMulAddSIMD(FDPart341, MulSIMD(FDPart364, RbarDD11), FusedMulAddSIMD(FDPart347, MulSIMD(FDPart364, RbarDD00), FusedMulAddSIMD(FDPart327, MulSIMD(FDPart364, RbarDD22), FusedMulAddSIMD(FDPart339, MulSIMD(FDPart365, RbarDD01), SubSIMD(FusedMulSubSIMD(FDPart324, MulSIMD(FDPart365, RbarDD02), MulSIMD(MulSIMD(FDPart324, FDPart364), MulSIMD(FDPart3_Integer_16, FusedMulSubSIMD(FDPart3_Rational_1_2, MulSIMD(MulSIMD(FDPart370, FDPart3_NegativeOne_), MulSIMD(cf_dD1, NegFusedMulSubSIMD(FDPart374, MulSIMD(MulSIMD(FDPart35, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart341, FDPart364), MulSIMD(FDPart378, FDPart3_Rational_1_2))))), MulSIMD(MulSIMD(FDPart370, FDPart3_Rational_1_2), MulSIMD(cf_dD0, NegFusedMulSubSIMD(FDPart378, MulSIMD(MulSIMD(FDPart339, FDPart364), FDPart3_Rational_1_2), MulSIMD(MulSIMD(FDPart324, FDPart364), MulSIMD(FDPart374, FDPart3_Rational_1_2))))))))), MulSIMD(MulSIMD(FDPart366, FDPart3_Integer_4), MulSIMD(MulSIMD(FDPart339, FDPart364), MulSIMD(cf_dD0, cf_dD1)))))))))))))))), NegFusedMulAddSIMD(FDPart30, MulSIMD(aDD11, FusedMulAddSIMD(FDPart329, FDPart36, FusedMulAddSIMD(FDPart319, MulSIMD(FDPart341, FDPart344), FusedMulAddSIMD(FDPart335, MulSIMD(FDPart341, FDPart35), FusedMulAddSIMD(MulSIMD(FDPart319, FDPart336), MulSIMD(FDPart342, aDD02), FusedMulAddSIMD(FDPart321, MulSIMD(FDPart341, FDPart341), MulSIMD(FDPart326, MulSIMD(FDPart339, FDPart339)))))))), FusedMulAddSIMD(MulSIMD(aDD02, f0_of_xx0), MulSIMD(MulSIMD(FDPart3_Integer_2, FDPart3_NegativeOne_), MulSIMD(f1_of_xx1, FusedMulAddSIMD(FDPart327, MulSIMD(FDPart339, FDPart351), FusedMulAddSIMD(FDPart324, MulSIMD(FDPart326, FDPart347), FusedMulAddSIMD(FDPart324, MulSIMD(FDPart327, FDPart329), FusedMulAddSIMD(FDPart348, FDPart356, FusedMulAddSIMD(FDPart321, MulSIMD(FDPart339, FDPart35), FusedMulAddSIMD(FDPart327, MulSIMD(FDPart349, FDPart352), FusedMulAddSIMD(FDPart347, MulSIMD(FDPart35, FDPart356), FusedMulAddSIMD(FDPart332, FDPart351, MulSIMD(FDPart345, FDPart352))))))))))), FusedMulSubSIMD(FDPart3_Rational_2_3, MulSIMD(trK, trK), MulSIMD(aDD00, FusedMulAddSIMD(FDPart338, FDPart349, FusedMulAddSIMD(FDPart344, FDPart349, FusedMulAddSIMD(FDPart30, MulSIMD(FDPart346, aDD11), FusedMulAddSIMD(FDPart312, MulSIMD(FDPart345, aDD22), FusedMulAddSIMD(FDPart326, MulSIMD(FDPart347, FDPart347), MulSIMD(FDPart335, FDPart348))))))))))))));
          WriteSIMD(&aux_gfs[IDX4S(HGF, i0, i1, i2)], __RHS_exp_0);
        }
      } // END LOOP: for (int i0 = NGHOSTS; i0 < NGHOSTS+Nxx0; i0 += SIMD_width)
    } // END LOOP: for (int i1 = NGHOSTS; i1 < NGHOSTS+Nxx1; i1++)
  } // END LOOP: for (int i2 = NGHOSTS; i2 < NGHOSTS+Nxx2; i2++)
}
