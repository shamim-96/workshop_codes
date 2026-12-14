# Workshop setup — Windows with WSL, without Docker Desktop

This replaces the main setup guide. It is written for a machine where Docker
Desktop will not install, but **WSL 2 with Ubuntu 24.04 is already working**.

You do not need Docker Desktop. It is only a graphical wrapper — the workshop
never uses its window, and every command below is typed in a terminal. Docker
Engine running inside your Ubuntu does the same job.

**You will need** about **15 GB** free disk space, a reliable connection for the
one-time build, and about **30–45 minutes**, most of it unattended downloading.
Once the image is built, the workshop itself needs no internet at all.

**Everything below is typed in the Ubuntu window** — open it from the Start
menu. The only exception is step 3, which is marked.

---

## 1. Install Docker Engine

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

## 2. Tell WSL to start services

WSL does not run background services unless told to, so Docker would not start.

```bash
sudo tee /etc/wsl.conf > /dev/null <<'EOF'
[boot]
systemd=true
EOF
```

## 3. Restart WSL — in PowerShell

This is the one command that goes in **PowerShell**, not Ubuntu:

```powershell
wsl --shutdown
```

Then reopen **Ubuntu** from the Start menu. This restart is also what activates
your permission to run `docker` without `sudo`.

## 4. Check it worked

```bash
sudo systemctl enable --now docker
docker run hello-world
```

If `hello-world` prints its greeting, Docker is ready. That is the equivalent of
the whale icon appearing in the system tray.

## 5. Clone and build

```bash
cd ~
git clone --depth=1 https://github.com/shamim-96/workshop_codes.git
cd workshop_codes
docker build -t workshop:dev -f build/Dockerfile .
```

**Keep the repository in your Linux home directory**, which `cd ~` does. Do not
put it under `/mnt/c/`. Files on the Windows side are reached through a
translation layer and compiling there is several times slower.

The build takes 20–40 minutes depending on your connection. It downloads
compilers, a LaTeX distribution and the Python scientific stack. You can leave
it running and come back.

A successful build ends with a line like `naming to docker.io/library/workshop:dev`
and returns you to the prompt.

**If the build stops partway with a network error**, simply run the same
`docker build` command again. It resumes from where it stopped rather than
starting over, and on a slow connection two or three attempts is normal.

## 6. Start the container

```bash
docker run -it --name workshop -v "${PWD}/codes:/codes" -v "${PWD}/data:/data" -p 8888:8888 workshop:dev
```

Type this on **one line**. Your prompt changes to something like
`root@a1b2c3d4e5f6:/data#` — you are now inside the container.

## 7. Start Jupyter

```bash
jupyter notebook --ServerApp.root_dir=/
```

The `--ServerApp.root_dir=/` part is what lets you see **both** `codes` and
`data` from inside the notebook. Without it, only `data` is visible.

A page of startup messages appears. Among them is a line of this shape:

```
http://127.0.0.1:8888/tree?token=XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
```

where the long string after `token=` is a password that **Jupyter generates
fresh for your session**.

**Do not copy the example above — it will not work.** Scroll your own terminal,
find the line starting `http://127.0.0.1:8888`, and copy that whole line
including your own token.

**Paste it into your normal Windows browser** — Edge, Chrome, Firefox, whichever
you use. WSL forwards `localhost` automatically, so this works without any extra
setup. A new token is generated every time you start Jupyter, so copy it fresh
each session rather than bookmarking it.

You should now see a file browser listing `codes` and `data`. The notebooks are
in `/data/GR1D_data` and `/data/FOORT_data`.

---

# Please check it works, before the workshop

A successful build does not guarantee everything runs. Please open these two
notebooks and run the cells in order:

1. **`/data/GR1D_data/GR1D.ipynb`** — stop at the heading `<- additional analysis ahead ->`
2. **`/data/FOORT_data/FOORT.ipynb`** — run all cells

Run cells with **Shift+Enter**, or Run → Run All Cells.

The FOORT build cell prints nothing for several minutes while it compiles.
**That is normal — please let it finish and do not re-run it.** Re-running it
while it is still working is itself a source of errors.

If anything fails, send me the error before the session rather than arriving
with it unresolved.

---

# Where your files live

Two folders are shared between your machine and the container:

| In Ubuntu | Inside the container |
|---|---|
| `~/workshop_codes/codes` | `/codes` |
| `~/workshop_codes/data` | `/data` |

They are the same files seen from two places. Anything written to `/data` —
notebooks, simulation output, figures — is on your own disk and survives
everything Docker does. Anything written elsewhere in the container is lost when
the container is removed.

**Edit files inside the container**, through Jupyter or with `vim`. That is the
habit the workshop assumes.

You can also reach these files from Windows itself: in File Explorer, type
`\\wsl$\Ubuntu-24.04\home\` followed by your Ubuntu username.

**One difference from Docker Desktop:** files the container writes into `data/`
end up owned by `root`. This is harmless if you work inside the container as
above. If you ever need to edit them from Ubuntu directly, run:

```bash
sudo chown -R $USER:$USER ~/workshop_codes/data
```

---

# Everyday use, after the first time

| Command | What it does |
|---|---|
| `docker start -ai workshop` | resume your container and get a prompt inside it |
| `jupyter notebook --ServerApp.root_dir=/` | start Jupyter, once inside |
| `exit` | leave the container (it stops, nothing is lost) |
| `docker ps -a` | list your containers |

You do **not** repeat the build. The image stays on your machine.

If `docker start` reports that the name is already in use, the container is
already running — attach to it instead:

```bash
docker exec -it workshop bash
```

---

# If you get stuck

Please do not improvise a fix — it usually leaves a setup that is harder to
repair than the original problem.

Email me at [`shamim.haque@iiap.res.in`](mailto:shamim.haque@iiap.res.in) with
the subject line **`Workshop setup — WSL`**, and include:

- the **exact error message**, copied as text rather than a screenshot
- the **command** you had just run
- the output of `docker --version` and `lsb_release -rs`

Please do this well before the workshop, not on the morning of it.
