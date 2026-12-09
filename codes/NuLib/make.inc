F90      = gfortran
F90FLAGS = -g -O3 -fopenmp
LDFLAGS  = -g -O3 -fopenmp
MODINC   = "-I ./"

MULTIARCH = $(shell gcc -print-multiarch 2>/dev/null)
ifeq ($(strip $(MULTIARCH)),)
  MULTIARCH = $(shell uname -m)-linux-gnu
endif

HDF5DIR = /usr/lib/$(MULTIARCH)/hdf5/serial
HDF5INCS = -I/usr/include/hdf5/serial
HDF5LIBS = -L$(HDF5DIR) $(HDF5DIR)/libhdf5hl_fortran.a $(HDF5DIR)/libhdf5_hl.a $(HDF5DIR)/libhdf5_fortran.a $(HDF5DIR)/libhdf5.a -Wl,-Bsymbolic-functions -Wl,-z,relro -lpthread -lsz -lz -ldl -lm -Wl,-rpath -Wl,$(HDF5DIR)

LAPACKLIBS = -L/usr/lib/$(MULTIARCH)/lapack -llapack -lblas

HAVE_NUC_EOS  = 1
HAVE_RESTART  = 1
HAVE_LEAK_ROS = 0
HAVE_LAPACK   = 1
