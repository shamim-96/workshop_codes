# Maintainer's guide

How the workshop container is put together, how to change it, and what went
wrong while building it.

This is the **instructor-facing** document. Participants get `SETUP.md`, which
covers installing Docker and running the container. This one covers everything
behind that: why the Dockerfile looks as it does, how to modify it, and the
failures worth knowing about before someone hits them in front of you.

---

# How the pieces fit together

## Repository layout

```
workshop_codes/
├── build/
│   └── Dockerfile          the environment definition
├── codes/                  mounted as /codes
│   ├── GR1D_og/            Fortran   + src/make.inc
│   ├── GR1D_cowling/       Fortran   + src/make.inc
│   ├── GR1D_cold_ppeos/    Fortran   + src/make.inc
│   ├── NuLib/              Fortran   + src/make.inc
│   ├── FOORT/              C++ / CMake
│   ├── SpinningBlackHoles.jl/        Julia package
│   └── SpinningGalacticBlackHoles/   Julia scripts
├── data/                   mounted as /data
│   ├── GR1D_data/
│   ├── FOORT_data/
│   └── SBH_data/
├── SETUP.md                participant instructions
├── LICENSE.txt
└── NOTICE.txt
```

## The three objects, and why people confuse them

| | Made by | Named | Lives |
|---|---|---|---|
| **Image** | `docker build` | `workshop:dev` | Docker's storage |
| **Container** | `docker run` | `workshop` | Docker's storage |
| **Build cache** | `docker build` | — | Docker's storage |

The image is the compiled result of the Dockerfile. The container is one live
instance of it. One image can spawn many containers; a container never
upgrades itself when the image changes.

Almost every confusion in this project traced back to that last point.

## Both `codes/` and `data/` are mounted

```bash
docker run -it --name workshop \
  -v "$PWD/codes":/codes \
  -v "$PWD/data":/data \
  -p 8888:8888 workshop:dev
```

A bind mount is a window onto a host folder, not a copy. The same files seen
from two places.

**Why `codes/` is mounted rather than copied in.** Participants compile during
the session. With `COPY codes /opt/codes`, every `docker rm` would throw away
their build and their edits. Mounted, the executables land in their own git
clone, `git diff` works, and `git pull` brings fixes mid-workshop.

The cost is that nothing is pre-compiled, so the session opens with a build
step. That was a deliberate choice: compiling is part of what is being taught,
and a build failure in front of you is more useful than a build failure at home.

**If you ever want pre-compiled binaries instead**, copy the code in and build
at image time:

```dockerfile
COPY codes /opt/codes
RUN make -C /opt/codes/NuLib
RUN make -C /opt/codes/GR1D_og
```

but then a `make.inc` error fails the *build*, and nobody gets an image at all.

---

# Building and rebuilding

## Build from the repository root

```bash
docker build -t workshop:dev -f build/Dockerfile .
```

| Part | Meaning |
|---|---|
| `-t workshop:dev` | tag (name) for the resulting image |
| `-f build/Dockerfile` | where the Dockerfile is |
| `.` | the **build context** — the folder Docker may read from |

`COPY` cannot reach outside the build context, so a Dockerfile in `build/`
cannot `COPY ../codes`. Building from the root with `-f` is what makes
`COPY codes ...` possible, should you ever add it.

Run it from inside `build/` and you get:

```
ERROR: failed to build: resolve : lstat build: no such file or directory
```

## The edit cycle

`docker run` never reads the Dockerfile — it only knows images. So:

```bash
# 1. edit build/Dockerfile
# 2. rebuild the image
docker build -t workshop:dev -f build/Dockerfile .
# 3. replace the container
docker rm -f workshop
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
```

Step 3 is needed because the old container still runs the old image and holds
the name. `docker start` after a rebuild silently gives you the **old**
environment — a confusing way to lose an hour.

Nothing under `codes/` or `data/` is affected, which is what makes
`docker rm -f` a routine operation rather than a risk.

## Layer caching

Each instruction is a layer. Change one, and it plus everything after it
rebuilds; everything before comes from cache.

