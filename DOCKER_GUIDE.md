# Docker guide — workshop_codes

Everything needed to build, run and maintain the workshop container.
Written for `workshop_codes`, whose layout is:

```
workshop_codes/
├── build/Dockerfile
├── codes/          GR1D_og, GR1D_cowling, GR1D_cold_ppeos, NuLib,
│                   FOORT, SpinningBlackHoles.jl, SpinningGalacticBlackHoles
├── data/           runs, output, tables  (mounted)
├── LICENSE.txt
├── NOTICE.txt
└── README.md
```

---

## 1. Core concepts

**Image** — a built, read-only template. Produced by `docker build`. Named
`workshop:dev`.

**Container** — a running instance of an image. Produced by `docker run`.
Named `workshop`.

They are different objects with similar names. The image is the compiled
result of the Dockerfile; the container is one live copy of it.

**Bind mount** (`-v host:container`) — a window onto a host folder. Not a
copy: the same files seen from two places. Files written there live on your
own disk and survive everything Docker does.

**The rule that follows from this:** anything inside the container that is
not under a mount is lost when the container is removed. Anything under a
mount is yours and permanent.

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

- `-t workshop:dev` — the name (tag) to give the image
- `-f build/Dockerfile` — where the Dockerfile is
- `.` — the build context: the folder Docker can read from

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

**PowerShell** (one line; `${PWD}` quoting differs, and backslash
continuations do not work)

```powershell
docker run -it --name workshop -v "${PWD}/codes:/codes" -v "${PWD}/data:/data" -p 8888:8888 workshop:dev
```

Flags:

| Flag | Meaning |
|---|---|
| `-it` | interactive terminal — gives you a shell |
| `--name workshop` | name the container |
| `-v host:container` | mount a host folder |
| `-p 8888:8888` | forward host port 8888 to container port 8888 (Jupyter) |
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

---

## 7. Compiling the codes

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

Because `codes/` is mounted, these persist on your host.

**Build dependencies already in the image:** `gfortran`, `g++`, `make`,
`cmake`, `libhdf5-dev` (including the static `.a` archives the `make.inc`
files link), `libaec-dev` (provides `libsz`, needed by the `-lsz` in
`make.inc`), `liblapack-dev`, `libblas-dev`.

**HDF5 paths used by `make.inc`:**

```
includes:  /usr/include/hdf5/serial
libraries: /usr/lib/x86_64-linux-gnu/hdf5/serial
```

On an arm64 machine (Apple Silicon) the library path is
`/usr/lib/aarch64-linux-gnu/hdf5/serial`. Confirm with:

```bash
dpkg -L libhdf5-dev | grep /lib/
```

---

## 8. Running simulations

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
location — a common source of file-not-found errors.

### Julia codes

```bash
julia --project=/codes/SpinningBlackHoles.jl
```

The required packages (`ClassicalOrthogonalPolynomials`, `Cubature`,
`DelimitedFiles`, `Distributions`, `NLsolve`, `Roots`, `ChangePrecision`,
`DoubleFloats`) are already installed and precompiled in the image.

---

## 9. Jupyter

In a second shell:

```bash
docker exec -it workshop bash
jupyter notebook        # or: jupyter lab
```

No flags needed — the image carries a Jupyter config setting
`ip=0.0.0.0`, `allow_root`, `open_browser=False` and `root_dir=/data`.

Copy the printed `http://127.0.0.1:8888/...?token=...` URL into the browser
**on your own machine**. The token is part of the URL.

Installed: `numpy`, `scipy`, `matplotlib`, `numba`, `h5py`, `jupyterlab`,
`notebook`, `ipywidgets`.

**Why the flags matter:** by default Jupyter binds to `127.0.0.1`, which is
the *container's* loopback — unreachable through `-p`. And it refuses to run
as root without `--allow-root`. The config handles both.

---

## 10. Paths: host vs container

| Host | Container |
|---|---|
| `workshop_codes/codes` | `/codes` |
| `workshop_codes/data` | `/data` |
| `workshop_codes/data/run01` | `/data/run01` |

Inside the container, always use `/codes/...` and `/data/...`. Host paths do
not exist in there. In your own terminal, use the host paths.

Files created inside the container are owned by root on the host. If that
becomes annoying:

```bash
sudo chown -R $USER:$USER ~/Documents/IIA/Workshop/workshop_codes
```

