########################################################################
# Workshop environment: GR1D, NuLib, FOORT, SpinningBlackHoles.jl
#
# The codes in code/ are copied into the image and compiled at build
# time. Only data/ is mounted at run time, so simulation output and
# tables live on the host and survive `docker rm`.
#
# BUILD FROM THE REPOSITORY ROOT, not from build/:
#
#   docker build -t gr1d:dev -f build/Dockerfile .
#
# RUN (also from the repository root):
#
#   Linux / macOS / WSL
#     docker run -it --name gr1d -v "$PWD/data":/data -p 8888:8888 gr1d:dev
#
#   PowerShell
#     docker run -it --name gr1d -v "${PWD}/data:/data" -p 8888:8888 gr1d:dev
#
# Compiled executables are on PATH. Work in /data:
#   cd /data/myrun && GR1D
########################################################################

# Julia from the official image: no version string to chase, and it
# resolves correctly on both amd64 and arm64.
FROM julia:1.11 AS julia

FROM ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive

# ---------------------------------------------------------------------
# Toolchains
#   gfortran            GR1D, NuLib
#   g++, cmake          FOORT
#   libhdf5-dev         GR1D, NuLib (Fortran bindings included)
#   liblapack/libblas   GR1D
# ---------------------------------------------------------------------
RUN apt-get update && apt-get install -y \
      gfortran g++ make cmake pkg-config \
      git wget curl nano less tmux \
      libhdf5-dev hdf5-tools \
      liblapack-dev libblas-dev \
      python3 python3-venv \
    && rm -rf /var/lib/apt/lists/*

# HDF5 paths for make.inc. On arm64 the library path is
# /usr/lib/aarch64-linux-gnu/hdf5/serial instead; confirm with
#   dpkg -L libhdf5-dev | grep /lib/
ENV HDF5_INC=/usr/include/hdf5/serial \
    HDF5_LIB=/usr/lib/x86_64-linux-gnu/hdf5/serial

# ---------------------------------------------------------------------
# Julia + SpinningBlackHoles.jl, precompiled so nobody waits on first use
# ---------------------------------------------------------------------
COPY --from=julia /usr/local/julia /usr/local/julia
ENV PATH=/usr/local/julia/bin:$PATH

RUN julia -e 'using Pkg; \
      Pkg.add(url="https://github.com/pgsfernandes/SpinningBlackHoles.jl"); \
      Pkg.precompile()'

# ---------------------------------------------------------------------
# Python analysis stack in an isolated venv. Putting its bin on PATH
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
# Workshop codes: copied in and compiled.
# This layer rebuilds whenever anything under code/ changes, so it sits
# after the slow toolchain layers to keep the cache useful.
# ---------------------------------------------------------------------
COPY code /opt/code

RUN cd /opt/code/NuLib/src && make
RUN cd /opt/code/GR1D/src  && make
RUN cd /opt/code/FOORT     && mkdir -p build && cd build && cmake .. && make

# Executables on PATH so they can be run from any directory under /data
ENV PATH=/opt/code/GR1D/src:/opt/code/FOORT/bin:$PATH

# ---------------------------------------------------------------------
# Convenience launchers
# ---------------------------------------------------------------------
RUN printf '#!/bin/bash\nexec jupyter notebook --ip=0.0.0.0 --port=8888 --allow-root --no-browser --notebook-dir=/data "$@"\n' \
      > /usr/local/bin/start-notebook && chmod +x /usr/local/bin/start-notebook \
 && printf '#!/bin/bash\nexec jupyter lab --ip=0.0.0.0 --port=8888 --allow-root --no-browser --notebook-dir=/data "$@"\n' \
      > /usr/local/bin/start-lab && chmod +x /usr/local/bin/start-lab

WORKDIR /data
EXPOSE 8888

CMD ["/bin/bash"]