So **slow, stable things go first**:

```
apt (toolchains)        ← rarely changes
LaTeX                   ← rarely changes
python venv + pip       ← occasionally
Julia + packages        ← occasionally
Jupyter config          ← often
```

Adding a pip package rebuilds from the pip layer down: a minute or two. Adding
an apt package rebuilds nearly everything: twenty minutes. Order accordingly.

**Cache can also work against you.** A `git clone` in a Dockerfile is cached,
so upstream changes are not picked up on a rebuild. Force it with:

```bash
docker build --no-cache -t workshop:dev -f build/Dockerfile .
```

## Adding a package

While experimenting, install it live — you are root inside, no `sudo`:

```bash
apt-get update && apt-get install -y <package>
pip install <package>
```

That works immediately and dies with `docker rm`. Once it works, add it to the
Dockerfile so it is permanent and everyone else gets it.

**Watch the name mismatches.** You install `scikit-image` and import `skimage`;
`pyyaml` imports as `yaml`; `pillow` imports as `PIL`.

---

# What is in the image, and why

## Fortran and C++ toolchains

```dockerfile
gfortran g++ make cmake pkg-config
libhdf5-dev hdf5-tools
libaec-dev zlib1g-dev
liblapack-dev libblas-dev
```

`libaec-dev` is **not optional**. The `make.inc` files link HDF5's static
archives and end with `-lsz`, which is szip, which Ubuntu provides through
libaec. Without it the GR1D and NuLib builds die at link time with
`cannot find -lsz`, which looks like an HDF5 problem and is not.

**HDF5 paths**, as hardcoded in `make.inc`:

```
includes:   /usr/include/hdf5/serial
libraries:  /usr/lib/x86_64-linux-gnu/hdf5/serial
```

On arm64 the library path is `/usr/lib/aarch64-linux-gnu/hdf5/serial`. Confirm
with:

```bash
dpkg -L libhdf5-dev | grep /lib/
```

## LaTeX

Needed only for `rcParams['text.usetex'] = True`. Adds about 1.5 GB.

```dockerfile
texlive-latex-base texlive-latex-recommended texlive-latex-extra
texlive-fonts-recommended texlive-fonts-extra
dvipng ghostscript cm-super
fonts-urw-base35 fonts-liberation
```

`cm-super` matters: without it `usetex` output is bitmapped and looks poor in
PDFs. `texlive-fonts-extra` provides `newtx`, a Times clone.

**Times New Roman is not available on Linux** — it is a Microsoft font and is
not redistributable. With `usetex=True`, matplotlib hands text to LaTeX, so
`font.family = "Times New Roman"` is meaningless there anyway. The working
recipe:

```python
rcParams['text.usetex'] = True
rcParams['font.family'] = 'serif'
rcParams['text.latex.preamble'] = r'\usepackage{newtxtext,newtxmath}'
```

`newtx` handles both text and maths, so equations match labels.

Without `usetex`, `Nimbus Roman` and `Liberation Serif` are both in the image
and are metric-compatible with Times New Roman.

## Python

```dockerfile
RUN python3 -m venv /opt/venv
ENV PATH=/opt/venv/bin:$PATH
RUN pip install --no-cache-dir \
      numpy scipy matplotlib pandas scikit-image \
      numba h5py jupyterlab notebook ipywidgets
```

A venv with its `bin` on `PATH` means `python`, `pip` and `jupyter` resolve to
it without `conda activate`, which does not work well in a Dockerfile. It also
sidesteps Ubuntu's "externally managed environment" refusal.

**Why not conda.** An earlier version used Miniforge and ran
`conda install python=3.11` into the *base* environment, to satisfy `kuibit`,
which supported only Python 3.8–3.11. That is a downgrade of the interpreter
conda itself runs on, and it hung indefinitely at "Executing transaction".
Once `kuibit` was dropped from the requirements the constraint vanished, and
system Python 3.12 in a venv does everything needed in a fraction of the time.

If a Python-version constraint ever returns, create a **new** conda
environment rather than modifying base, and use `mamba` rather than `conda`
for the solve.

