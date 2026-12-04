! -*-f90-*-
subroutine problem
     
  use GR1D_module
  use hybrid_eos_module
  use poly_eos_module
  use ideal_eos_module
  implicit none
  
  integer i
  
  real*8 xmin,xmax,mindx
  character(len=100) outfilename
  
  ! which eos do we want to use; eos scalars
  write(*,*) "Setting up EOS: ", eoskey
  if(eoskey.eq.1) then
     K1 = hybridK1
     K2 = hybridK2
     K3 = hybridK3
     K4 = hybridK4
     K5 = hybridK5
     K6 = hybridK6
     K7 = hybridK7
     K8 = hybridK8
     K9 = hybridK9
     K10 = hybridK10
     K11 = hybridK11
     K12 = hybridK12
     K13 = hybridK13
     K14 = hybridK14
     K15 = hybridK15
     K16 = hybridK16
     K17 = hybridK17
     K18 = hybridK18
     K19 = hybridK19
     K20 = hybridK20
     gammath = hybridgamma_th
     gamma1 = hybridgamma1
     gamma2 = hybridgamma2
     gamma3 = hybridgamma3
     gamma4 = hybridgamma4
     gamma5 = hybridgamma5
     gamma6 = hybridgamma6
     gamma7 = hybridgamma7
     gamma8 = hybridgamma8
     gamma9 = hybridgamma9
     gamma10 = hybridgamma10
     gamma11 = hybridgamma11
     gamma12 = hybridgamma12
     gamma13 = hybridgamma13
     gamma14 = hybridgamma14
     gamma15 = hybridgamma15
     gamma16 = hybridgamma16
     gamma17 = hybridgamma17
     gamma18 = hybridgamma18
     gamma19 = hybridgamma19
     gamma20 = hybridgamma20
     rho1 = hybridrho1
     rho2 = hybridrho2
     rho3 = hybridrho3
     rho4 = hybridrho4
     rho5 = hybridrho5
     rho6 = hybridrho6
     rho7 = hybridrho7
     rho8 = hybridrho8
     rho9 = hybridrho9
     rho10 = hybridrho10
     rho11 = hybridrho11
     rho12 = hybridrho12
     rho13 = hybridrho13
     rho14 = hybridrho14
     rho15 = hybridrho15
     rho16 = hybridrho16
     rho17 = hybridrho17
     rho18 = hybridrho18
     rho19 = hybridrho19
     A1 = hybridA1
     A2 = hybridA2
     A3 = hybridA3
     A4 = hybridA4
     A5 = hybridA5
     A6 = hybridA6
     A7 = hybridA7
     A8 = hybridA8
     A9 = hybridA9
     A10 = hybridA10
     A11 = hybridA11
     A12 = hybridA12
     A13 = hybridA13
     A14 = hybridA14
     A15 = hybridA15
     A16 = hybridA16
     A17 = hybridA17
     A18 = hybridA18
     A19 = hybridA19
     A20 = hybridA20
     !call init_hybrid_eos
  else if (eoskey.eq.2) then
     polyK = 1.455175d05 !1.2435d15 * (0.5d0**(4.d0/3.d0))
     polygamma = 2.0d0 !5.0d0/3.0d0
     !polyK = 1.455e5 !for PNS migration test
     !polygamma = 2.0d0 !for PNS migration test
  else if (eoskey.eq.4) then
     idealgamma = 1.4d0
     idealK1 =  1.2435d15 * (0.5d0**(4.d0/3.d0))
  else if(eoskey.eq.3) then
     write(6,*) "Using the NUC_EOS interface."
  else
     stop "choice of eos not implemented"
  endif
  
  if(initial_data.eq."Collapse") then

     write(*,*) "Collapsing a star!"
     call collapse
     
  else if (initial_data .eq. "Shocktube") then
     
     write(*,*) "Shock Tube!"
     call shocktube
     
  else if(initial_data.eq."Sedov") then
     
     write(*,*) "Sedov Blast Wave!"
     call sedov
     
  else if(initial_data.eq."OSC") then

     write(*,*) "OSCing!"
     call OSC

  else if(initial_data.eq."M1test") then

     !setup everything in for the M1test
     write(*,*) "Setting up M1 test case #",M1_testcase_number
     call M1test(M1_testcase_number)

  else 
     
     stop "Please specify initial data!"
     
  endif
  
  call boundaries(0,0)
     
  outfilename = trim(adjustl(outdir))//"/volume.xg"
  call output_single(volume,outfilename)

  ! set up "metric"
  if(geometry.eq.2) then
     sqrt_gamma(:) = X(:)*x1(:)**2
  else
     sqrt_gamma(:) = 1.0d0
  endif
  
  
end subroutine problem
