!-*-f90-*-
! made chnages here - included declarations of real*8
subroutine eos_full(i,xrhoi,    &
     xtemp,                   &
     xye,                     &
     xenri,                   &
     xprs,                    &
     xprs_th,                 & 
     xent,                    &
     xcs2,                    &
     xdedt,                   &
     xdpderho,                &
     xdpdrhoe,                & 
     xxa,xxh,xxn,xxp,         & 
     xabar,xzbar,             &
     xmu_e,xmu_n,xmu_p,xmunu,& 
     keytemp,keyerr,eoskey,rfeps)

  use GR1D_module, only: clite,rho_gf,press_gf,eps_gf,GR,n1,atmo
  use atmos
  implicit none

  integer,intent(in)    :: i
  real*8, intent(inout) :: xrhoi  ! inout because of atmosphere
  real*8, intent(in)    :: xye
  real*8, intent(inout) :: xtemp,xenri,xent
  real*8, intent(out)   :: xprs,xprs_th,xcs2,xdedt
  real*8, intent(out)   :: xdpderho,xdpdrhoe,xxa,xxh,xxn,xxp
  real*8, intent(out)   :: xabar,xzbar,xmu_e,xmu_n,xmu_p,xmunu
  real*8, intent(in)    :: rfeps
  integer, intent(in)   :: keytemp
  integer, intent(in)   :: eoskey
  integer, intent(out)  :: keyerr

  real*8 :: xrho, xenr
  

  ! convert to CGS:
  xrho = xrhoi/rho_gf
  xenr = xenri/eps_gf

!  if(keyerr.eq.0) then
     if(xrhoi.le.atmo_rho_thr) then
        call atmos_eos(i,xrhoi,xprs,xenri,xcs2)
        return
     endif
!  endif

  if(eoskey.eq.1) then
     ! hybrid EOS
     call hybrid_eos(xrho,xenr,xprs,xprs_th,&
          xdpdrhoe,xdpderho,xcs2,keytemp)
     xprs = xprs*press_gf
     xprs_th = xprs_th*press_gf
     if (GR) then
        xcs2 = xcs2/(clite**2*(1.0d0+xprs/xrhoi+xenri))
     else
        xcs2 = xcs2/clite**2
     endif
     xdpderho = xdpderho*press_gf/eps_gf
     xdpdrhoe = xdpdrhoe*press_gf/rho_gf
     xent = 0.0d0
     xdedt = 0.0d0
     xxa = 0.0d0
     xxh = 0.0d0
     xxp = 0.0d0
     xxn = 0.0d0
     xabar = 0.0d0
     xzbar = 0.0d0
     xmu_e = 0.0d0
     xmu_n = 0.0d0
     xmu_p = 0.0d0
     xmunu = 0.0d0
     if(keytemp.eq.1) then
        xenri = xenr*eps_gf
     endif
     keyerr = 0
  else if(eoskey.eq.4) then
     ! Gamma-Law EOS
     call ideal_eos(xrho,xenr,xprs,xdpdrhoe,xdpderho,xcs2,keytemp)
     xprs = xprs*press_gf
     xprs_th = xprs
     if (GR) then
        xcs2 = xcs2/(clite**2*(1.0d0+xprs/xrhoi+xenri))
     else
        xcs2 = xcs2/clite**2
     endif
     xdpderho = xdpderho*press_gf/eps_gf
     xdpdrhoe = xdpdrhoe*press_gf/rho_gf
     xent = 0.0d0
     xdedt = 0.0d0
     xxa = 0.0d0
     xxh = 0.0d0
     xxp = 0.0d0
     xxn = 0.0d0
     xabar = 0.0d0
     xzbar = 0.0d0
     xmu_e = 0.0d0
     xmu_n = 0.0d0
     xmu_p = 0.0d0
     xmunu = 0.0d0
     if(keytemp.eq.1) then
        xenri = xenr*eps_gf
     endif
     keyerr = 0
  else if(eoskey.eq.2) then
     ! Poly EOS
     call poly_eos(xrho,xenr,xprs,xdpdrhoe,xdpderho,xcs2,keytemp)
     xprs = xprs*press_gf
     xprs_th = xprs
     if (GR) then
        xcs2 = xcs2/(clite**2*(1.0d0+xprs/xrhoi+xenri))
     else
        xcs2 = xcs2/clite**2
     endif
     xdpderho = xdpderho*press_gf/eps_gf
     xdpdrhoe = xdpdrhoe*press_gf/rho_gf
     xent = 0.0d0
     xdedt = 0.0d0
     xxa = 0.0d0
     xxh = 0.0d0
     xxp = 0.0d0
     xxn = 0.0d0
     xabar = 0.0d0
     xzbar = 0.0d0
     xmu_e = 0.0d0
     xmu_n = 0.0d0
     xmu_p = 0.0d0
     xmunu = 0.0d0
     if(keytemp.eq.1) then
        xenri = xenr*eps_gf
     endif
     keyerr = 0
  else if(eoskey.eq.3) then