## Julia

```dockerfile
FROM julia:1.11 AS julia
...
COPY --from=julia /usr/local/julia /usr/local/julia
ENV PATH=/usr/local/julia/bin:$PATH

RUN julia -e 'using Pkg; Pkg.add([...]); Pkg.precompile()'

ENV JUPYTER=/opt/venv/bin/jupyter
RUN julia -e 'using Pkg; Pkg.add("IJulia"); using IJulia' \
 && jupyter kernelspec list
```

Taking Julia from the official image as a build stage avoids chasing a version
string in a download URL, and resolves correctly on both amd64 and arm64.

Packages installed: `ClassicalOrthogonalPolynomials`, `Cubature`,
`DelimitedFiles`, `Distributions`, `NLsolve`, `Roots`, `ChangePrecision`,
`DoubleFloats`. Precompiling at build time matters — Julia's first-use
compilation is slow, and twenty students triggering it at once is a lost
session.

**`ENV JUPYTER=` before IJulia is load-bearing.** Unset, IJulia installs its
own private Jupyter through Conda.jl and registers the kernel there, where our
Jupyter never looks. The notebook then opens with no kernel available and no
error explaining why. The trailing `jupyter kernelspec list` surfaces the
problem at build time instead.

Note the Julia *codes* are not installed as packages — they arrive through the
`/codes` mount. `include("/codes/.../System.jl")` works; `using
SpinningBlackHoles` needs `Pkg.develop(path="/codes/SpinningBlackHoles.jl")`
in a notebook cell first.

## Jupyter configuration

```dockerfile
RUN mkdir -p /root/.jupyter && printf '%s\n' \
      "c.ServerApp.ip = '0.0.0.0'" \
      "c.ServerApp.port = 8888" \
      "c.ServerApp.allow_root = True" \
      "c.ServerApp.open_browser = False" \
      "c.ServerApp.root_dir = '/data'" \
      > /root/.jupyter/jupyter_server_config.py
```

So that a bare `jupyter notebook` works with no flags to remember.

Both settings are necessary. By default Jupyter binds to `127.0.0.1`, which is
the *container's* loopback — unreachable through `-p`, so the browser gets a
connection refused on a server that is plainly running. And it refuses to start
as root without `--allow-root`.

`root_dir = '/data'` keeps the file tree on the participants' own work.
`/codes` is still reachable from a cell or a Jupyter terminal, just not in the
file browser. Set it to `/` if you want both visible, at the cost of showing
`/usr`, `/etc` and the rest.

---

# Failures we hit, and what they actually were

## `Release file ... is not valid yet` during the build

```
E: Release file for .../noble-updates/InRelease is not valid yet
   (invalid for another 5h 1min 7s)
```

**Clock skew**, not a Dockerfile problem. Docker Desktop's VM clock drifts
after the host sleeps, apt sees the package index as dated in the future, and
refuses it. Five hours is suspiciously close to UTC+5:30 — the VM had reverted
to UTC.

Windows:

```powershell
wsl --shutdown
```

then restart Docker Desktop. Mac: quit and reopen Docker Desktop.

**Do not** work around it with `-o Acquire::Check-Date=false`. That disables a
real security check, and the clock will keep being wrong.

## `"/build/ipython_startup.py": not found`

A `COPY` referring to a file that is not in the build context. Either add the
file, or remove the `COPY`. We removed it: the notebook helpers are now
defined in a notebook cell instead, which also makes the notebooks
self-contained.

## The log file that kept disappearing

A genuinely good puzzle. `open(logpath, "w")` succeeded, `Popen` printed a pid,
and the file was not there afterwards.

**GR1D clears its output directory at startup.** The sequence was:

1. Python creates `run.log` inside `outdir`
2. GR1D starts and wipes `outdir`
3. Python's file handle now points at a deleted inode, so writes go nowhere

Keep logs **outside** the directory GR1D writes to:

```python
logpath = "/data/logs/run_100m_3.log"
```

