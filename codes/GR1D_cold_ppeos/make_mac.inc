F90=gfortran
F90FLAGS= -g -O3 -fopenmp
LDFLAGS= -g -O3 -fopenmp
MODINC="-I ./"

HDF5ARCH = $(shell gcc -print-multiarch)
HDF5INCS = -I/usr/include/hdf5/serial
HDF5LIBS = -L/usr/lib/$(HDF5ARCH)/hdf5/serial -lhdf5hl_fortran -lhdf5_hl -lhdf5_fortran -lhdf5 -lz -lsz

LAPACKLIBS=-L$/usr/lib/x86_64-linux-gnu/lapack -llapack -lblas

HAVE_NUC_EOS=1
HAVE_RESTART=1
HAVE_LEAK_ROS=0
HAVE_LAPACK=1