#if HAVE_NUC_EOS
     call nuc_eos_short(xrho,xtemp,xye,xenr,xprs,xent,xcs2,xdedt,&
          xdpderho,xdpdrhoe,xmunu,keytemp,keyerr,rfeps)
     xprs = xprs*press_gf
     xprs_th = 0.0d0
     if (GR) then
        xcs2 = xcs2/(clite**2*(1.0d0+xprs/xrhoi+xenri))
     else
        xcs2 = xcs2/clite**2
     endif
     xdpderho = xdpderho*press_gf/eps_gf
     xdpdrhoe = xdpdrhoe*press_gf/rho_gf
     xxa = 0.0d0
     xxh = 0.0d0
     xxp = 0.0d0
     xxn = 0.0d0
     xabar = 0.0d0
     xzbar = 0.0d0
     xmu_e = 0.0d0
     xmu_n = 0.0d0
     xmu_p = 0.0d0
     xmunu = xmunu
     if(keytemp.eq.1.or.keytemp.eq.2) then
        xenri = xenr*eps_gf
     endif
     if(keyerr.eq.667) then
        if(i.ne.n1) then
           if(atmo(i+1).ne.0) then
              atmo(i) = 1
              call atmos_eos(i,xrhoi,xprs,xenri,xcs2)
              keyerr = 0
              stop "eh"
           endif
        endif
     endif
#else
     stop "eoskey=3 impossible, since NUC_EOS not present."
#endif
  else
     write(6,*) "eoskey ",eoskey," not implemented with eos_full"
     stop "This is bad! Fix me please!"
  endif


end subroutine eos_full

subroutine eos(i,ri,tio,y,eio,xx,keytemp,keyerr,eosflag,eoskey,rfeps)

  use GR1D_module, only: clite,rho_gf,press_gf,eps_gf,GR,n1,atmo
  use atmos
  implicit none

  integer, intent(in) :: i
  real*8, intent(in) :: y,rfeps
  real*8, intent(inout) :: ri,eio, tio
  real*8, intent(out)    :: xx

  real*8 r,e,p_th,tp
  real*8 px,sx,cs2x,gammax,dedt,ex
  integer eosflag,eoskey,keytemp,keyerr,keyerrt
  !internal
  real*8 prs,soundsqr
  real*8 dpdrho,dpde

#if HAVE_NUC_EOS
  real*8 xmunu,xent,xdedt
#endif

  xx = 0.0d0

  ! convert to CGS:
  r = ri/rho_gf
  e = eio/eps_gf

! eosflags:                                                                     
! 1 --> pressure                                                                
! 2 --> dpdrhoe                                                                 
! 3 --> dpderho                                                                 
! 4 --> eps                                                                     
! 5 --> temp                                                                    
! 6 --> cs2                                                                     
! 7 --> gamma                                                                   
! 8 --> entropy                                                                 
! 9 --> munu             

