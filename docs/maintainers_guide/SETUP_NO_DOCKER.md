# Installing without Docker

This is a fallback. Use it only if Docker will not work on your machine.

Docker exists for this workshop so that everyone runs the same software. Installing
natively means your machine differs from everyone else's, and if something breaks
during the session it will take longer to diagnose. Before you go down this road,
try these in order:

1. **Re-run `docker build`.** Most failures are network timeouts, and the build
   resumes from where it stopped. Running it three or four times is normal on a
   slow connection and costs nothing but waiting.
2. **Ask for the prebuilt image.** Write to the address at the end of this page and
   you will be sent a single file to load. It skips the build entirely. Say whether
   your machine is Intel/AMD or ARM — `uname -m` tells you.
3. **Only then, this page.**

If you are on **macOS**, read the macOS section before starting. The native build
there is genuinely difficult and the prebuilt image is almost certainly the better
answer for you.

---

# What you are installing

| Piece | Why |
|---|---|
| gfortran, g++, make, cmake | compilers and build tools |
| HDF5 with Fortran bindings | GR1D reads and writes HDF5 |
| LAPACK and BLAS | GR1D linear algebra |
| libaec / szip | HDF5 compression (`-lsz`) |
| Python 3 with a virtual environment | notebooks and analysis |
| LaTeX (optional) | only for `text.usetex = True` in plots |

Budget about 4 GB without LaTeX, 8 GB with it.

---

# Ubuntu and Debian

## 1. System packages

```bash
sudo apt-get update
sudo apt-get install -y \
    gfortran g++ make cmake pkg-config git \
    libhdf5-dev hdf5-tools libaec-dev zlib1g-dev \
    liblapack-dev libblas-dev \
    python3 python3-venv python3-dev \
    vim
```

If `apt-get update` fails with **Hash Sum mismatch**, your connection is dropping
packets mid-download. Run this once and try again:

```bash
printf '%s\n' 'Acquire::http::Pipeline-Depth "0";' \
              'Acquire::http::No-Cache "true";' \
              'Acquire::Retries "3";' | \
  sudo tee /etc/apt/apt.conf.d/99-no-pipeline
```

## 2. Check where HDF5 landed

```bash
gcc -print-multiarch
ls /usr/lib/$(gcc -print-multiarch)/hdf5/serial/
ls /usr/include/hdf5/serial/hdf5.h
```

You should see `libhdf5.a`, `libhdf5_fortran.a`, `libhdf5_hl.a` and
`libhdf5hl_fortran.a`, plus the header. The `make.inc` files in the repository
already work out the architecture themselves, so nothing needs editing.

Go to **Python environment** below.

---

# Fedora and RHEL

## 1. System packages

```bash
sudo dnf install -y \
    gcc-gfortran gcc-c++ make cmake pkgconf git \
    hdf5-devel lapack-devel blas-devel libaec-devel zlib-devel \
    python3 python3-devel \
    vim
```

## 2. Find where HDF5 landed

Fedora does not use the Debian `hdf5/serial` layout, so you **will** need to edit
`make.inc`. Find the real paths first:

```bash
find /usr -name "libhdf5_fortran*" 2>/dev/null
find /usr -name "hdf5.mod" 2>/dev/null
```

Then in each of `codes/GR1D_og/make.inc`, `codes/GR1D_cowling/make.inc`,
`codes/GR1D_cold_ppeos/make.inc` and `codes/NuLib/make.inc`, replace the HDF5
block with the directories you just found. For a typical Fedora install:

```make
HDF5DIR  = /usr/lib64
HDF5INCS = -I/usr/include -I/usr/lib64/gfortran/modules

HDF5LIBS = -L$(HDF5DIR) -lhdf5hl_fortran -lhdf5_hl -lhdf5_fortran -lhdf5 \
           -lpthread -lsz -lz -ldl -lm \
           -Wl,-rpath -Wl,$(HDF5DIR)

LAPACKLIBS = -llapack -lblas
```

Use the directory containing `hdf5.mod` for the second `-I`, whatever `find`
reported. Note this links HDF5 **shared** rather than static, which is fine.

Go to **Python environment** below.

---

# Windows

Do not try to build GR1D natively on Windows. Install WSL2 and follow the
**Ubuntu and Debian** section inside it — the codes are Unix software and
everything above works unchanged there.

## 1. Install WSL2

In PowerShell, **as Administrator**:

```powershell
wsl --install -d Ubuntu-24.04
```

Reboot when asked. After the reboot a terminal opens and asks you to choose a
username and password for Linux. These are separate from your Windows login.
The password does not show as you type it — that is normal.

## 2. Work inside Linux, not Windows

Open **Ubuntu** from the Start menu. Everything from here on happens in that
window.

Keep your files in the Linux home directory, **not** under `/mnt/c/`. Files on
the Windows side are reached through a translation layer and compiling there is
several times slower.

```bash
cd ~
git clone --depth 1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
```

Now follow **Ubuntu and Debian** above, then continue below.

---

# macOS

**Read this before starting.** GR1D's `make.inc` passes `-Wl,-Bsymbolic-functions`,
`-Wl,-z,relro` and `-ldl`. None of these exist in Apple's linker, so the file will
not work as written. OpenMP also needs separate handling, because Apple's compiler
does not ship with it.

This path is the least tested of the four. If it fights you, stop and ask for the
prebuilt image instead — that is not a defeat, it is the sensible choice.

## 1. Homebrew packages

```bash
brew install gcc cmake hdf5 lapack libaec libomp
```

`brew install gcc` is what provides `gfortran`. Do not use Apple's `clang` for the
Fortran code.

