########################################################################
# Workshop environment
#   GR1D (og / cowling / cold_ppeos), NuLib   -- Fortran
#   FOORT                                     -- C++ / CMake
#   SpinningBlackHoles.jl, SpinningGalacticBlackHoles  -- Julia
#
# This image provides the toolchains only. The codes are NOT compiled
# here: participants build them during the session.
#
# BUILD FROM THE REPOSITORY ROOT, not from build/:
#
#   docker build -t workshop:dev -f build/Dockerfile .
#
# RUN (also from the repository root), mounting both codes/ and data/
# so that compiled executables and edits persist on your own disk:
#
#   Linux / macOS / WSL
#     docker run -it --name workshop \
#       -v "$PWD/codes":/codes -v "$PWD/data":/data \
#       -p 8888:8888 workshop:dev
#
#   PowerShell (one line)
#     docker run -it --name workshop -v "${PWD}/codes:/codes" -v "${PWD}/data:/data" -p 8888:8888 workshop:dev
#
# Then, inside:
#   make -C /codes/NuLib
#   make -C /codes/GR1D_og
#   cd /codes/FOORT && cmake -S . -B build && cmake --build build
#
# Run simulations from /data so output lands on the host:
#   cd /data/run01 && /codes/GR1D_og/GR1D
########################################################################

FROM julia:1.11 AS julia

FROM ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive

# ---------------------------------------------------------------------
# Toolchains
#   gfortran              GR1D, NuLib
#   g++, cmake            FOORT
#   libhdf5-dev           HDF5 C + Fortran, including the static .a
#                         archives the make.inc files link against
#   libaec-dev            provides libsz, required by -lsz in make.inc
#   liblapack/libblas     GR1D
# ---------------------------------------------------------------------
RUN apt-get update && apt-get install -y \
      gfortran g++ make cmake pkg-config \
      git wget curl nano less tmux \
      libhdf5-dev hdf5-tools \
      libaec-dev zlib1g-dev \
      liblapack-dev libblas-dev \
      python3 python3-venv \
    && rm -rf /var/lib/apt/lists/*

# The make.inc files hardcode /usr/lib/x86_64-linux-gnu/hdf5/serial.
# On arm64 (Apple Silicon) that path is /usr/lib/aarch64-linux-gnu/...
# Confirm inside the container with:
#   dpkg -L libhdf5-dev | grep /lib/
ENV HDF5_INC=/usr/include/hdf5/serial \
    HDF5_LIB=/usr/lib/x86_64-linux-gnu/hdf5/serial

# ---------------------------------------------------------------------
# Python analysis stack, in an isolated venv. Putting its bin on PATH
# means python/pip/jupyter resolve to it without `activate`, which does
# not work well in a Dockerfile.
# ---------------------------------------------------------------------
RUN python3 -m venv /opt/venv
ENV PATH=/opt/venv/bin:$PATH

RUN pip install --no-cache-dir \
      numpy scipy matplotlib \
      numba h5py \
      jupyterlab notebook ipywidgets

# ---------------------------------------------------------------------
# Julia, with the packages the two Julia codes need, precompiled so
# nobody waits on first use. The codes themselves are not installed
# here: they arrive through the /codes mount and are run with
#   julia --project=/codes/SpinningBlackHoles.jl
# or by including the scripts directly.
# ---------------------------------------------------------------------
COPY --from=julia /usr/local/julia /usr/local/julia
ENV PATH=/usr/local/julia/bin:$PATH

RUN julia -e 'using Pkg; \
      Pkg.add(["ClassicalOrthogonalPolynomials", "Cubature", \
               "DelimitedFiles", "Distributions", "NLsolve", "Roots", \
               "ChangePrecision", "DoubleFloats"]); \
      Pkg.precompile()'

# ---------------------------------------------------------------------
# Jupyter launchers
# ---------------------------------------------------------------------
RUN printf '#!/bin/bash\nexec jupyter notebook --ip=0.0.0.0 --port=8888 --allow-root --no-browser --notebook-dir=/data "$@"\n' \
      > /usr/local/bin/start-notebook && chmod +x /usr/local/bin/start-notebook \
 && printf '#!/bin/bash\nexec jupyter lab --ip=0.0.0.0 --port=8888 --allow-root --no-browser --notebook-dir=/data "$@"\n' \
      > /usr/local/bin/start-lab && chmod +x /usr/local/bin/start-lab

WORKDIR /data
EXPOSE 8888

CMD ["/bin/bash"]
