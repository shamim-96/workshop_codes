F90=gfortran
F90FLAGS= -g -O3 -fopenmp 
LDFLAGS= -g -O3 -fopenmp 
MODINC="-I ./"

HDF5INCS=-I/usr/include/hdf5/serial
HDF5INCS=-I/usr/include/hdf5/serial
HDF5LIBS=-L/usr/lib/x86_64-linux-gnu/hdf5/serial /usr/lib/x86_64-linux-gnu/hdf5/serial/libhdf5hl_fortran.a /usr/lib/x86_64-linux-gnu/hdf5/serial/libhdf5_hl.a /usr/lib/x86_64-linux-gnu/hdf5/serial/libhdf5_fortran.a /usr/lib/x86_64-linux-gnu/hdf5/serial/libhdf5.a -Wl,-Bsymbolic-functions -Wl,-z,relro -lpthread -lsz -lz -ldl -lm -Wl,-rpath -Wl,/usr/lib/x86_64-linux-gnu/hdf5/serial

LAPACKLIBS=-L$/usr/lib/x86_64-linux-gnu/lapack -llapack -lblas

HAVE_NUC_EOS=1
HAVE_RESTART=1
HAVE_LEAK_ROS=0
HAVE_LAPACK=1
