########################################################################
# Workshop environment
#   GR1D (og / cowling / cold_ppeos), NuLib   -- Fortran
#   FOORT                                     -- C++ / CMake
#   SpinningBlackHoles.jl, SpinningGalacticBlackHoles  -- Julia
#
# Python stack: numpy, scipy, matplotlib (with LaTeX), pandas,
# scikit-image, numba, h5py, jupyterlab + notebook.
# Editors: vim, nano. Session multiplexer: tmux.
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
#
# Jupyter needs no flags; open the printed token URL on your own machine:
#   jupyter notebook        (or: jupyter lab)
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
      git wget curl vim nano less tmux \
      libhdf5-dev hdf5-tools \
      libaec-dev zlib1g-dev \
      liblapack-dev libblas-dev \
      python3 python3-venv \
    && rm -rf /var/lib/apt/lists/*

# ---------------------------------------------------------------------
# LaTeX, for matplotlib's rcParams['text.usetex'] = True
#
#   texlive-latex-*       the LaTeX distribution matplotlib shells out to
#   texlive-fonts-extra   provides newtx (a Times clone) for serif text
#   dvipng, ghostscript   matplotlib converts LaTeX output with these
#   cm-super              Type1 fonts; without it, usetex output is
#                         bitmapped and looks poor in vector formats
#   fonts-urw-base35      Nimbus Roman, metric-compatible with Times
#   fonts-liberation      Liberation Serif, metric-compatible with
#                         Times New Roman (for non-usetex plots)
#
# This adds roughly 1.5 GB to the image. Drop texlive-latex-extra and
# texlive-fonts-extra if you need it smaller and can live without the
# less common packages.
# ---------------------------------------------------------------------
RUN apt-get update && apt-get install -y --no-install-recommends \
      texlive-latex-base texlive-latex-recommended texlive-latex-extra \
      texlive-fonts-recommended texlive-fonts-extra \
      dvipng ghostscript cm-super \
      fonts-urw-base35 fonts-liberation \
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

# Note two name mismatches: the package is `scikit-image` but imports as
# `skimage`, and `pillow` imports as `PIL` (it arrives via matplotlib).
RUN pip install --no-cache-dir \
      numpy scipy matplotlib pandas \
      scikit-image \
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

# IJulia: the Julia kernel for Jupyter, so .ipynb files can run Julia.
#
# JUPYTER must point at the venv's jupyter BEFORE IJulia is installed.
# Left unset, IJulia installs a private Jupyter through Conda.jl and
# registers the kernel there, where our Jupyter never looks -- the
# notebook then opens with no kernel available.
ENV JUPYTER=/opt/venv/bin/jupyter
RUN julia -e 'using Pkg; Pkg.add("IJulia"); using IJulia' \
 && jupyter kernelspec list

# ---------------------------------------------------------------------
# Jupyter configuration.
#
# Written into the image so that a bare `jupyter notebook` or
# `jupyter lab` works as expected, with no flags to remember:
#   ip = 0.0.0.0     listen on all interfaces, so -p 8888 can reach it
#                    (the default, 127.0.0.1, is the CONTAINER's
#                    loopback and is unreachable from the host)
#   allow_root       the container runs as root; Jupyter otherwise
#                    refuses to start
#   open_browser     there is no browser in here
#   root_dir         start the file tree at the mounted /data
# ---------------------------------------------------------------------
RUN mkdir -p /root/.jupyter && printf '%s\n' \
      "c.ServerApp.ip = '0.0.0.0'" \
      "c.ServerApp.port = 8888" \
      "c.ServerApp.allow_root = True" \
      "c.ServerApp.open_browser = False" \
      "c.ServerApp.root_dir = '/data'" \
      > /root/.jupyter/jupyter_server_config.py

# Workshop helpers, loaded into every IPython/Jupyter session:
#   %%writefile_fmt   — %%writefile with {variable} substitution
#   run_tail()        — run a command showing only the last N lines
COPY build/ipython_startup.py /root/.ipython/profile_default/startup/00-workshop.py

# Short aliases, kept for convenience; equivalent to the bare commands.
RUN printf '#!/bin/bash\nexec jupyter notebook "$@"\n' \
      > /usr/local/bin/start-notebook && chmod +x /usr/local/bin/start-notebook \
 && printf '#!/bin/bash\nexec jupyter lab "$@"\n' \
      > /usr/local/bin/start-lab && chmod +x /usr/local/bin/start-lab

WORKDIR /data
EXPOSE 8888

CMD ["/bin/bash"]
