#include "./NRPy_basic_defines.h"
/*
 * Enforce the det(gammabar) = det(gammahat) (algebraic) constraint
 */
void enforce_detgammahat_constraint(const paramstruct *restrict params, const rfm_struct *restrict rfmstruct, REAL *restrict in_gfs) {
#include "./set_Cparameters.h"

  for (int i2 = 0; i2 < Nxx_plus_2NGHOSTS2; i2++) {
    #include "rfm_files/rfm_struct__read2.h"
    #pragma omp parallel for
    for (int i1 = 0; i1 < Nxx_plus_2NGHOSTS1; i1++) {
      #include "rfm_files/rfm_struct__read1.h"
      for (int i0 = 0; i0 < Nxx_plus_2NGHOSTS0; i0++) {
        #include "rfm_files/rfm_struct__read0.h"
        {
          /*
           * NRPy+ Finite Difference Code Generation, Step 1 of 2: Read from main memory and compute finite difference stencils:
           */
          const double hDD00 = in_gfs[IDX4S(HDD00GF, i0,i1,i2)];
          const double hDD01 = in_gfs[IDX4S(HDD01GF, i0,i1,i2)];
          const double hDD02 = in_gfs[IDX4S(HDD02GF, i0,i1,i2)];
          const double hDD11 = in_gfs[IDX4S(HDD11GF, i0,i1,i2)];
          const double hDD12 = in_gfs[IDX4S(HDD12GF, i0,i1,i2)];
          const double hDD22 = in_gfs[IDX4S(HDD22GF, i0,i1,i2)];
          /*
           * NRPy+ Finite Difference Code Generation, Step 2 of 2: Evaluate SymPy expressions and write to main memory:
           */
          const double FDPart30 = ((f0_of_xx0__D0)*(f0_of_xx0__D0));
          const double FDPart31 = ((f1_of_xx1)*(f1_of_xx1));
          const double FDPart32 = ((f0_of_xx0)*(f0_of_xx0)*(f0_of_xx0)*(f0_of_xx0));
          const double FDPart35 = ((f0_of_xx0)*(f0_of_xx0));
          const double FDPart34 = FDPart30*hDD00 + FDPart30;
          const double FDPart36 = FDPart35*hDD11 + FDPart35;
          const double FDPart37 = FDPart31*FDPart35;
          const double FDPart38 = FDPart37*hDD22 + FDPart37;
          const double FDPart39 = cbrt(fabs(FDPart30*FDPart31*FDPart32)/(2*FDPart30*FDPart31*FDPart32*hDD01*hDD02*hDD12 - FDPart30*FDPart35*FDPart38*((hDD01)*(hDD01)) - FDPart30*FDPart36*FDPart37*((hDD02)*(hDD02)) - FDPart31*FDPart32*FDPart34*((hDD12)*(hDD12)) + FDPart34*FDPart36*FDPart38));
          in_gfs[IDX4S(HDD00GF, i0, i1, i2)] = FDPart39*(hDD00 + 1) - 1;
          in_gfs[IDX4S(HDD01GF, i0, i1, i2)] = FDPart39*hDD01;
          in_gfs[IDX4S(HDD02GF, i0, i1, i2)] = FDPart39*hDD02;
          in_gfs[IDX4S(HDD11GF, i0, i1, i2)] = FDPart39*(hDD11 + 1) - 1;
          in_gfs[IDX4S(HDD12GF, i0, i1, i2)] = FDPart39*hDD12;
          in_gfs[IDX4S(HDD22GF, i0, i1, i2)] = FDPart39*(hDD22 + 1) - 1;
        }
      } // END LOOP: for (int i0 = 0; i0 < Nxx_plus_2NGHOSTS0; i0++)
    } // END LOOP: for (int i1 = 0; i1 < Nxx_plus_2NGHOSTS1; i1++)
  } // END LOOP: for (int i2 = 0; i2 < Nxx_plus_2NGHOSTS2; i2++)
}