! eoskey:
! 1 --> Hybrid EOS
! 2 --> Poly EOS
! 3 --> finite-T EOS
! 4 --> Gamma-Law EOS

     if(ri.le.atmo_rho_thr) then
        call atmos_eos(i,ri,prs,eio,soundsqr)
        
        select case (eosflag)
        case(1)
           !pressure
           xx=prs
        case(2)
           stop "eh 2"

        case(3)
           stop "eh 3"

        case(4)
           xx=eio

        case(5)
           stop "ehbah"

        case(6)
           xx=soundsqr
 
        case(7)
           xx=soundsqr*ri/prs

        case(8)
           xx=xx

        case(9)
           stop "eosflag=9 not implemented for hybrid eos"

        case default
           stop "eosflag not implemented for hybrid eos"

        end select
        
        return
     endif

  if(eoskey.eq.1) then

     select case (eosflag)

        case(1)
           !pressure
           call hybrid_eos(r,e,prs,p_th,dpdrho,dpde,soundsqr,keytemp)
           xx=prs*press_gf
           tio=p_th
!           write(*,"(1P10E15.6)") t
        case(2)
           call hybrid_eos(r,e,prs,p_th,dpdrho,dpde,soundsqr,keytemp)
           xx=dpdrho*press_gf/rho_gf

        case(3)
           call hybrid_eos(r,e,prs,p_th,dpdrho,dpde,soundsqr,keytemp)
           xx=dpde*press_gf/eps_gf

        case(4)
           keytemp=1
           call hybrid_eos(r,e,prs,p_th,dpdrho,dpde,soundsqr,keytemp)
           xx=e*eps_gf
           eio = xx

        case(5)
           stop "eosflag=5 not implemented for hybrid eos"

        case(6)
           call hybrid_eos(r,e,prs,p_th,dpdrho,dpde,soundsqr,keytemp)
           if (GR) then
              xx=soundsqr/(clite**2*(1.0d0+(prs*press_gf)/ri+eio))
           else
              xx=soundsqr/clite**2
           endif

        case(7)
           call hybrid_eos(r,e,prs,p_th,dpdrho,dpde,soundsqr,keytemp)
           xx=soundsqr*r/prs

        case(8)
           stop "eosflag=8 not implemented for hybrid eos"

        case(9)
           stop "eosflag=9 not implemented for hybrid eos"

        case default
           stop "eosflag not implemented for hybrid eos"

     end select

  else if(eoskey.eq.2) then

     select case (eosflag)

        case(1)
           !pressure
           call poly_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=prs*press_gf

        case(2)
           call poly_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=dpdrho*press_gf/rho_gf

        case(3)
           call poly_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=dpde*press_gf/eps_gf

        case(4)
           keytemp=1
           call poly_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=e*eps_gf
           eio = xx

        case(5)
           stop "eosflag=5 not implemented for polytropic eos"

        case(6)
           call poly_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           if (GR) then
              xx=soundsqr/(clite**2*(1.0d0+(prs*press_gf)/ri+eio))
           else
              xx=soundsqr/clite**2
           endif

        case(7)
           stop "eosflag=7 not implemented for polytropic eos"

        case(8)
           stop "eosflag=8 not implemented for polytropic eos"

        case(9)
           stop "eosflag=9 not implemented for polytropic eos"

        case default
           stop "eosflag not implemented for polytropic eos"

     end select

  else if(eoskey.eq.4) then

     select case (eosflag)

        case(1)
           !pressure
           call ideal_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=prs*press_gf

        case(2)
           call ideal_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=dpdrho*press_gf/rho_gf


        case(3)
           call ideal_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=dpde*press_gf/eps_gf

        case(4)
           keytemp=1
           call ideal_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           xx=e*eps_gf
           eio = xx

        case(5)
           stop "eosflag=5 not implemented for ideal fluid"

        case(6)
           call ideal_eos(r,e,prs,dpdrho,dpde,soundsqr,keytemp)
           if (GR) then
              xx=soundsqr/(clite**2*(1.0d0+(prs*press_gf)/ri+eio))
           else
              xx=soundsqr/clite**2
           endif

        case(7)
           stop "eosflag=7 not implemented for ideal fluid"

        case(8)
           stop "eosflag=8 not implemented for ideal fluid"

        case(9)
           stop "eosflag=9 not implemented for ideal fluid"

        case default
           stop "eosflag not implemented for ideal fluid"

     end select

  else if(eoskey.eq.3) then
