// Set free-parameter values.

// Outer boundary condition choice:
griddata.params.outer_bc_type = RADIATION_OUTER_BCS;

// Set the default CFL Factor. Can be overwritten at command line.
REAL CFL_FACTOR = 0.5;

// Set free-parameter values for BSSN evolution:
griddata.params.eta = 2.0;

// Set free parameters for the (Brill-Lindquist) initial data
griddata.params.BH1_posn_x = 0.0; griddata.params.BH1_posn_y = 0.0; griddata.params.BH1_posn_z =+0.25;
griddata.params.BH2_posn_x = 0.0; griddata.params.BH2_posn_y = 0.0; griddata.params.BH2_posn_z =-0.25;
griddata.params.BH1_mass = 0.5; griddata.params.BH2_mass = 0.5;

// Set free-parameter values.

const REAL domain_size    = 150;
const REAL sinh_width     = 0.2;
const REAL sinhv2_const_dr= 0.05;
const REAL SymTP_bScale   = 0.5;

griddata.params.AMPL = domain_size;
griddata.params.SINHW=  sinh_width;