## 2. Find the Homebrew prefix

Apple Silicon and Intel put it in different places:

```bash
brew --prefix          # /opt/homebrew on Apple Silicon, /usr/local on Intel
brew --prefix hdf5
```

## 3. Check HDF5 has Fortran bindings

```bash
ls $(brew --prefix hdf5)/lib | grep fortran
```

If nothing is listed, the Fortran bindings are not there and GR1D cannot be built
against this HDF5. At that point, use the prebuilt image.

## 4. A macOS `make.inc`

Replace the HDF5 and LAPACK block in each `make.inc` with this, substituting the
prefix from step 2:

```make
HDF5DIR  = /opt/homebrew/opt/hdf5
HDF5INCS = -I$(HDF5DIR)/include

HDF5LIBS = -L$(HDF5DIR)/lib -lhdf5hl_fortran -lhdf5_hl -lhdf5_fortran -lhdf5 \
           -lz -lsz -lm

LAPACKLIBS = -framework Accelerate
```

The GNU-only linker flags and `-ldl` are gone. `-framework Accelerate` is Apple's
own BLAS and LAPACK, which is faster than the Homebrew build anyway.

---

# Python environment

The same on every platform. Do this from the repository root.

```bash
python3 -m venv ~/workshop-venv
source ~/workshop-venv/bin/activate
```

You must run that `source` line **in every new terminal** before using Python or
Jupyter. Your prompt shows `(workshop-venv)` when it is active.

Install one package at a time rather than all at once. If your connection drops,
you only lose the one that was in flight:

```bash
pip install --upgrade pip
pip install numpy
pip install scipy
pip install numba
pip install h5py
pip install matplotlib
pip install pandas
pip install scikit-image
pip install jupyterlab
pip install notebook
pip install ipywidgets
```

On a slow connection, set these first so pip waits longer before giving up:

```bash
export PIP_DEFAULT_TIMEOUT=300
export PIP_RETRIES=10
```

Check it worked:

```bash
python -c "import numpy, scipy, h5py, matplotlib, pandas, skimage, numba; print('ok')"
```

Note that `scikit-image` is imported as `skimage`.

---

# LaTeX for plots (optional)

Only needed if a notebook sets `rcParams['text.usetex'] = True`. It is a large
install, so skip it unless you want it.

```bash
# Ubuntu / Debian / WSL2
sudo apt-get install -y texlive-latex-base texlive-latex-recommended \
    texlive-fonts-recommended texlive-latex-extra texlive-fonts-extra \
    dvipng ghostscript cm-super fonts-urw-base35 fonts-liberation

# Fedora
sudo dnf install -y texlive-scheme-medium texlive-cm-super dvipng ghostscript

# macOS
brew install --cask mactex-no-gui
```

**If you skip LaTeX**, change the top of any notebook that uses it to:

```python
rcParams['text.usetex'] = False
rcParams['mathtext.fontset'] = 'stix'
rcParams['font.family'] = 'STIXGeneral'
```

Mathematical labels still render — matplotlib draws them itself. They look very
slightly different from the LaTeX output and that is all.

---

# Building the codes

## GR1D

From the repository root, for each variant you need:

```bash
cd codes/GR1D_cold_ppeos
make clean
make
```

Repeat for `GR1D_og` and `GR1D_cowling`. Each produces a `GR1D` executable in its
own directory.

If you see `cannot find -lhdf5...` or `cannot find libhdf5*.a`, the paths in that
directory's `make.inc` do not match your system. Go back to your distribution's
section above and check them with `find`.

## FOORT

```bash
cd codes/FOORT
cmake -B build -DFOORT_BUILD_TESTS=OFF
cmake --build build -j$(nproc)
```

**The `-DFOORT_BUILD_TESTS=OFF` matters.** With tests enabled, CMake downloads
GoogleTest from GitHub while configuring, and on a slow or filtered connection
that is where it will stop. You do not need the test suite for the workshop.

On macOS use `-j$(sysctl -n hw.ncpu)` instead of `-j$(nproc)`.

---

# Running Jupyter

```bash
source ~/workshop-venv/bin/activate
cd ~/workshop_codes/data
jupyter notebook
```

A browser opens by itself. If it does not, copy the link printed in the terminal —
the one containing `token=` — and paste it into your browser.

That token is unique to your session. Do not copy a token from this page or from
anyone else's screen; it will not work.

To stop the server, press `Ctrl-C` twice in the terminal.

---

# How this differs from the container

Worth knowing, so you are not surprised during the session.

- **Paths.** The container has `/codes` and `/data` at the root. Here they are
  wherever you cloned the repository. If a notebook cell has an absolute path
  starting `/codes` or `/data`, change it to your own.
- **Library versions.** Your distribution's HDF5, LAPACK and Python are not the
  same versions as the container's. Results should agree; the last decimal place
  might not.
- **The virtual environment.** The container activates Python automatically. Here
  you must `source ~/workshop-venv/bin/activate` in every new terminal.
- **`nproc` and core counts.** Nothing is capped here, so builds and OpenMP runs
  will use every core your machine has.

---

# If you get stuck

Do not spend the session debugging an install. Write to
[`shamim.haque@iiap.res.in`](mailto:shamim.haque@iiap.res.in) with the subject
line **Workshop setup — no Docker**, and include:

- your operating system and version (`uname -a`, or `sw_vers` on macOS)
- your architecture (`uname -m`)
- the **complete** terminal output of the command that failed, not a screenshot
  of the last line

The prebuilt image remains available and will get you running faster than any
amount of debugging. Ask for it.