#if HAVE_NUC_EOS
     select case (eosflag)
        case(1)
           !pressure 
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           xx=prs*press_gf
           if(keytemp.eq.1.or.keytemp.eq.2) then
              eio = e*eps_gf
           endif

        case(2)
           !dpdrhoe
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           xx=dpdrho*press_gf/rho_gf
           if(keytemp.eq.1.or.keytemp.eq.2) then
              eio = e*eps_gf
           endif

        case(3)
           !dpde
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           xx=dpde*press_gf/eps_gf
           if(keytemp.eq.1.or.keytemp.eq.2) then
              eio = e*eps_gf
           endif

        case(4)
           !eps
           keytemp=1
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           xx=e*eps_gf
           eio = xx

        case(5)
           stop "eosflag=5 not implemented for eoskey = 3"

        case(6)
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           if(keytemp.eq.1.or.keytemp.eq.2) then
              eio = e*eps_gf
           endif
           if (GR) then
              xx=soundsqr/(clite**2*(1.0d0+(prs*press_gf)/ri+eio))
           else
              xx=soundsqr/clite**2
           endif

        case(7)
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           xx = soundsqr*r/prs

        case(8)
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           if(keytemp.eq.1.or.keytemp.eq.2) then
              eio = e*eps_gf
           endif
           xx = xent

        case(9)
           call nuc_eos_short(r,tio,y,e,prs,xent,soundsqr,xdedt,&
                dpde,dpdrho,xmunu,keytemp,keyerr,rfeps)
           if (keytemp.eq.1.or.keytemp.eq.2) then
              eio = e*eps_gf
           endif
           xx = xmunu

        case default
           stop "eosflag not implemented for eoskey = 3"

        end select

        if(keyerr.eq.667) then
           if(i.ne.n1) then
              if(atmo(i+1).ne.0) then
                 atmo(i) = 1
                 keyerr = 0
                 call atmos_eos(i,ri,prs,eio,soundsqr)
                 select case (eosflag)
                 case(1)
                    !pressure
                    xx=prs
                 case(2)
                    stop "eh 4"
                    
                 case(3)
                    stop "eh 5"

                 case(4)
                    xx=eio
                    
                 case(5)
                    stop "ehbah"
                    
                 case(6)
                    xx=soundsqr
                    
                 case(7)
                    xx=soundsqr*ri/prs
                    
                 case(8)
                    xx=xx
                    
                 case(9)
                    stop "eosflag=9 not implemented for hybrid eos"
                    
                 case default
                    stop "eosflag not implemented for hybrid eos"
                    
                 end select
              endif
           endif
        endif

#endif

  else
     write(6,*) "eoskey: ", eoskey
     call flush(6)
     stop "eos choice not implemented, sorry..."

  endif

end subroutine eos


!********************************************************************************************************************************************************

