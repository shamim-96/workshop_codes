#include "./NRPy_basic_defines.h"
#include "./NRPy_function_prototypes.h"
#include "time.h"
/*
 * // main() function:
 * // Step 0: Read command-line input, set up grid structure, allocate memory for gridfunctions, set up coordinates
 * // Step 1: Set up initial data to an exact solution
 * // Step 2: Start the timer, for keeping track of how fast the simulation is progressing.
 * // Step 3: Integrate the initial data forward in time using the chosen RK-like Method of
 * //         Lines timestepping algorithm, and output periodic simulation diagnostics
 * // Step 3.a: Output 2D data file periodically, for visualization
 * // Step 3.b: Step forward one timestep (t -> t+dt) in time using
 * //           chosen RK-like MoL timestepping algorithm
 * // Step 3.c: If t=t_final, output conformal factor & Hamiltonian
 * //           constraint violation to 2D data file
 * // Step 3.d: Progress indicator printing to stderr
 * // Step 4: Free all allocated memory
 */
int main(int argc, const char *argv[]) {

  griddata_struct griddata;
  set_Cparameters_to_default(&griddata.params);

  // Step 0.a: Set free parameters, overwriting Cparameters defaults
  //          by hand or with command-line input, as desired.
#include "free_parameters.h"

  // Step 0.b: Read command-line input, error out if nonconformant
  if((argc != 4 && argc != 5) || atoi(argv[1]) < NGHOSTS || atoi(argv[2]) < NGHOSTS || atoi(argv[3]) < 2 /* FIXME; allow for axisymmetric sims */) {
    fprintf(stderr,"Error: Expected three command-line arguments: ./BrillLindquist_Playground Nx0 Nx1 Nx2,\n");
    fprintf(stderr,"where Nx[0,1,2] is the number of grid points in the 0, 1, and 2 directions.\n");
    fprintf(stderr,"Nx[] MUST BE larger than NGHOSTS (= %d)\n",NGHOSTS);
    exit(1);
  }
  if(argc == 5) {
    CFL_FACTOR = strtod(argv[4],NULL);
  }
  if(CFL_FACTOR > 0.5 && atoi(argv[3])!=2) {
    fprintf(stderr,"WARNING: CFL_FACTOR was set to %e, which is > 0.5.\n",CFL_FACTOR);
    fprintf(stderr,"         This will generally only be stable if the simulation is purely axisymmetric\n");
    fprintf(stderr,"         However, Nx2 was set to %d>2, which implies a non-axisymmetric simulation\n",atoi(argv[3]));
  }
  // Step 0.c: Set up numerical grid structure, first in space...
  const int Nxx[3] = { atoi(argv[1]), atoi(argv[2]), atoi(argv[3]) };
  if(Nxx[0]%2 != 0 || Nxx[1]%2 != 0 || Nxx[2]%2 != 0) {
    fprintf(stderr,"Error: Cannot guarantee a proper cell-centered grid if number of grid cells not set to even number.\n");
    fprintf(stderr,"       For example, in case of angular directions, proper symmetry zones will not exist.\n");
    exit(1);
  }

  // Step 0.d: Uniform coordinate grids are stored to *xx[3]
  // Step 0.d.i: Set bcstruct
  {
    int EigenCoord;
    EigenCoord = 1;
    // Step 0d.ii: Call set_Nxx_dxx_invdx_params__and__xx(), which sets
    //             params Nxx,Nxx_plus_2NGHOSTS,dxx,invdx, and xx[] for the
    //             chosen Eigen-CoordSystem.
    set_Nxx_dxx_invdx_params__and__xx(EigenCoord, Nxx, &griddata.params, griddata.xx);
    // Step 0.e: Find ghostzone mappings; set up bcstruct
    bcstruct_set_up(&griddata.params, griddata.xx, &griddata.bcstruct);
    // Step 0.e.i: Free allocated space for xx[][] array
    for(int i=0;i<3;i++) free(griddata.xx[i]);

    // Step 0.f: Call set_Nxx_dxx_invdx_params__and__xx(), which sets
    //          params Nxx,Nxx_plus_2NGHOSTS,dxx,invdx, and xx[] for the
    //          chosen (non-Eigen) CoordSystem.
    EigenCoord = 0;
    set_Nxx_dxx_invdx_params__and__xx(EigenCoord, Nxx, &griddata.params, griddata.xx);
  }

  // Step 0.g: Time coordinate parameters
  griddata.params.t_final = 1.5*domain_size; /* Final time is set so that at t=t_final,
                                              * data at the origin have not been corrupted
                                              * by the approximate outer boundary condition */

  // Step 0.h: Set timestep based on smallest proper distance between gridpoints and CFL factor
  griddata.params.dt = find_timestep(&griddata.params, griddata.xx, CFL_FACTOR);
  //fprintf(stderr,"# Timestep set to = %e\n",(double)dt);
  const REAL out_psi4_approx_every_t = 0.5;
  int output_psi4_every_N = (int)(out_psi4_approx_every_t/griddata.params.dt + 0.5);
  if(output_psi4_every_N == 0) output_psi4_every_N = 1;

  const REAL out_2D_approx_every_t = 5.0;
  // Ntot = N_outputs * output_every_N -> output_every_N = Ntot/N_outputs; set N_outputs=800
  int output_2D_every_N = (int)(out_2D_approx_every_t/griddata.params.dt + 0.5);
  if(output_2D_every_N == 0) output_2D_every_N = 1;

  // Step 0.i: Error out if the number of auxiliary gridfunctions outnumber evolved gridfunctions.
  //              This is a limitation of the RK method. You are always welcome to declare & allocate
  //              additional gridfunctions by hand.
  if(NUM_AUX_GFS > NUM_EVOL_GFS) {
    fprintf(stderr,"Error: NUM_AUX_GFS > NUM_EVOL_GFS. Either reduce the number of auxiliary gridfunctions,\n");
    fprintf(stderr,"       or allocate (malloc) by hand storage for *diagnostic_output_gfs. \n");
    exit(1);
  }

  // Step 0.j: Declare struct for gridfunctions and allocate memory for y_n_gfs gridfunctions
  MoL_malloc_y_n_gfs(&griddata.params, &griddata.gridfuncs);

  // Step 0.k: Set up precomputed reference metric arrays
  // Step 0.k.i: Allocate space for precomputed reference metric arrays.
  rfm_precompute_rfmstruct_malloc(&griddata.params, &griddata.rfmstruct);

  // Step 0.k.ii: Define precomputed reference metric arrays.
  rfm_precompute_rfmstruct_define(&griddata.params, griddata.xx, &griddata.rfmstruct);
  // Step 0.l: Set up initial data to an exact solution (Brill-Lindquist)
  ID_persist_struct ID_persist;
  initial_data_reader__convert_ADM_Cartesian_to_BSSN(&griddata, &ID_persist, BrillLindquist);

  // Step 0.m: Allocate memory for non-y_n_gfs gridfunctions
  MoL_malloc_non_y_n_gfs(&griddata.params, &griddata.gridfuncs);

  // Step 0.n: Apply boundary conditions, as initial data
  //          are sometimes ill-defined in ghost zones.
  //          E.g., spherical initial data might not be
  //          properly defined at points where r=-1.
  apply_bcs_outerextrap_and_inner(&griddata.params, &griddata.bcstruct, griddata.gridfuncs.y_n_gfs);
  enforce_detgammahat_constraint(&griddata.params, &griddata.rfmstruct, griddata.gridfuncs.y_n_gfs);

  // Step 1: Start the timer, for keeping track of how fast the simulation is progressing.
#ifdef __linux__ // Use high-precision timer in Linux.
  struct timespec start, end;
  clock_gettime(CLOCK_REALTIME, &start);
#else     // Resort to low-resolution, standards-compliant timer in non-Linux OSs
  // http://www.cplusplus.com/reference/ctime/time/
  time_t start_timer,end_timer;
  time(&start_timer); // Resolution of one second...
#endif

  const int Nxx_plus_2NGHOSTS0 = griddata.params.Nxx_plus_2NGHOSTS0;
  const int Nxx_plus_2NGHOSTS1 = griddata.params.Nxx_plus_2NGHOSTS1;
  const int Nxx_plus_2NGHOSTS2 = griddata.params.Nxx_plus_2NGHOSTS2;

  int num_R_ext_idx = 0;
  for(int R_ext_idx = (Nxx_plus_2NGHOSTS0-NGHOSTS)/4; R_ext_idx<(Nxx_plus_2NGHOSTS0-NGHOSTS)*0.9; R_ext_idx+=10) num_R_ext_idx++;
  int *restrict list_of_R_ext_idxs = (int *restrict)malloc(sizeof(int)*num_R_ext_idx);
  int dummy = 0;
  for(int R_ext_idx = (Nxx_plus_2NGHOSTS0-NGHOSTS)/4; R_ext_idx<(Nxx_plus_2NGHOSTS0-NGHOSTS)*0.9; R_ext_idx+=10) { list_of_R_ext_idxs[dummy] = R_ext_idx; dummy++; }

  // Step 2: Integrate the initial data forward in time using the chosen RK-like Method of
  //         Lines timestepping algorithm, and output periodic simulation diagnostics
  while(griddata.params.time < griddata.params.t_final)
    { // Main loop to progress forward in time.
    // Step 3.a: Check for NaNs -- has the simulation gone bad?
    if(griddata.params.n % 10 == 0) {
      int num_nans = 0;
#pragma omp parallel for reduction(+:num_nans)
      LOOP_REGION(NGHOSTS,Nxx_plus_2NGHOSTS0-NGHOSTS,  NGHOSTS,Nxx_plus_2NGHOSTS1-NGHOSTS,  NGHOSTS,Nxx_plus_2NGHOSTS2-NGHOSTS)
        if(isnan(griddata.gridfuncs.y_n_gfs[IDX4S(CFGF, i0, i1, i2)])) num_nans++;
      if(num_nans > 0) {
        char filename[100];  sprintf(filename, "nan_checker_results.txt"); FILE *nancheck_file = fopen(filename, "w");
        LOOP_REGION(NGHOSTS,Nxx_plus_2NGHOSTS0-NGHOSTS,  NGHOSTS,Nxx_plus_2NGHOSTS1-NGHOSTS,  NGHOSTS,Nxx_plus_2NGHOSTS2-NGHOSTS) {
          if(isnan(griddata.gridfuncs.y_n_gfs[IDX4S(CFGF, i0, i1, i2)])) {
            REAL xCart[3];  xx_to_Cart(&griddata.params, griddata.xx, i0,i1,i2, xCart);
            fprintf(nancheck_file, "%e %e %e | ERROR, found NAN at time %e ; %d %d %d\n", xCart[0], xCart[1], xCart[2], griddata.params.time, i0,i1,i2);
          }
        }
        fclose(nancheck_file);
        fprintf(stderr, "\nFOUND NANs, exiting...\n"); exit(1);
      }
    }

    // Step 3.b: Perform diagnostics.
    if(griddata.params.n % output_2D_every_N == 0) {
      // Step 3.b.i: Output 2D data file periodically, for visualization
      // Evaluate BSSN constraints (currently only Hamiltonian constraint violation computed).
      Ricci_eval(&griddata.params, &griddata.rfmstruct, griddata.gridfuncs.y_n_gfs, griddata.gridfuncs.auxevol_gfs);  // <- depends on Ricci.
      BSSN_constraints(&griddata.params, &griddata.rfmstruct, griddata.gridfuncs.y_n_gfs, griddata.gridfuncs.auxevol_gfs, griddata.gridfuncs.diagnostic_output_gfs);

      char filename[100];
      sprintf(filename,"out%d-%08d.txt",Nxx[0],griddata.params.n);
      FILE *out2D = fopen(filename, "w");
      LOOP_REGION(NGHOSTS,Nxx_plus_2NGHOSTS0-NGHOSTS,
                  NGHOSTS,Nxx_plus_2NGHOSTS1-NGHOSTS,
                  NGHOSTS,Nxx_plus_2NGHOSTS2-NGHOSTS) {
        const int idx = IDX3S(i0,i1,i2);
        REAL xCart[3];  xx_to_Cart(&griddata.params,griddata.xx,i0,i1,i2, xCart);
        fprintf(out2D,"%e %e %e %e\n",
                xCart[1],xCart[2],
                griddata.gridfuncs.y_n_gfs[IDX4ptS(CFGF,idx)],log10(fabs(griddata.gridfuncs.diagnostic_output_gfs[IDX4ptS(HGF,idx)])));
      }
      fclose(out2D);

      // Step 3.b.i.a: Output BSSN fields on the meridional plane (one phi slice; the
      //               simulation is axisymmetric), read by the apparent-horizon finder
      //               in Step 7.b.i. hDD and aDD are rescaled, i.e. components in the
      //               orthonormal (r,theta,phi) frame; cf = W.
      sprintf(filename,"ahdata%d-%08d.txt",Nxx[0],griddata.params.n);
      FILE *outAH = fopen(filename, "w");
      fprintf(outAH,"# time = %.15e\n",(double)griddata.params.time);
      fprintf(outAH,"# i0 i1 r theta cf hDD00 hDD01 hDD11 hDD22 aDD00 aDD01 aDD11 aDD22 trK\n");
      {
        const REAL *restrict y_n = griddata.gridfuncs.y_n_gfs;
        const int i2 = NGHOSTS;
        for(int i1=NGHOSTS;i1<Nxx_plus_2NGHOSTS1-NGHOSTS;i1++) for(int i0=NGHOSTS;i0<Nxx_plus_2NGHOSTS0-NGHOSTS;i0++) {
          const int idx = IDX3S(i0,i1,i2);
          REAL xCart[3];  xx_to_Cart(&griddata.params,griddata.xx,i0,i1,i2, xCart);
          const REAL rr = sqrt(xCart[0]*xCart[0] + xCart[1]*xCart[1] + xCart[2]*xCart[2]);
          fprintf(outAH,"%d %d %.15e %.15e %.15e %.15e %.15e %.15e %.15e %.15e %.15e %.15e %.15e %.15e\n",
                  i0,i1, (double)rr, (double)griddata.xx[1][i1],
                  (double)y_n[IDX4ptS(CFGF,idx)],
                  (double)y_n[IDX4ptS(HDD00GF,idx)],(double)y_n[IDX4ptS(HDD01GF,idx)],
                  (double)y_n[IDX4ptS(HDD11GF,idx)],(double)y_n[IDX4ptS(HDD22GF,idx)],
                  (double)y_n[IDX4ptS(ADD00GF,idx)],(double)y_n[IDX4ptS(ADD01GF,idx)],
                  (double)y_n[IDX4ptS(ADD11GF,idx)],(double)y_n[IDX4ptS(ADD22GF,idx)],
                  (double)y_n[IDX4ptS(TRKGF,idx)]);
        }
      }
      fclose(outAH);
      }
    if(griddata.params.n % output_psi4_every_N == 0) {
      // Step 3.b.ii: Decompose psi4 Weyl scalar into spin-weight -2 spherical harmonics.
      //              This scalar encodes outgoing gravitational wave content.
      psi4_part0(&griddata.params, griddata.gridfuncs.y_n_gfs, griddata.xx, griddata.gridfuncs.diagnostic_output_gfs);
      psi4_part1(&griddata.params, griddata.gridfuncs.y_n_gfs, griddata.xx, griddata.gridfuncs.diagnostic_output_gfs);
      psi4_part2(&griddata.params, griddata.gridfuncs.y_n_gfs, griddata.xx, griddata.gridfuncs.diagnostic_output_gfs);
      driver__spherlikegrids__psi4_spinweightm2_decomposition(&griddata.params, griddata.gridfuncs.diagnostic_output_gfs,
                                                              list_of_R_ext_idxs, num_R_ext_idx, griddata.xx, xx_to_Cart);
    }

    // Step 3.c: Step forward one timestep (t -> t+dt) in time using
    //           chosen RK-like MoL timestepping algorithm
    MoL_step_forward_in_time(&griddata);

    // Step 3.d: If t=t_final, output conformal factor & Hamiltonian
    //           constraint violation to 2D data file
    if(griddata.params.time > (griddata.params.t_final - griddata.params.dt)) {
      // Evaluate BSSN constraints (currently only Hamiltonian constraint violation computed).
      Ricci_eval(&griddata.params, &griddata.rfmstruct, griddata.gridfuncs.y_n_gfs, griddata.gridfuncs.auxevol_gfs);  // <- depends on Ricci.
      BSSN_constraints(&griddata.params, &griddata.rfmstruct, griddata.gridfuncs.y_n_gfs, griddata.gridfuncs.auxevol_gfs, griddata.gridfuncs.diagnostic_output_gfs);
      char filename[100];
      sprintf(filename,"out%d.txt",Nxx[0]);
      FILE *out2D = fopen(filename, "w");
      LOOP_REGION(NGHOSTS,Nxx_plus_2NGHOSTS0-NGHOSTS,
                  NGHOSTS,Nxx_plus_2NGHOSTS1-NGHOSTS,
                  NGHOSTS,Nxx_plus_2NGHOSTS2-NGHOSTS) {
        int idx = IDX3S(i0,i1,i2);
        REAL xCart[3];  xx_to_Cart(&griddata.params,griddata.xx,i0,i1,i2, xCart);
        fprintf(out2D,"%e %e %e %e\n",xCart[1],xCart[2],
                griddata.gridfuncs.y_n_gfs[IDX4ptS(CFGF,idx)],log10(fabs(griddata.gridfuncs.diagnostic_output_gfs[IDX4ptS(HGF,idx)])));
      }
      fclose(out2D);
    }

    // Step 3.e: Progress indicator printing to stderr.
    //      Note that we're at the end of an iteration, so n=0
    //      indicates we are actually at the start of iteration 1.
    if((griddata.params.n + 1) % 10 == 0 ||
       (griddata.params.time > griddata.params.t_final + griddata.params.dt) ) {
      // Step 3.d.i: Measure average time per iteration
#ifdef __linux__ // Use high-precision timer in Linux.
      clock_gettime(CLOCK_REALTIME, &end);
      const long long unsigned int time_in_ns = 1000000000L * (end.tv_sec - start.tv_sec) + end.tv_nsec - start.tv_nsec;
#else     // Resort to low-resolution, standards-compliant timer in non-Linux OSs
      time(&end_timer); // Resolution of one second...
      REAL time_in_ns = difftime(end_timer,start_timer)*1.0e9+0.5; // Round up to avoid divide-by-zero.
#endif
      const REAL s_per_iteration_avg = ((REAL)time_in_ns / (REAL)(griddata.params.n + 1)) / 1.0e9;
      //  We are at the n+1st iteration now  ---------------------v        -------^
      const int iterations_remaining = (int)(griddata.params.t_final/griddata.params.dt + 0.5) - (griddata.params.n + 1);
      const REAL seconds_remaining = (int)(s_per_iteration_avg * (REAL)iterations_remaining);
      const int time_remaining__hrs  = (int)(seconds_remaining / 3600.0);
      const int time_remaining__mins = (int)(seconds_remaining / 60.0) % 60;
      const int time_remaining__secs = (int)(seconds_remaining) - time_remaining__mins*60 - time_remaining__hrs*3600;
      //const REAL num_RHS_pt_evals = (REAL)(Nxx[0]*Nxx[1]*Nxx[2]) * 4.0 * (REAL)(n+1); // 4 RHS evals per gridpoint for RK4
      //const REAL RHS_pt_evals_per_sec = num_RHS_pt_evals / ((REAL)time_in_ns / 1.0e9);

      // Step 3.d.ii: Output simulation progress to stderr
      fprintf(stderr,"%c[2K", 27); // Clear the line
      fprintf(stderr,"It: %d t=%.2f dt=%.2e | log10H: %.1f | %.1f%%; ETA %dh%dm%ds | t/h %.2f\r",
              (griddata.params.n), (double)((griddata.params.n)*griddata.params.dt), (double)griddata.params.dt,
              (double)log10(fabs(griddata.gridfuncs.diagnostic_output_gfs[IDX4ptS(HGF,(int)(Nxx_plus_2NGHOSTS0*Nxx_plus_2NGHOSTS1*Nxx_plus_2NGHOSTS2*0.5))])),
              (double)(100.0*(REAL)(griddata.params.n)/(REAL)(int)((griddata.params.t_final/griddata.params.dt + 0.5))),
              time_remaining__hrs, time_remaining__mins, time_remaining__secs,
              (double)(griddata.params.dt * 3600.0 / s_per_iteration_avg));
      fflush(stderr); // Flush the stderr buffer
    } // End progress indicator if(griddata.params.n % 10 == 0)
  } // End main loop to progress forward in time.
  fprintf(stderr,"\n"); // Clear the final line of output from progress indicator.

  // Step 4: Free all allocated memory
  free(list_of_R_ext_idxs);
  rfm_precompute_rfmstruct_freemem(&griddata.params, &griddata.rfmstruct);
  free(griddata.bcstruct.inner_bc_array);
  for(int ng=0;ng<NGHOSTS*3;ng++) free(griddata.bcstruct.pure_outer_bc_array[ng]);
  MoL_free_memory_y_n_gfs(&griddata.params, &griddata.gridfuncs);
  MoL_free_memory_non_y_n_gfs(&griddata.params, &griddata.gridfuncs);
  for(int i=0;i<3;i++) free(griddata.xx[i]);

  return 0;
}
