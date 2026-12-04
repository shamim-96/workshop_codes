# Workshop guide — `workshop_codes`

Build, run and maintain the workshop environment.

- **Part I — Docker** (§1–§10): everything about images, containers and the environment
- **Part II — Jupyter** (§11): notebooks and the Python stack
- **Part III — The codes** (§12–§14): compiling and running GR1D, NuLib, FOORT and the Julia codes
- **Appendix** (§15–§16): troubleshooting and a quick reference

Repository layout:

```
workshop_codes/
├── build/Dockerfile
├── codes/          GR1D_og, GR1D_cowling, GR1D_cold_ppeos, NuLib,
│                   FOORT, SpinningBlackHoles.jl, SpinningGalacticBlackHoles
├── data/           runs, output, tables
├── LICENSE.txt
├── NOTICE.txt
└── README.md
```

---
---

# PART I — DOCKER

---

## 1. Core concepts

**Image** — a built, read-only template. Produced by `docker build`. Named
`workshop:dev`.

**Container** — a running instance of an image. Produced by `docker run`.
Named `workshop`.

They are different objects with similar names. The image is the compiled
result of the Dockerfile; the container is one live copy of it. One image
can spawn many containers.

**Bind mount** (`-v host:container`) — a window onto a host folder. Not a
copy: the same files seen from two places. Files written there live on your
own disk and survive everything Docker does.

**The rule that follows:** anything inside the container that is not under a
mount is lost when the container is removed. Anything under a mount is yours
and permanent.

---

## 2. One-time setup

Install Docker.

- **Linux** — Docker Engine from your distribution, or Docker Desktop.
- **macOS** — Docker Desktop.
- **Windows** — Docker Desktop (it enables WSL2). Optionally install
  "Ubuntu" from the Microsoft Store so the Linux instructions work verbatim.

Verify:

```bash
docker run hello-world
```

---

## 3. Build the image

**From the repository root, not from `build/`:**

```bash
cd ~/Documents/IIA/Workshop/workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
```

| Part | Meaning |
|---|---|
| `-t workshop:dev` | the name (tag) to give the image |
| `-f build/Dockerfile` | where the Dockerfile is |
| `.` | the build context: the folder Docker may read from |

The context must be the repository root, because `COPY` cannot reach outside
it. This is why the command looks unusual.

Takes a few minutes: apt, pip and the Julia packages. Later rebuilds reuse
cached layers and are much faster.

---

## 4. Run the container

**Linux / macOS / WSL**

```bash
docker run -it --name workshop \
  -v "$PWD/codes":/codes \
  -v "$PWD/data":/data \
  -p 8888:8888 \
  workshop:dev
```

**PowerShell** — one line; `${PWD}` quoting differs and backslash
continuations do not work:

```powershell
docker run -it --name workshop -v "${PWD}/codes:/codes" -v "${PWD}/data:/data" -p 8888:8888 workshop:dev
```

| Flag | Meaning |
|---|---|
| `-it` | interactive terminal — gives you a shell |
| `--name workshop` | name the container |
| `-v host:container` | mount a host folder |
| `-p 8888:8888` | forward host port 8888 to container port 8888 |
| `workshop:dev` | the image; must come after all flags |

Both `codes/` and `data/` are mounted, so compiled executables, edits and
simulation output all land in your git clone.

**Warning:** if the host path in `-v` does not exist, Docker silently creates
an empty directory and mounts that. The container starts fine and `/codes`
is mysteriously empty. Check with `ls /codes` after starting.

---

## 5. Everyday commands

```bash
docker start -ai workshop      # resume after exiting (NOT docker run again)
docker exec -it workshop bash  # extra shell in a running container
docker stop workshop           # stop it
docker ps                      # running containers
docker ps -a                   # all containers
docker images                  # images
```

**`docker run` creates a new container every time.** To return to an existing
one, use `docker start`. Running `docker run --name workshop` twice fails
with a name conflict.

Exiting the *first* shell (from `run` or `start -ai`) stops the container.
Exiting an `exec` shell does not.

For long runs, use `tmux` inside the container so a simulation survives a
closed terminal:

```bash
tmux                           # start a session
# Ctrl-b then d to detach
docker exec -it workshop tmux attach
```

---

## 6. After changing the Dockerfile

`docker run` never reads the Dockerfile — it only knows about images. The
cycle is always:

```bash
# 1. edit build/Dockerfile
# 2. rebuild
docker build -t workshop:dev -f build/Dockerfile .
# 3. replace the container
docker rm -f workshop
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
```

Step 3 is needed because the old container still runs the old image, and
holds the name. Nothing under `codes/` or `data/` is affected.

Rebuilding reassigns the tag `workshop:dev` to the new image; the old one
becomes an untagged `<none>` entry. Clear those with `docker image prune`.

**Installing packages ad hoc.** Inside the container you are root, so no
`sudo`:

```bash
apt-get update && apt-get install -y <package>
pip install <package>
```

This works immediately but dies with `docker rm`. Once it works, add the
line to the Dockerfile so it becomes permanent and your students get it too.

---

## 7. Paths: host vs container

| Host | Container |
|---|---|
| `workshop_codes/codes` | `/codes` |
| `workshop_codes/data` | `/data` |
| `workshop_codes/data/run01` | `/data/run01` |

Inside the container, always use `/codes/...` and `/data/...`. Host paths do
not exist in there. In your own terminal, use the host paths.

`/codes` and `/data` are siblings at the filesystem root — `/data` is **not**
inside `codes/`, so a path beginning `/data/` is never ambiguous.

Files created inside the container are owned by root on the host. If that
becomes annoying:

```bash
sudo chown -R $USER:$USER ~/Documents/IIA/Workshop/workshop_codes
```

---

## 8. Cleanup

```bash
docker rm -f workshop          # stop and remove the container
docker rmi workshop:dev        # remove the image (container must go first)
docker container prune         # remove all stopped containers
docker image prune             # remove untagged images
docker builder prune           # remove unused build cache
docker builder prune -a        # remove ALL build cache
docker system df               # what is using disk
```

**Build cache** is the set of intermediate layers Docker keeps so repeated
builds skip work already done. It can reach hundreds of MB. Worth keeping:
it makes rebuilds after a Dockerfile edit take seconds rather than minutes.
Clear it only if short of disk. If you suspect a *stale* layer is being
reused, `docker build --no-cache` is the targeted fix.

`docker system prune -a` removes everything unused, including base images
like `ubuntu:24.04` and `julia:1.11` — they will be re-downloaded next build.

**None of this touches `codes/` or `data/`.** Bind mounts are ordinary host
folders; Docker does not own them and never deletes them. That is the whole
point of the arrangement: `docker rm` is a routine, harmless operation.

The only way to lose work is to delete the files themselves — and note that
`rm` inside the container deletes the real file on your host, with no trash
bin.

---

## 9. Platform notes

| | Open this | Commands |
|---|---|---|
| Linux | a terminal | as written |
| macOS | Terminal.app (Applications → Utilities) | as written |
| Windows | Ubuntu (WSL), or PowerShell | as written / `${PWD}` form |

**Apple Silicon (M1–M4).** Build from the Dockerfile; do not load a prebuilt
amd64 image. An image is architecture-specific: an amd64 image on an ARM Mac
runs only under emulation, far too slow for numerical work. Building locally
produces a native arm64 image. Note the HDF5 library path differs on arm64
(see §12).

**Windows.** PowerShell works. WSL/Ubuntu is faster — bind mounts onto the
Windows filesystem (`/mnt/c/...`) cross a translation layer and are
noticeably slow for builds and HDF5 output. Keep the repo in the Linux home
directory if using WSL. In Docker Desktop's settings, WSL integration must be
enabled for your distro or `docker` will not be found in the Ubuntu terminal.

---

## 10. Distributing to students

Send **the repository**, not an image:

```bash
git clone https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
```

Why the repository rather than an image tarball:

- a few hundred KB versus several GB
- builds natively on Apple Silicon
- students can read and adapt the Dockerfile
- GPL-3.0 components require corresponding source to accompany any
  distributed binaries (see `LICENSE.txt` and `NOTICE.txt`)

Offline fallback, if the venue's network is unreliable:

```bash
docker save workshop:dev | gzip > workshop-dev.tar.gz     # you
gunzip -c workshop-dev.tar.gz | docker load                # them
```

amd64 only — Mac users must still build.

Large data tables stay out of git. Distribute on a USB stick, or point at
https://stellarcollapse.org/ in the README.

---
---

# PART II — JUPYTER

---

## 11. Notebooks

In a second shell, so your first stays free:

```bash
docker exec -it workshop bash
jupyter notebook        # or: jupyter lab
```

**No flags needed.** The image carries a Jupyter config
(`/root/.jupyter/jupyter_server_config.py`) setting `ip=0.0.0.0`,
`allow_root`, `open_browser=False` and `root_dir=/data`.

Copy the printed `http://127.0.0.1:8888/...?token=...` URL into the browser
**on your own machine**. The token is part of the URL — you need the whole
thing.

`start-notebook` and `start-lab` are aliases for the same commands.

**Installed:** `numpy`, `scipy`, `matplotlib`, `numba`, `h5py`,
`jupyterlab`, `notebook`, `ipywidgets`. The Python standard library covers
`glob`, `math`, `sys`, `time`, `re`, `datetime` and `multiprocessing`.

**Why those settings matter.** By default Jupyter binds to `127.0.0.1`,
which is the *container's* loopback — unreachable through `-p`, so the
browser gets connection refused. And Jupyter refuses to run as root without
`--allow-root`. The config handles both.

**Notebooks live in `/data`**, so they are saved to your host disk and can be
committed to git.

**Plotting in scripts.** There is no display in the container, so `plt.show()`
does nothing. In a notebook this is irrelevant (inline rendering). In a
script, use `plt.savefig()`, or set `matplotlib.use("Agg")` at the top.

**Analysis on the host instead.** Because output lands in
`workshop_codes/data/` on your own disk, you can equally run Jupyter in a
normal conda environment outside Docker. The container compiles and runs;
your host plots. An `environment.yml` for that:

```yaml
name: gr1d-analysis
channels: [conda-forge]
dependencies:
  - python=3.11
  - numpy
  - scipy
  - matplotlib
  - h5py
  - numba
  - jupyterlab
```

---
---

# PART III — THE CODES

---

## 12. Compiling

Inside the container:

```bash
make -C /codes/NuLib
make -C /codes/GR1D_og
make -C /codes/GR1D_cowling
make -C /codes/GR1D_cold_ppeos

cd /codes/FOORT
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
```

Each GR1D variant produces an executable named `GR1D` in its own directory:

```
/codes/GR1D_og/GR1D
/codes/GR1D_cowling/GR1D
/codes/GR1D_cold_ppeos/GR1D
```

Because `codes/` is mounted, these persist on your host — compile once.

**Build dependencies already in the image:** `gfortran`, `g++`, `make`,
`cmake`, `libhdf5-dev` (including the static `.a` archives the `make.inc`
files link), `libaec-dev` (provides `libsz`, needed by the `-lsz` in
`make.inc`), `liblapack-dev`, `libblas-dev`.

**HDF5 paths used by `make.inc`:**

```
includes:  /usr/include/hdf5/serial
libraries: /usr/lib/x86_64-linux-gnu/hdf5/serial
```

On arm64 (Apple Silicon) the library path is
`/usr/lib/aarch64-linux-gnu/hdf5/serial`. Confirm with:

```bash
dpkg -L libhdf5-dev | grep /lib/
```

**Clean rebuild:**

```bash
make -C /codes/GR1D_og clean && make -C /codes/GR1D_og
rm -rf /codes/FOORT/build          # FOORT
```

---

## 13. Running simulations

Run from `/data` so output lands on your host disk, never inside the image:

```bash
mkdir -p /data/run01
cp /codes/GR1D_og/parameters /data/run01/
cd /data/run01
nano parameters
/codes/GR1D_og/GR1D
```

**Paths inside parameter files must be absolute**, starting with `/data/`:

```
initial_data_file = "/data/GR1D_data/Sly_1.4M.short"
eostable_name     = "/data/tables/LS220.h5"
```