The same applies to anything else placed in `outdir` before a run — notes,
copies of the initial profile, all of it is disposable by design.

## Edits on the host not visible inside the container

Docker Desktop shares folders into its VM through a filesystem bridge
(VirtioFS or gRPC-FUSE) that caches file metadata. A file edited on the host
can take a second or two to appear changed inside.

Shamim found the diagnostic: `ls` on the directory forces a metadata refresh,
after which `cat` shows the new content.

The concerning case is not `cat` but GR1D — editing `parameters` and
immediately running can, in principle, read stale values, with no error and a
result that looks plausible.

**The fix adopted:** edit *inside* the container, with `vim` or through
Jupyter. One instruction, identical on every platform, and the stale window
never opens. Docker Engine on Linux has no such caching, but using it would
have meant different instructions per platform, which is worse than the
problem.

## `Background processes not supported`

```python
!cd /codes/GR1D_cold_ppeos && nohup ./GR1D > run.log 2>&1 &
```

IPython's `!` runs commands through a pipe so it can stream output into the
cell, and refuses a trailing `&`. Use `subprocess.Popen` instead, which
backgrounds by default and gives you a handle:

```python
proc = subprocess.Popen(["./GR1D"], cwd="/codes/GR1D_cold_ppeos",
                        stdout=open(logpath, "w"), stderr=subprocess.STDOUT)
```

`os.system` also works, since IPython does not intercept it.

## Fortran output appearing in bursts

GR1D buffers stdout when it is redirected to a file, so `tail -f` shows nothing
for a while. `stdbuf -oL ./GR1D` helps; some Fortran runtimes buffer below libc
and ignore it.

Better progress indicators are the output files themselves — `rho_c_t.dat`
grows every `dtout_scalar`, and a `done` file appears at the end.

## `invalid escape sequence '\d'`

Python 3.12 warns on unrecognised escapes in regular strings; a future version
will make it an error. Regex patterns need raw strings:

```python
re.findall(r'-?\d\.?\d*[Ee]?[+\-]?\d+', line)
pd.read_csv(..., sep=r"\s+")
```

---

# Architecture: the one real portability limit

An image contains compiled binaries, so it is tied to a CPU architecture.

```bash
docker image inspect workshop:dev --format '{{.Os}}/{{.Architecture}}'
# linux/amd64
```

| Machine | amd64 image |
|---|---|
| Intel/AMD Linux, Windows, Intel Mac | native |
| Apple Silicon Mac, ARM Linux | emulation only — far too slow |

The *operating system* is not the problem: Linux containers run on macOS and
Windows through a VM. Only the processor matters.

**This is why participants build from the Dockerfile rather than loading a
tarball.** `ubuntu:24.04` and `julia:1.11` are multi-architecture tags, so an
M-series Mac pulls arm64 images, apt installs arm64 gfortran, and everything
compiles natively.

If you ever need one tarball for everyone:

```bash
docker buildx create --use
docker buildx build --platform linux/amd64,linux/arm64 -t workshop:dev .
```

Slow to produce, roughly double the size, and not worth it here.

## Finding out which architecture a machine is

The authoritative answer for Docker purposes, and the same command on every
platform:

```bash
docker info --format '{{.Architecture}}'
```

Prints `x86_64` or `aarch64`. Without Docker installed:

| Platform | How |
|---|---|
| Linux, Mac | `uname -m` |
| Windows (PowerShell) | `echo $env:PROCESSOR_ARCHITECTURE` |
| Mac, no terminal | Apple menu → About This Mac → **Chip** |
| Windows, no terminal | Settings → System → About → **System type** |

**The naming is inconsistent, which is the real difficulty:**

| You may see | Means | Docker calls it |
|---|---|---|
| `x86_64`, `AMD64`, `x64`, "Intel Core" | Intel/AMD 64-bit | `amd64` |
| `aarch64`, `arm64`, "Apple M1"–"M4" | ARM 64-bit | `arm64` |

So `x86_64` and `AMD64` are the same thing, and an **Intel Mac is `amd64`**
despite being a Mac.