module hybrid_eos_module

  real*8 gammath,gamma1,gamma2,gamma3,gamma4,gamma5,gamma6,gamma7,gamma8,gamma9,gamma10
  real*8 gamma11,gamma12,gamma13,gamma14,gamma15,gamma16,gamma17,gamma18,gamma19,gamma20
  real*8 rho1,rho2,rho3,rho4,rho5,rho6,rho7,rho8,rho9,rho10
  real*8 rho11,rho12,rho13,rho14,rho15,rho16,rho17,rho18,rho19
  real*8 K1,K2,K3,K4,K5,K6,K7,K8,K9,K10
  real*8 K11,K12,K13,K14,K15,K16,K17,K18,K19,K20
  real*8 A1,A2,A3,A4,A5,A6,A7,A8,A9,A10
  real*8 A11,A12,A13,A14,A15,A16,A17,A18,A19,A20
   
end module hybrid_eos_module

subroutine hybrid_eos(rho,enr,prs,pth,dpdrho_o,dpde_o,soundsqr,keytemp)

  use hybrid_eos_module
  implicit none

! Input
  real*8 rho,enr,prs,soundsqr
  integer keytemp
! Output
  real*8 dpdrho_o,dpde_o


! Local 
!
  real*8 pco,pth,eth,dpth_drho,dpth_denr
  real*8 dpco_drho,dpco_denr
  real*8 Gx,Kx,Ax
  real*8 up,dp_drho,dpde
  
  if(keytemp.eq.1) then
  
  if(rho .lt. rho1) then
     Kx=K1
     Ax=A1
     Gx=gamma1
      
  else if(rho .gt. rho1 .and. rho .lt. rho2) then
     Kx=K2
     Ax=A2
     Gx=gamma2
     
  else if(rho .gt. rho2 .and. rho .lt. rho3) then
     Kx=K3
     Ax=A3
     Gx=gamma3
     
  else if(rho .gt. rho3 .and. rho .lt. rho4) then
     Kx=K4
     Ax=A4
     Gx=gamma4
     
  else if(rho .gt. rho4 .and. rho .lt. rho5) then
     Kx=K5
     Ax=A5
     Gx=gamma5
     
  else if(rho .gt. rho5 .and. rho .lt. rho6) then
     Kx=K6
     Ax=A6
     Gx=gamma6
     
  else if(rho .gt. rho6 .and. rho .lt. rho7) then
     Kx=K7
     Ax=A7
     Gx=gamma7
     
  else if(rho .gt. rho7 .and. rho .lt. rho8) then
     Kx=K8
     Ax=A8
     Gx=gamma8
     
  else if(rho .gt. rho8 .and. rho .lt. rho9) then
     Kx=K9
     Ax=A9
     Gx=gamma9
     
  else if(rho .gt. rho9 .and. rho .lt. rho10) then
     Kx=K10
     Ax=A10
     Gx=gamma10
     
  else if(rho .gt. rho10 .and. rho .lt. rho11) then
     Kx=K11
     Ax=A11
     Gx=gamma11
     
  else if(rho .gt. rho11 .and. rho .lt. rho12) then
     Kx=K12
     Ax=A12
     Gx=gamma12
     
  else if(rho .gt. rho12 .and. rho .lt. rho13) then
     Kx=K13
     Ax=A13
     Gx=gamma13
     
  else if(rho .gt. rho13 .and. rho .lt. rho14) then
     Kx=K14
     Ax=A14
     Gx=gamma14
     
  else if(rho .gt. rho14 .and. rho .lt. rho15) then
     Kx=K15
     Ax=A15
     Gx=gamma15
      
  else if(rho .gt. rho15 .and. rho .lt. rho16) then
     Kx=K16
     Ax=A16
     Gx=gamma16
     
  else if(rho .gt. rho16 .and. rho .lt. rho17) then
     Kx=K17
     Ax=A17
     Gx=gamma17
     
  else if(rho .gt. rho17 .and. rho .lt. rho18) then
     Kx=K18
     Ax=A18
     Gx=gamma18
      
  else if(rho .gt. rho18 .and. rho .lt. rho19) then
     Kx=K19
     Ax=A19
     Gx=gamma19
     
  else if(rho .gt. rho19) then
     Kx=K20
     Ax=A20
     Gx=gamma20
     
  endif
  
     !	energy wanted
     !prs = K1*rho**gamma1 
     !enr=prs/rho/(gamma1-1.d0)
     !soundsqr=gamma1*prs/rho
     prs = Kx*rho**Gx
     enr=Ax + prs/rho/(Gx-1.d0)
     soundsqr=Gx*prs/rho
     
  endif

  if(rho .lt. rho1) then
     Kx=K1
     Ax=A1
     Gx=gamma1
      
  else if(rho .gt. rho1 .and. rho .lt. rho2) then
     Kx=K2
     Ax=A2
     Gx=gamma2
     
  else if(rho .gt. rho2 .and. rho .lt. rho3) then
     Kx=K3
     Ax=A3
     Gx=gamma3
     
  else if(rho .gt. rho3 .and. rho .lt. rho4) then
     Kx=K4
     Ax=A4
     Gx=gamma4
     
  else if(rho .gt. rho4 .and. rho .lt. rho5) then
     Kx=K5
     Ax=A5
     Gx=gamma5
     
  else if(rho .gt. rho5 .and. rho .lt. rho6) then
     Kx=K6
     Ax=A6
     Gx=gamma6
     
  else if(rho .gt. rho6 .and. rho .lt. rho7) then
     Kx=K7
     Ax=A7
     Gx=gamma7
     
  else if(rho .gt. rho7 .and. rho .lt. rho8) then
     Kx=K8
     Ax=A8
     Gx=gamma8
     
  else if(rho .gt. rho8 .and. rho .lt. rho9) then
     Kx=K9
     Ax=A9
     Gx=gamma9
     
  else if(rho .gt. rho9 .and. rho .lt. rho10) then
     Kx=K10
     Ax=A10
     Gx=gamma10
     
  else if(rho .gt. rho10 .and. rho .lt. rho11) then
     Kx=K11
     Ax=A11
     Gx=gamma11
     
  else if(rho .gt. rho11 .and. rho .lt. rho12) then
     Kx=K12
     Ax=A12
     Gx=gamma12
     
  else if(rho .gt. rho12 .and. rho .lt. rho13) then
     Kx=K13
     Ax=A13
     Gx=gamma13
     
  else if(rho .gt. rho13 .and. rho .lt. rho14) then
     Kx=K14
     Ax=A14
     Gx=gamma14
     
  else if(rho .gt. rho14 .and. rho .lt. rho15) then
     Kx=K15
     Ax=A15
     Gx=gamma15
      
  else if(rho .gt. rho15 .and. rho .lt. rho16) then
     Kx=K16
     Ax=A16
     Gx=gamma16
     
  else if(rho .gt. rho16 .and. rho .lt. rho17) then
     Kx=K17
     Ax=A17
     Gx=gamma17
     
  else if(rho .gt. rho17 .and. rho .lt. rho18) then
     Kx=K18
     Ax=A18
     Gx=gamma18
      
  else if(rho .gt. rho18 .and. rho .lt. rho19) then
     Kx=K19
     Ax=A19
     Gx=gamma19
     
  else if(rho .gt. rho19) then
     Kx=K20
     Ax=A20
     Gx=gamma20
     
  endif