A relative path such as `data/GR1D_data/...` is resolved against the
*current working directory* at launch, not against the parameter file's
location — the most common source of file-not-found errors.

**Why run from `/data` and not from the code directory.** GR1D writes output
into the directory it runs in. From `/codes/GR1D_og` that would mix results
into your git clone of the source; from `/data/run01` each run gets its own
folder, with its own copy of the parameters it used — which you will want
when comparing runs later.

---

## 14. The Julia codes

```bash
julia --project=/codes/SpinningBlackHoles.jl
```

`SpinningGalacticBlackHoles` is a set of scripts rather than a package;
include them directly from a Julia session.

**Already installed and precompiled in the image:**
`ClassicalOrthogonalPolynomials`, `Cubature`, `DelimitedFiles`,
`Distributions`, `NLsolve`, `Roots`, `ChangePrecision`, `DoubleFloats`.

Precompiling at image-build time matters: Julia's first-use compilation is
slow, and twenty students triggering it simultaneously is a lost session.

---

---
---

# APPENDIX

---

## 15. Troubleshooting

### Docker

**`Conflict. The container name "/workshop" is already in use`**
→ `docker rm -f workshop`, then run again. This is the normal reason to use
`docker rm`.

**`port is already allocated`**
→ something else holds 8888. `docker ps` to find it, or use `-p 8889:8888`
and browse to port 8889.

**`/codes` or `/data` is empty**
→ the host path in `-v` was wrong, and Docker created an empty folder. Check
you ran from the repository root. `docker rm -f workshop` and retry.

**Changes to the Dockerfile seem to have no effect**
→ you rebuilt but reused the old container, or did not rebuild at all. See §6.

**A `git clone` in the Dockerfile does not pick up new commits**
→ cached layer. `docker build --no-cache`.

**Build hangs at "Executing transaction" or similar**
→ check disk with `df -h /var/lib/docker`. Ctrl-C is safe; completed layers
stay cached.

**Cannot reach the network from inside the container**
→ check Docker Desktop is running and, on Windows, that WSL integration is
enabled for your distro.

### Jupyter

**Starts but the browser cannot connect**
→ the container is not publishing 8888 (`-p` missing at `docker run` time —
ports cannot be added to an existing container), or Jupyter is bound to
`127.0.0.1`.

**Refuses to start, complains about root**
→ `--allow-root` missing. The image's config sets it; if you overrode the
config, restore it.

### Compiling

**`cannot find -lsz`**
→ `libaec-dev` missing. It is in the Dockerfile; if you changed it, restore.

**`Error: Type mismatch between actual argument...`**
→ gfortran 10+ is stricter than older versions. Add
`-fallow-argument-mismatch` (and possibly `-fallow-invalid-boz`) to
`F90FLAGS` in that code's `make.inc`.

**`cannot find -lhdf5_fortran` or missing `hdf5.mod`**
→ check the HDF5 paths in `make.inc` against `dpkg -L libhdf5-dev | grep /lib/`.
On arm64 they differ (§12).

**An executable exists but behaves oddly after switching machines**
→ a committed binary from another architecture. Delete it and recompile;
add it to `.gitignore`.

### Running

**File not found, but the file is clearly there**
→ relative path in the parameter file. Use an absolute `/data/...` path (§13).
Confirm with `ls -la /data/...` and `pwd`.

---

## 16. Quick reference

```bash
# --- build ---
docker build -t workshop:dev -f build/Dockerfile .

# --- first run ---
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev

# --- return later ---
docker start -ai workshop

# --- second shell ---
docker exec -it workshop bash

# --- after editing the Dockerfile ---
docker build -t workshop:dev -f build/Dockerfile . && docker rm -f workshop && \
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev

# --- cleanup ---
docker rm -f workshop && docker rmi workshop:dev

# --- inside: compile ---
make -C /codes/NuLib
make -C /codes/GR1D_og
cd /codes/FOORT && cmake -S . -B build && cmake --build build -j"$(nproc)"

# --- inside: run ---
mkdir -p /data/run01 && cd /data/run01 && /codes/GR1D_og/GR1D

# --- inside: notebook ---
jupyter notebook
```