In practice: Apple Silicon Macs are `arm64`, essentially everything else is
`amd64`.

## Naming tarballs

The image name is stored **inside** the tarball's manifest, not taken from the
filename. So renaming the file changes nothing — `docker load` still reports
`Loaded image: workshop:dev`, and `docker run ... workshop:dev` works. One set
of instructions, whatever file someone was handed.

Naming by architecture is therefore for humans, and worth doing:

```bash
docker save workshop:dev | gzip > workshop-dev-amd64.tar.gz
```

**Name them by processor, not by operating system.** One amd64 tarball serves
Windows, Linux and Intel Macs alike, since all three run the same Linux
containers underneath. Calling a file "windows" or "mac" would actively
mislead — an Intel Mac needs the amd64 one.

Docker will often load a mismatched image without complaint and only fail at
`docker run`, so the filename is the only guard rail.

If you do build an arm64 image to hand out, give it its own tag so the two can
coexist on one machine:

```bash
docker save workshop:dev-arm64 | gzip > workshop-dev-arm64.tar.gz
```

---

# Distribution

Send **the repository**, never a container. There is no "send a container"
operation; `docker export` flattens the filesystem and discards the image
metadata.

| | Size | Notes |
|---|---|---|
| Repository + Dockerfile | small | builds natively on any architecture |
| Image tarball | 3–4 GB gzipped | amd64 only, no build needed |

```bash
docker save workshop:dev | gzip > workshop-dev.tar.gz   # you
gunzip -c workshop-dev.tar.gz | docker load             # them
```

**The tarball replaces only the `docker build` step — nothing else.** `docker
load` installs the image and that is all it does. Participants still need the
repository, because `codes/` and `data/` are mounted from it at run time and
are not inside the image.

So the offline route is:

```bash
# 1. the repository, from a USB stick or a shallow clone
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes

# 2. load the image instead of building it
gunzip -c /path/to/workshop-dev.tar.gz | docker load

# 3. from here, exactly as in SETUP.md
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
```

Put both the tarball **and** a copy of the repository on the USB stick, since
someone with no network has neither. The large data tables go alongside.

Only useful on Intel/AMD machines — Apple Silicon must build.

**One legal point:** the repository bundles GPL-3.0 code
(SpinningBlackHoles.jl, SpinningGalacticBlackHoles). Distributing compiled
binaries means conveying object code, and GPL §6 requires the corresponding
source to accompany it. Shipping the repo alongside satisfies that; a bare
image tarball with no source would not.

## Licensing

The repository is an **aggregate** of independently licensed codes:

| Component | Licence | Commercial use |
|---|---|---|
| GR1D, NuLib | CC BY-NC-SA 3.0 US | no |
| FOORT | MIT | yes |
| SpinningBlackHoles.jl | GPL-3.0 | yes |
| SpinningGalacticBlackHoles | GPL-3.0 | yes |
| this repo's own files | MIT | yes |

GPL-3.0 and CC BY-NC-SA 3.0 are **mutually incompatible**: the GPL forbids
additional restrictions, and NonCommercial is one. The aggregate clause in
GPL §5 is what makes bundling them legal — they are separate programs, not
combined into one.

So the codes must stay separate. Exchanging data through files is fine;
running them in sequence is fine; analysing all their output in one notebook
is fine. Copying source from one into another, or linking them into a single
binary, is not — and no licence choice would make it legal.

See `LICENSE.txt` and `NOTICE.txt`.

---

# Repository hygiene

## What should never be committed

```gitignore
# Python
__pycache__/
*.pyc
.ipynb_checkpoints/

# Fortran / C++ build
*.o
*.mod
*.a
codes/*/GR1D
codes/FOORT/build/
codes/FOORT/bin/

# Simulation output
*.xg
*.h5
data/*/output/
```

Compiled binaries are architecture-specific — an x86 `GR1D` in the repo is
actively harmful, because a failed build on a Mac leaves it looking like a
success. The Dockerfile deletes them before compiling for exactly that reason,
if you adopt the build-at-image-time variant.