!                Thermal
!    up= (Kx*rho**(Gx)/(Gx-1.d0)) + (Ax*rho)
!    eth = enr*rho - up
!    pth = (gammath - 1.d0)*eth
!    dpth_drho=(gammath - 1.d0)*(enr - ((Kx*Gx*rho**(Gx-1.d0))/(Gx-1.d0)) - Ax)
!    dpth_denr=(gammath - 1.d0)*rho


    
!    if (pth.lt.0.0d0) then
!       pth = 0.0d0
!       dpth_drho = 0.0d0
!       dpth_denr = 0.0d0
!    endif


!                 Cold 
    pco = Kx*rho**Gx
    dpco_drho=Gx*pco/rho
    dpco_denr=0.d0

    prs=pco !+pth
    dpde=dpco_denr !+dpth_denr
    dp_drho=dpco_drho !+dpth_drho
    soundsqr= dp_drho+dpde*prs/rho**2

    dpdrho_o = dp_drho
    dpde_o = dpde

end subroutine hybrid_eos


!subroutine init_hybrid_eos

!  use hybrid_eos_module

!  implicit none

  !K2 = K1*rho1**(gamma1-gamma2)
  !K3 = K2*rho2**(gamma2-gamma3)
  !K4 = K3*rho3**(gamma3-gamma4)
  !K5 = K4*rho4**(gamma4-gamma5)
  !K6 = K5*rho5**(gamma5-gamma6)
  !K7 = K6*rho6**(gamma6-gamma7)
  !K8 = K7*rho7**(gamma7-gamma8)
  !K9 = K8*rho8**(gamma8-gamma9)
  !K10 = K9*rho9**(gamma9-gamma10)
  !K11 = K10*rho10**(gamma10-gamma11)
  !K12 = K11*rho11**(gamma11-gamma12)
  !K13 = K12*rho12**(gamma12-gamma13)
  !K14 = K13*rho13**(gamma13-gamma14)
  !K15 = K14*rho14**(gamma14-gamma15)
  !K16 = K15*rho15**(gamma15-gamma16)
  !K17 = K16*rho16**(gamma16-gamma17)
  !K18 = K17*rho17**(gamma17-gamma18)
  !K19 = K18*rho18**(gamma18-gamma19)
  !K20 = K19*rho19**(gamma19-gamma20)
  
  !A1 = 0.0d0
  !A2 = A1 + ((K1*(gamma2-gamma1)*(rho1**(gamma1-1.d0)))/((gamma1-1.d0)*(gamma2-1.d0)))
  !A3 = A2 + ((K2*(gamma3-gamma2)*(rho2**(gamma2-1.d0)))/((gamma2-1.d0)*(gamma3-1.d0)))
  !A4 = A3 + ((K3*(gamma4-gamma3)*(rho3**(gamma3-1.d0)))/((gamma3-1.d0)*(gamma4-1.d0)))
  !A5 = A4 + ((K4*(gamma5-gamma4)*(rho4**(gamma4-1.d0)))/((gamma4-1.d0)*(gamma5-1.d0)))
  !A6 = A5 + ((K5*(gamma6-gamma5)*(rho5**(gamma5-1.d0)))/((gamma5-1.d0)*(gamma6-1.d0)))
  !A7 = A6 + ((K6*(gamma7-gamma6)*(rho6**(gamma6-1.d0)))/((gamma6-1.d0)*(gamma7-1.d0)))
  !A8 = A7 + ((K7*(gamma8-gamma7)*(rho7**(gamma7-1.d0)))/((gamma7-1.d0)*(gamma8-1.d0)))
  !A9 = A8 + ((K8*(gamma9-gamma8)*(rho8**(gamma8-1.d0)))/((gamma8-1.d0)*(gamma9-1.d0)))
  !A10 = A9 + ((K9*(gamma10-gamma9)*(rho9**(gamma9-1.d0)))/((gamma9-1.d0)*(gamma10-1.d0)))
  !A11 = A10 + ((K10*(gamma11-gamma10)*(rho10**(gamma10-1.d0)))/((gamma10-1.d0)*(gamma11-1.d0)))
  !A12 = A11 + ((K11*(gamma12-gamma11)*(rho11**(gamma11-1.d0)))/((gamma11-1.d0)*(gamma12-1.d0)))
  !A13 = A12 + ((K12*(gamma13-gamma12)*(rho12**(gamma12-1.d0)))/((gamma12-1.d0)*(gamma13-1.d0)))
  !A14 = A13 + ((K13*(gamma14-gamma13)*(rho13**(gamma13-1.d0)))/((gamma13-1.d0)*(gamma14-1.d0)))
  !A15 = A14 + ((K14*(gamma15-gamma14)*(rho14**(gamma14-1.d0)))/((gamma14-1.d0)*(gamma15-1.d0)))
  !A16 = A15 + ((K15*(gamma16-gamma15)*(rho15**(gamma15-1.d0)))/((gamma15-1.d0)*(gamma16-1.d0)))
  !A17 = A16 + ((K16*(gamma17-gamma16)*(rho16**(gamma16-1.d0)))/((gamma16-1.d0)*(gamma17-1.d0)))
  !A18 = A17 + ((K17*(gamma18-gamma17)*(rho17**(gamma17-1.d0)))/((gamma17-1.d0)*(gamma18-1.d0)))
  !A19 = A18 + ((K18*(gamma19-gamma18)*(rho18**(gamma18-1.d0)))/((gamma18-1.d0)*(gamma19-1.d0)))
  !A20 = A19 + ((K19*(gamma20-gamma19)*(rho19**(gamma19-1.d0)))/((gamma19-1.d0)*(gamma20-1.d0)))
  

