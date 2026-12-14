# Workshop setup

Everything you need installed **before the workshop**. Please do this at home,
on a good connection — the build downloads several GB and twenty people doing
it simultaneously on venue wifi will not end well.

**You will need:**

- about **15 GB** free disk space
- a reliable internet connection for the one-time build
- about **30–45 minutes**, most of it unattended downloading

Once the image is built, the workshop itself needs **no internet at all**.

**Go to your operating system:**

- → **[Windows](#windows)**
- → **[Linux](#linux)**
- → **[MacOS](#macos)**

Then do [**Check it worked**](#check-it-worked) at the end.

---

## If something goes wrong

**Please do not try to fix it yourself.** These installations have a few
well-known failure modes, and improvised fixes tend to leave a setup that is
harder to repair than the original problem.

Instead:

**1. Email me** at [`shamim.haque@iiap.res.in`](mailto:shamim.haque@iiap.res.in) with the subject line
**`Workshop setup — Windows`** (or `Linux`, or `MacOS`), and include:

- the **exact error message**, copied as text or as a screenshot
- the **command** you had just run
- your operating system and version

**2. While you wait for my reply**, check
[**Troubleshooting**](#troubleshooting) at the end of this document. The most
common problems are listed there with their fixes, and yours may well be one of
them.

Please do this **well before the workshop**, not on the morning of it.

---

# Windows

### 1. Install Git

Download and run the installer from:

[`https://git-scm.com/download/win`](https://git-scm.com/download/win)

Accept the defaults throughout. Then open **PowerShell** and check:

```powershell
git --version
```

It should print a version number, e.g. `git version 2.47.1`.

### 2. Install WSL

In **PowerShell**:

```powershell
wsl --install
```

This takes a few minutes. It installs Windows Subsystem for Linux, which Docker
needs in order to run Linux containers. You will not have to use WSL directly —
all the commands below are typed in PowerShell.

### 3. Reboot

Restart your computer. This is required, not optional — WSL is only activated
once the system comes back up.

### 4. Confirm WSL installed

Open **PowerShell**:

```powershell
wsl --version
```

If that command is not recognised, try `wsl --status`. Either should report a
WSL version without errors.

### 5. Install Docker Desktop

Download and run the installer from:

[`https://docs.docker.com/desktop/setup/install/windows-install/`](https://docs.docker.com/desktop/setup/install/windows-install/)

After installing:

- open **Docker Desktop** from the Start menu or desktop icon
- accept the terms and conditions
- **skip the sign-in** — you do not need an account
- leave it running; the whale icon should appear in your system tray

Docker Desktop must be **running** whenever you use the workshop container. You
do not need to interact with its window again — everything happens in
PowerShell.

**If Docker Desktop will not install** — your Windows version is too old, or
your processor is not supported — see
[**If Docker Desktop will not install**](#if-docker-desktop-will-not-install)
near the end of this document. You can use Docker Engine instead and carry on.

### 6. Clone and build

Open **PowerShell** and run these one at a time:

```powershell
cd Desktop
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
```

The build takes 20–40 minutes depending on your connection. It downloads
compilers, a LaTeX distribution, Julia and the Python scientific stack. You can
leave it running and come back.

A successful build ends with lines like `naming to docker.io/library/workshop:dev`
and returns you to the prompt.

### 7. Start the container

```powershell
docker run -it --name workshop -v "${PWD}/codes:/codes" -v "${PWD}/data:/data" -p 8888:8888 workshop:dev
```

Type this on **one line**. Your prompt changes to something like
`root@a1b2c3d4e5f6:/data#` — you are now inside the container.

### 8. Start Jupyter

```bash
jupyter notebook --ServerApp.root_dir=/
```

Then continue at [**Open the notebook**](#open-the-notebook) below.
**Everything from that point on is the same on every system.**

---

# Linux

Everything is typed into a **terminal**.

### 1. Install Git

```bash
sudo apt update
sudo apt install -y git
```

Check it:

```bash
git --version
```

It should print a version number, e.g. `git version 2.43.0`.

### 2. Install Docker Desktop

Download the **.deb package** from:

[`https://docs.docker.com/desktop/setup/install/linux/ubuntu/`](https://docs.docker.com/desktop/setup/install/linux/ubuntu/)

**Double-click the downloaded file** to install it through your software centre,
the same way you would any other application.

If that does not work, install it from the terminal instead:

```bash
cd ~/Downloads
sudo apt install -y ./docker-desktop-*-amd64.deb
```

**If you are on Ubuntu 22.04**, Docker Desktop will not install — it needs
24.04 or newer. See
[**If Docker Desktop will not install**](#if-docker-desktop-will-not-install)
near the end of this document and use Docker Engine instead.

### 3. Open Docker Desktop

Launch **Docker Desktop** from your applications menu. Then:

- accept the terms and conditions
- **skip the sign-in** — you do not need an account
- leave it running; a whale icon appears in your system tray

Docker Desktop must be **running** whenever you use the workshop container. You
do not need to interact with its window again — everything happens in the
terminal.

Open a **terminal** and check it:

```bash
docker --version
```

### 4. Clone and build

```bash
cd ~/Desktop
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
```

The build takes 20–40 minutes depending on your connection. It downloads
compilers, a LaTeX distribution, Julia and the Python scientific stack. You can
leave it running and come back.

A successful build ends with lines like `naming to docker.io/library/workshop:dev`
and returns you to the prompt.

### 5. Start the container

```bash
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
```

Type this on **one line**. Your prompt changes to something like
`root@a1b2c3d4e5f6:/data#` — you are now inside the container.

### 6. Start Jupyter

```bash
jupyter notebook --ServerApp.root_dir=/
```

Then continue at [**Open the notebook**](#open-the-notebook) below.
**Everything from that point on is the same on every system.**

---

# MacOS

Everything is typed into **Terminal**, which you will find in
Applications → Utilities, or by pressing **Cmd+Space** and typing `terminal`.

### 1. Install Git

Git usually comes with MacOS. Open **Terminal** and check:

```bash
git --version
```

If it prints a version number, e.g. `git version 2.39.5`, you are done. If a
window appears offering to install the **Command Line Developer Tools**, accept
it, wait for it to finish, then run the command again.

### 2. Install Docker Desktop

Download the installer from:

[`https://docs.docker.com/desktop/setup/install/mac-install/`](https://docs.docker.com/desktop/setup/install/mac-install/)

**Take the right version for your Mac:**

- **Apple Silicon** — any M1, M2, M3 or M4 Mac
- **Intel chip** — Macs with an Intel processor

If you are not sure which you have: Apple menu → About This Mac, and look at
the **Chip** or **Processor** line.

Open the downloaded `.dmg` and drag **Docker** into your Applications folder,
as you would with any Mac application.

### 3. Open Docker Desktop

Launch **Docker** from Applications or Launchpad. Then:

- accept the terms and conditions
- **skip the sign-in** — you do not need an account
- leave it running; a whale icon appears in the menu bar at the top of the
  screen

Docker Desktop must be **running** whenever you use the workshop container. You
do not need to interact with its window again — everything happens in Terminal.

Open **Terminal** and check it:

```bash
docker --version
```

### 4. Clone and build

```bash
cd ~/Desktop
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
```

The build takes 20–40 minutes depending on your connection. It downloads
compilers, a LaTeX distribution, Julia and the Python scientific stack. You can
leave it running and come back.

A successful build ends with lines like `naming to docker.io/library/workshop:dev`
and returns you to the prompt.

### 5. Start the container

```bash
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
```

Type this on **one line**. Your prompt changes to something like
`root@a1b2c3d4e5f6:/data#` — you are now inside the container.

### 6. Start Jupyter

```bash
jupyter notebook --ServerApp.root_dir=/
```

Then continue at [**Open the notebook**](#open-the-notebook) below.
**Everything from that point on is the same on every system.**

---

# Open the notebook

*From here on, the instructions are the same whichever system you are using.*

After `jupyter notebook`, a page of startup messages appears. Among them is a
line of this shape:

```
http://127.0.0.1:8888/tree?token=XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
```

where the long string after `token=` is a password that **Jupyter generates
fresh for your session**. It will look something like
`c8d3f161b7574467f45cd59408d2613ca23afe5a2`, but yours will be different.

**Do not copy the example above — it will not work.** Scroll your own terminal,
find the line starting `http://127.0.0.1:8888`, and copy that whole line
including your own token. Paste it into your browser. Any browser works —
Chrome, Firefox, Edge, Safari.

A new token is generated every time you start Jupyter, so copy it fresh each
session rather than bookmarking it.

You should now see a file browser listing `codes` and `data`. The notebooks
are in `/data/GR1D_data`, `/data/FOORT_data` and `/data/SBH_data`.

---

# Check it worked

Before the workshop, please run these three notebooks and confirm they complete
without errors. **This is the part that matters** — a successful build does not
guarantee everything runs.

1. **`/data/GR1D_data/GR1D.ipynb`** — run the cells in order, stopping at the heading
   `<- additional analysis ahead ->`.
2. **`/data/FOORT_data/FOORT.ipynb`** — run all cells.
3. **`/data/SBH_data/SBH.ipynb`** — run all cells.

Run cells with **Shift+Enter**, or use Run → Run All Cells.

**The first Julia cell will be slow** — possibly a minute or more. Julia compiles
code the first time it runs it. This is normal, it is not frozen, and subsequent
cells are fast.

If any notebook fails, note the error message and send it ahead of the session
rather than arriving with it unresolved.

When you have finished, see
[**All Docker commands in a nutshell**](#all-docker-commands-in-a-nutshell) for
how to shut down and how to pick up again next time.

---

# Where your files live

Two folders are shared between your computer and the container:

| On your computer | Inside the container |
|---|---|
| `workshop_codes/codes` | `/codes` |
| `workshop_codes/data` | `/data` |

They are the same files seen from two places. Anything you write to `/data` —
notebooks, simulation output, figures — is on your own disk and survives
everything Docker does. Anything written elsewhere in the container is lost when
the container is removed.

**One habit worth adopting:** edit files **inside** the container, using the
Jupyter interface or `vim`. Editing on the host side works, but Docker caches
file information and your change can take a few seconds to become visible
inside — long enough to run a simulation with the old settings and not realise.

---

# Troubleshooting

### `Release file ... is not valid yet` during the build

The container's clock has drifted, usually after the computer slept. apt sees
the package index as dated in the future and refuses it.

**Windows**, in PowerShell:

```powershell
wsl --shutdown
```

then restart Docker Desktop from the system tray, and build again.

**Mac**: quit and reopen Docker Desktop.

Do not disable apt's date check — it is a real security check.

### `Conflict. The container name "/workshop" is already in use`

You already have a container of that name. Resume it instead:

```
docker start -ai workshop
```

If you genuinely want to start over:

```
docker rm -f workshop
```

then `docker run ...` again. Nothing in `codes/` or `data/` is lost.

### `port is already allocated`

Something else is using port 8888. Either stop it, or start the container with a
different port on your side:

```
-p 8889:8888
```

and browse to `127.0.0.1:8889` instead.

### Jupyter starts but the browser will not connect

Check you copied the **whole** URL including `?token=...`, and that you used the
`127.0.0.1` one rather than the long-hostname one.

### `docker: command not found` / `Cannot connect to the Docker daemon`

Docker Desktop is not running (Windows, Mac) — start it from the system tray or
Applications. On Linux, either the service is stopped (`sudo systemctl start
docker`) or you have not logged out since adding yourself to the `docker` group.

### The build fails partway through

Run exactly the same build command again. Completed steps are cached, so it
resumes rather than starting over. Most build failures are transient network
problems.

### `/codes` or `/data` is empty inside the container

You ran `docker run` from the wrong directory. Docker silently creates an empty
folder rather than reporting a bad path. Check you are inside `workshop_codes`
(`pwd` on Linux/Mac, `Get-Location` in PowerShell), then:

```
docker rm -f workshop
```

and run the `docker run` command again from the right place.

### Disk space

```
docker system df
```

The image is around 8 GB. If you are short of space,
`docker builder prune -a` reclaims the build cache — at the cost of a slow
rebuild next time.

---

---

# If Docker Desktop will not install

Docker Desktop is only a graphical wrapper around Docker. This guide never uses
its window — every command is typed in a terminal. So if it refuses to install
on your machine, install **Docker Engine** instead and carry on normally.

Two situations where this comes up:

- **Windows** that is too old for Docker Desktop, or a processor it does not support
- **Ubuntu 22.04**, which Docker Desktop no longer supports (Docker Engine still does)

On **MacOS** there is no equivalent — if Docker Desktop will not install there,
email me instead.

## Windows: Docker Engine inside WSL

You need WSL working first, which is steps 2 to 4 of the Windows section. Once
`wsl --version` reports a version, **skip step 5** and do this instead.

Open your **Ubuntu** window from the Start menu — **not PowerShell** — and run:

```bash
sudo apt-get update
sudo apt-get install -y ca-certificates curl
sudo install -m 0755 -d /etc/apt/keyrings
sudo curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc
sudo chmod a+r /etc/apt/keyrings/docker.asc
echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.asc] \
https://download.docker.com/linux/ubuntu $(. /etc/os-release && echo "$VERSION_CODENAME") stable" | \
  sudo tee /etc/apt/sources.list.d/docker.list > /dev/null
sudo apt-get update
sudo apt-get install -y docker-ce docker-ce-cli containerd.io \
     docker-buildx-plugin docker-compose-plugin
sudo usermod -aG docker $USER
```

Now tell WSL to start services, which it does not do by default:

```bash
sudo tee /etc/wsl.conf > /dev/null <<'EOF'
[boot]
systemd=true
EOF
```

Then, in **PowerShell**:

```powershell
wsl --shutdown
```

Reopen **Ubuntu** and check it worked:

```bash
sudo systemctl enable --now docker
docker run hello-world
```

If `hello-world` prints its greeting, you are ready. That is the equivalent of
the whale icon appearing in the system tray.

### Where you rejoin

**Continue from step 6, Clone and build**, with two changes:

1. Type everything in the **Ubuntu window**, not PowerShell, for the rest of
   this guide.
2. In step 6, use `cd ~` in place of `cd Desktop`.

So step 6 becomes:

```bash
cd ~
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
```

**Everything from step 7 onwards is exactly as written** — the `docker run`
line, the Jupyter token link, all of it. The only rule is that it goes in the
Ubuntu window.

Two things to know:

- **Keep the repository in your Linux home directory**, which `cd ~` does. Do
  not put it under `/mnt/c/`. Files on the Windows side are reached through a
  translation layer and compiling there is several times slower.
- **Jupyter opens in your normal Windows browser.** WSL forwards `localhost`
  automatically, so the `localhost:8888` link with the token works in Edge or
  Chrome as usual.

## Linux: Docker Engine instead of Docker Desktop

Check your version first:

```bash
lsb_release -rs
```

If it reports **22.04**, Docker Desktop will not install. Use Docker Engine —
**skip steps 2 and 3** of the Linux section and do this instead:

```bash
sudo apt-get update
sudo apt-get install -y ca-certificates curl
sudo install -m 0755 -d /etc/apt/keyrings
sudo curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc
sudo chmod a+r /etc/apt/keyrings/docker.asc
echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.asc] \
https://download.docker.com/linux/ubuntu $(. /etc/os-release && echo "$VERSION_CODENAME") stable" | \
  sudo tee /etc/apt/sources.list.d/docker.list > /dev/null
sudo apt-get update
sudo apt-get install -y docker-ce docker-ce-cli containerd.io \
     docker-buildx-plugin docker-compose-plugin
sudo usermod -aG docker $USER
```

Then **log out and log back in**. This is required, not optional — it is what
lets you run `docker` without `sudo`. Check it worked:

```bash
docker run hello-world
```

### Where you rejoin

**Continue from step 4, Clone and build**, exactly as written. There is no
Docker Desktop window to leave running; the Docker service starts with your
machine.

## One difference to be aware of

With Docker Engine rather than Docker Desktop, files the container writes into
`data/` end up owned by `root` on your own machine. This is harmless as long as
you edit files **inside** the container or through Jupyter, which is what the
workshop does anyway.

If you ever need to edit or delete them from outside, run:

```bash
sudo chown -R $USER:$USER data/
```

# All Docker commands in a nutshell

Everything you need, in one place. **Run all of these in your own terminal**
(PowerShell on Windows, Terminal on Linux and MacOS) — *not* inside the
container.

Throughout, `workshop:dev` is the **image** (built once) and `workshop` is the
**container** (your working copy of it).

## Everyday use

| Command | What it does |
|---|---|
| `docker start -ai workshop` | resume your container and get a shell |
| `docker exec -it workshop bash` | open an extra shell in a running container |
| `docker stop workshop` | stop it from another terminal |
| `docker ps` | list running containers |
| `docker ps -a` | list all containers, running or not |
| `docker images` | list images |
| `docker system df` | see how much disk Docker is using |

## Shutting down

1. Close the notebook browser tabs.
2. In the terminal running Jupyter, press **Ctrl+C**, then **Ctrl+C** again (or
   answer `y`) to stop the server.
3. Type `exit` to leave the container. It stops cleanly.

## Coming back later

**Do not run `docker run` again.** That creates a second, empty container and
you will lose your place. Instead:

```
cd Desktop/workshop_codes
docker start -ai workshop
jupyter notebook --ServerApp.root_dir=/
```

Then open the printed `127.0.0.1` URL as before. The token is new each time.

## The full first-time sequence, for reference

These are the commands from the platform sections above, collected together.
You should not need them again unless you are starting from scratch.

**Windows (PowerShell):**

```powershell
cd Desktop
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
docker run -it --name workshop -v "${PWD}/codes:/codes" -v "${PWD}/data:/data" -p 8888:8888 workshop:dev
jupyter notebook --ServerApp.root_dir=/
```

**Linux and MacOS (terminal):**

```bash
cd ~/Desktop
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
docker run -it --name workshop -v "$PWD/codes":/codes -v "$PWD/data":/data -p 8888:8888 workshop:dev
jupyter notebook --ServerApp.root_dir=/
```

The only difference is how the two shells write the current directory.

## Starting over

If your container is in a state you cannot recover from:

```
docker rm -f workshop
```

then run the `docker run ...` line again from inside `workshop_codes`.

**Nothing in `codes/` or `data/` is lost** — those are folders on your own disk,
and Docker neither owns nor deletes them. You only lose anything you installed
by hand inside the container.

## Reclaiming disk space

```
docker system df          # what is using space
docker builder prune      # remove unused build cache
docker image prune        # remove untagged images
```

To remove everything and start completely fresh — note this means a full
rebuild, 20–40 minutes:

```
docker rm -f workshop       # delete the container
docker rmi workshop:dev     # delete the image
docker builder prune -a     # delete all cached build layers
```

---

# If you get stuck

Send the **exact error message**, the command that produced it, and your
operating system. A screenshot of the terminal is fine. Please do this before
the workshop rather than on the day.