## `.ipynb_checkpoints` keeps coming back

It was removed once and reappeared two commits later: Jupyter recreates it as
soon as a notebook is opened, and `git add .` sweeps it up again. The
`.gitignore` entry is the part that actually stops the cycle.

These files matter beyond tidiness. The one in this repo's history contains
absolute paths from two different machines, including a colleague's username
and the names of unpublished projects.

## Notebook outputs

Strip them before committing: they carry base64 figure data, make diffs
unreadable, and embed absolute paths from whichever machine ran them.

```bash
jupyter nbconvert --clear-output --inplace notebook.ipynb
```

Or automatically, via a git filter:

```bash
pip install nbstripout
nbstripout --install
```

## Large files

GitHub warns above 50 MB per file and rejects above 100 MB.

**Deleting a large file in a later commit does not shrink the repository.** The
history keeps every byte, and every clone still downloads it. Removing it
properly requires rewriting history:

```bash
pip install --user git-filter-repo
git filter-repo --path data/GR1D_data/Sly_1.4M.short --invert-paths
git remote add origin <url>      # filter-repo drops the remote
git push --force origin main
```

Safe only before anyone else has cloned. Find what is in there:

```bash
git rev-list --objects --all \
  | git cat-file --batch-check='%(objecttype) %(objectname) %(objectsize) %(rest)' \
  | awk '$1=="blob" && $3>10000000 {print $3/1048576" MB", $4}' \
  | sort -rn
```

A shallow clone (`--depth=1`) avoids downloading history, but not files that
are in the current version, and it is not privacy — anything ever pushed stays
on GitHub's servers.

## Reference data is worth its size

`data/GR1D_data/old_data/` is about 58 MB: 4.2 MB of `rho_c_t.dat` scalars and
53.7 MB of `.xg` radial profiles. Kept deliberately, so that a participant
whose build fails can still reproduce every figure, including the profile
plots.

---

# Disk accounting

```bash
docker system df
```

```
TYPE            TOTAL   ACTIVE   SIZE     RECLAIMABLE
Images          1       1        8.135GB  0B (0%)
Build Cache     17      0        9.613GB  1.476GB
```

**This double-counts.** The non-reclaimable part of the build cache *is* the
image's layers, not a second copy. Actual disk use is around 10 GB, not 17.7.

Only the reclaimable figure is a free lunch:

```bash
docker builder prune        # the ~1.5 GB
docker builder prune -a     # everything, at the cost of a slow next build
```

Keep the cache while the Dockerfile is still changing — a rebuild after a small
edit is seconds with it and twenty minutes without.

On Docker Desktop, pruning frees space *inside* `Docker.raw`, which may not
shrink on disk:

```
Linux    ~/.docker/desktop/vms/0/data/Docker.raw
macOS    ~/Library/Containers/com.docker.docker/Data/vms/0/data/Docker.raw
Windows  %LOCALAPPDATA%\Docker\wsl\...\ext4.vhdx
```

Never edit these directly. Settings → Resources has a disk-image size control
that does compact them.

---

# Quick reference

```bash
# build (from the repository root)
docker build -t workshop:dev -f build/Dockerfile .
docker build --no-cache -t workshop:dev -f build/Dockerfile .

# first run
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev

# return later
docker start -ai workshop
docker exec -it workshop bash

# after editing the Dockerfile
docker build -t workshop:dev -f build/Dockerfile . && docker rm -f workshop && \
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev

# inside: compile
make -C /codes/NuLib
make -C /codes/GR1D_og
cd /codes/FOORT && cmake -S . -B build && cmake --build build -j"$(nproc)"

# inside: check the kernels
jupyter kernelspec list

# inspect
docker ps -a
docker images
docker system df
docker image inspect workshop:dev --format '{{.Os}}/{{.Architecture}}'
docker info --format '{{.Architecture}}'          # this machine's CPU

# clean up
docker rm -f workshop
docker rmi workshop:dev
docker builder prune

# export for offline distribution (amd64 only)
docker save workshop:dev | gzip > workshop-dev.tar.gz
```