!end subroutine init_hybrid_eos

!********************************************************************************************************************************************************


























module poly_eos_module

  real*8 polygamma
  real*8 polyK

end module poly_eos_module

subroutine poly_eos(rho,enr,prs,dpdrho,dpde,soundsqr,keytemp)

  use poly_eos_module
  implicit none

! Input/Output
  real*8 rho,enr,prs,soundsqr
  integer keytemp
  real*8 dpdrho,dpde

! Local 
!
  prs = polyK * rho**polygamma
  soundsqr = polygamma*polyK*rho**(polygamma-1.d0)

  dpdrho = polyK * rho**(polygamma - 1) * polygamma
  dpde = 0.0d0

  if(keytemp.eq.1) then
!	energy wanted
     enr=prs/rho/(polygamma-1.d0)
     soundsqr=polygamma*prs/rho
  endif


end subroutine poly_eos

module ideal_eos_module

  real*8 idealgamma
  real*8 idealK1

end module ideal_eos_module

subroutine ideal_eos(rho,enr,prs,dpdrho,dpde,soundsqr,keytemp)

  use ideal_eos_module
  implicit none

! Input/Output
  real*8 rho,enr,prs,soundsqr
  real*8 dpdrho,dpde
  integer keytemp


  if(keytemp.eq.1) then
