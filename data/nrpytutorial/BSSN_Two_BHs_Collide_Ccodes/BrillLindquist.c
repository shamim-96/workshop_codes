#include "./NRPy_basic_defines.h"
#include "./NRPy_function_prototypes.h"
/*
 * BrillLindquist initial data
 */
void BrillLindquist(const paramstruct *params, const REAL xCart[3], const ID_persist_struct *restrict ID_persist, initial_data_struct *restrict initial_data) {
#include "./set_Cparameters.h"

  const REAL Cartxyz0=xCart[0], Cartxyz1=xCart[1], Cartxyz2=xCart[2];
  const double tmp1 = -Cartxyz1;
  const double tmp3 = (1.0/2.0)*BH1_mass/pow(((-BH1_posn_x + Cartxyz0)*(-BH1_posn_x + Cartxyz0)) + ((-BH1_posn_y - tmp1)*(-BH1_posn_y - tmp1)) + ((-BH1_posn_z + Cartxyz2)*(-BH1_posn_z + Cartxyz2)), 1.0/2.0) + (1.0/2.0)*BH2_mass/pow(((-BH2_posn_x + Cartxyz0)*(-BH2_posn_x + Cartxyz0)) + ((-BH2_posn_y - tmp1)*(-BH2_posn_y - tmp1)) + ((-BH2_posn_z + Cartxyz2)*(-BH2_posn_z + Cartxyz2)), 1.0/2.0) + 1;
  const double tmp4 = ((tmp3)*(tmp3)*(tmp3)*(tmp3));
  initial_data->BSphorCartU0 = 0;
  initial_data->BSphorCartU1 = 0;
  initial_data->BSphorCartU2 = 0;
  initial_data->KSphorCartDD00 = 0;
  initial_data->KSphorCartDD01 = 0;
  initial_data->KSphorCartDD02 = 0;
  initial_data->KSphorCartDD11 = 0;
  initial_data->KSphorCartDD12 = 0;
  initial_data->KSphorCartDD22 = 0;
  initial_data->alpha = (1.0/((tmp3)*(tmp3)));
  initial_data->betaSphorCartU0 = 0;
  initial_data->betaSphorCartU1 = 0;
  initial_data->betaSphorCartU2 = 0;
  initial_data->gammaSphorCartDD00 = tmp4;
  initial_data->gammaSphorCartDD01 = 0;
  initial_data->gammaSphorCartDD02 = 0;
  initial_data->gammaSphorCartDD11 = tmp4;
  initial_data->gammaSphorCartDD12 = 0;
  initial_data->gammaSphorCartDD22 = tmp4;
}