---

## 11. Cleanup

```bash
docker rm -f workshop          # stop and remove the container
docker rmi workshop:dev        # remove the image (container first)
docker container prune         # remove all stopped containers
docker image prune             # remove untagged images
docker builder prune           # clear aborted build state, keep cache
docker system df               # what is using disk
```

`docker system prune -a` removes everything unused, including base images
like `ubuntu:24.04` and `julia:1.11` — they will be re-downloaded next build.

**None of this touches `codes/` or `data/`.** Bind mounts are ordinary host
folders; Docker does not own them and never deletes them. That is the whole
point of the arrangement: `docker rm` is a routine, harmless operation.

The only way to lose work is to delete the files themselves — and note that
`rm` inside the container deletes the real file on your host, with no trash
bin.

---

## 12. Git

```bash
git status                     # ALWAYS check before committing
git restore --staged .         # unstage everything, keep files
git restore <file>             # discard edits to a file (destructive)
git clean -nd                  # preview untracked files to delete
```

Keep out of the repository: compiled executables and `.o`/`.mod` files
(architecture-specific), simulation output, and data tables. See
`.gitignore`.

GitHub warns above 50 MB per file and rejects above 100 MB. Deleting a large
file in a later commit does **not** shrink the repository — the history
keeps it. Removing it properly requires `git filter-repo` and a force-push,
which is only safe before others have cloned.

---

## 13. Platform notes

| | Open this | Commands |
|---|---|---|
| Linux | a terminal | as written |
| macOS | Terminal.app (Applications → Utilities) | as written |
| Windows | Ubuntu (WSL), or PowerShell | as written / `${PWD}` form |

**Apple Silicon (M1–M4).** Build from the Dockerfile; do not load a prebuilt
amd64 image. An image is architecture-specific: an amd64 image on an ARM Mac
runs only under emulation, which is far too slow for numerical work.
Building locally produces a native arm64 image. Remember the HDF5 library
path differs on arm64 (see §7).

**Windows.** PowerShell works. WSL/Ubuntu is faster — bind mounts onto the
Windows filesystem (`/mnt/c/...`) cross a translation layer and are
noticeably slow for builds and HDF5 output. Keep the repo in the Linux home
directory if using WSL.

---

## 14. Distributing to students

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

Offline fallback, if network at the venue is unreliable:

```bash
docker save workshop:dev | gzip > workshop-dev.tar.gz     # you
gunzip -c workshop-dev.tar.gz | docker load                # them
```

amd64 only — Mac users must still build.

Large data tables stay out of git. Distribute on a USB stick or point at
https://stellarcollapse.org/ in the README.

---

## 15. Troubleshooting

**`Conflict. The container name "/workshop" is already in use`**
→ `docker rm -f workshop`, then run again.

**`port is already allocated`**
→ something else holds 8888. `docker ps` to find it, or use `-p 8889:8888`
and browse to port 8889.

**`/codes` or `/data` is empty**
→ the host path in `-v` was wrong, and Docker created an empty folder.
Check you ran from the repository root. `docker rm -f workshop` and retry.

**Jupyter starts but the browser cannot connect**
→ the container is not publishing 8888 (`-p` missing at `docker run` time —
ports cannot be added later), or Jupyter is bound to `127.0.0.1`.

**`cannot find -lsz` when compiling**
→ `libaec-dev` missing. It is in the Dockerfile; if you changed it, restore.

**`Error: Type mismatch between actual argument...`**
→ gfortran 10+ is stricter than older versions. Add
`-fallow-argument-mismatch` to `F90FLAGS` in that code's `make.inc`.

**Build hangs at "Executing transaction" or similar**
→ check disk with `df -h /var/lib/docker`. Ctrl-C is safe; completed layers
stay cached.

**Cannot reach the network from inside the container**
→ check Docker Desktop is running and, on Windows, that WSL integration is
enabled for your distro.

---

## 16. Quick reference

```bash
# build
docker build -t workshop:dev -f build/Dockerfile .

# first run
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev

# return later
docker start -ai workshop

# second shell
docker exec -it workshop bash

# after editing the Dockerfile
docker build -t workshop:dev -f build/Dockerfile . && docker rm -f workshop && \
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev

# inside: compile
make -C /codes/NuLib && make -C /codes/GR1D_og

# inside: notebook
jupyter notebook
```