!	energy wanted
     prs=idealK1*rho**(idealgamma)
     enr=prs/rho/(idealgamma-1.d0)
     soundsqr=idealgamma*prs/rho

  endif
     
  prs = (idealgamma - 1.0d0) *rho*enr

  dpde = (idealgamma - 1.0d0 ) * rho
  dpdrho = (idealgamma - 1.0d0 ) * enr

  soundsqr= dpdrho+dpde*prs/rho**2


end subroutine ideal_eos

subroutine atmos_eos(i,xrho,xprs,xenr,xcs2)

  use atmos
  use GR1D_module, only: rho_gf,press_gf, &
       v1,v,W,atmo
  implicit none

  integer, intent(in) :: i
  real*8 :: xrho,xprs, xenr, xcs2
  real*8,parameter :: idealK1 =  1.2435d15 * (0.5d0**(4.d0/3.d0))
  real*8,parameter :: idealgamma = 1.66666666666d0

  xrho = atmo_rho
  xprs=idealK1*((atmo_rho/rho_gf)**(idealgamma))*press_gf
  xenr=xprs/atmo_rho/(idealgamma-1.d0)
  xcs2=idealgamma*xprs/atmo_rho
  v(i) = 0.0d0
  v1(i) = 0.0d0
  W(i) = 1.0d0
  atmo(i) = 1

end subroutine atmos_eos
