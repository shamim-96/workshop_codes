"""Plotting helpers for the FOORT tutorial sessions on shadows and ray tracing.

Needs numpy, scipy and matplotlib (the same environment as pyFOORT).
Reads FOORT .dat output directly, so it does not depend on pyFOORT's internals.

Functions
---------
plot_rays_topdown        rays in the equatorial plane, seen from above (configs 04_*)
plot_rays_sideview       rays seen from the side, crossing the disk plane (config 05_*)
plot_subrings_by_passes  emission split by number of equatorial crossings (config 03_subrings_all)
plot_subring_layers      exact n = 0, 1, 2, ... contributions by subtraction (configs 03_subrings_*)
plot_subring_lineout     log-scale cut through the image, one curve per layer

Pixel conventions follow the FOORT documentation: pixel (i, j) on a grid with
n_side pixels per side sits at
    alpha = alpha_c + w_x * (i / (n_side - 1) - 1/2)
    beta  = beta_c  + w_y * (j / (n_side - 1) - 1/2)
For a SquareSubdivisionMesh, n_side = (sqrt(InitialPixels) - 1) * 2**(MaxSubdivide - 1) + 1.
"""
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.colors import LogNorm
from scipy.spatial import cKDTree


# ---------------------------------------------------------------- file reading

def _files(prefix, diag, nrfiles):
    """Output file names. Numbered files (_2, _3, ...) that do not exist are skipped,
    so nrfiles only needs to be an upper bound."""
    import os
    names = [f"{prefix}_{diag}.dat"]
    names += [n for n in (f"{prefix}_{diag}_{k}.dat" for k in range(2, nrfiles + 1))
              if os.path.exists(n)]
    return names


def _data_lines(prefix, diag, nrfiles, first_line):
    for name in _files(prefix, diag, nrfiles):
        with open(name) as f:
            if first_line:
                next(f)
            for line in f:
                if line.strip():
                    yield line


def load_rays(prefix, nrfiles=1, first_line=True):
    """Read GeodesicPosition output.

    Returns a list of (i, j, traj) in file order, where traj is an (N, 4) array of
    (t, r, theta, phi). The first row is at the camera; the last is where the ray
    stopped (horizon, boundary sphere or time-out).
    """
    rays = []
    for line in _data_lines(prefix, "GeodesicPosition", nrfiles, first_line):
        head, _, tail = line.partition(";;")
        i, j = (int(v) for v in head.split()[:2])
        traj = np.array(tail.split(), dtype=float).reshape(-1, 4)
        rays.append((i, j, traj))
    return rays


def load_values(prefix, diag, nrfiles=1, first_line=True):
    """Read a one- or two-column diagnostic into a dict {(i, j): array of values}.

    diag is the name in the file: FourColorScreen, EquatPasses, ClosestRadius
    or EquatorialEmission (intensity, signed passes).
    """
    out = {}
    for line in _data_lines(prefix, diag, nrfiles, first_line):
        v = line.split()
        out[(int(v[0]), int(v[1]))] = np.array(v[2:], dtype=float)
    return out


def screen_coord(k, n_side, width, center):
    return center + width * (k / (n_side - 1) - 0.5)


def to_grid(values, n_side, column=0):
    """Nearest-neighbour fill of scattered pixel values onto the full n_side grid.

    Returns an array indexed [j, i]: show it with imshow(..., origin="lower").
    """
    keys = np.array(list(values.keys()))
    vals = np.array([v[column] for v in values.values()])
    tree = cKDTree(keys)
    ii, jj = np.meshgrid(np.arange(n_side), np.arange(n_side))
    _, idx = tree.query(np.column_stack([ii.ravel(), jj.ravel()]))
    return vals[idx].reshape(n_side, n_side)


def _horizon(a):
    return 1.0 + np.sqrt(1.0 - a * a)


def _cartesian(traj):
    r, th, ph = traj[:, 1], traj[:, 2], traj[:, 3]
    # Boyer-Lindquist positions drawn as if spherical: fine for a picture
    return r * np.sin(th) * np.cos(ph), r * np.sin(th) * np.sin(ph), r * np.cos(th)


# ---------------------------------------------------------------- ray diagrams

def plot_rays_topdown(prefix, alpha_center, alpha_width, n_side, a=0.0,
                      rmax=12.0, every=1, ax=None, nrfiles=1):
    """Rays in the equatorial plane, seen from above (configs 04_rays_topdown_*).

    The camera sits far away on the +x axis. Rays are coloured by impact parameter
    alpha; rays that end at the horizon are drawn solid, escaping rays dashed.
    """
    rays = [r for r in load_rays(prefix, nrfiles) if r[1] == 0]   # one row is enough
    rays.sort(key=lambda r: r[0])
    rays = rays[::every]
    if ax is None:
        _, ax = plt.subplots(figsize=(7, 7))
    alphas = [screen_coord(i, n_side, alpha_width, alpha_center) for i, _, _ in rays]
    norm = plt.Normalize(min(alphas), max(alphas))
    rh = _horizon(a)
    for (i, j, traj), al in zip(rays, alphas):
        x, y, _ = _cartesian(traj)
        captured = traj[-1, 1] < 1.1 * rh
        ax.plot(x, y, color=plt.cm.viridis(norm(al)), lw=0.9,
                ls="-" if captured else "--")
    t = np.linspace(0, 2 * np.pi, 400)
    ax.fill(rh * np.cos(t), rh * np.sin(t), color="black", zorder=5)
    if a == 0:
        ax.plot(3 * np.cos(t), 3 * np.sin(t), "r:", lw=1, label="photon sphere r = 3M")
    else:
        rpro = 2 * (1 + np.cos(2 / 3 * np.arccos(-a)))
        rret = 2 * (1 + np.cos(2 / 3 * np.arccos(a)))
        rstl = 2.0 
        ax.plot(rpro * np.cos(t), rpro * np.sin(t), color="orange", lw=1,
                label=f"prograde photon orbit r = {rpro:.2f}M")
        ax.plot(rret * np.cos(t), rret * np.sin(t), color="orange", lw=1,
                label=f"retrograde photon orbit r = {rret:.2f}M")
        ax.plot(rstl * np.cos(t), rstl * np.sin(t), color="orange", lw=1,
                label=f"stationary limit surface r = {rstl:.2f}M")
    ax.set_xlim(-rmax, rmax)
    ax.set_ylim(-rmax, rmax)
    ax.set_aspect("equal")
    ax.set_xlabel("x / M   (camera far away on the +x axis)")
    ax.set_ylabel("y / M")
    sm = plt.cm.ScalarMappable(norm=norm, cmap="viridis")
    plt.colorbar(sm, ax=ax, label="impact parameter alpha / M", shrink=0.8)
    ax.legend(loc="upper left", fontsize=8)
    ax.set_title(f"Rays traced back from the observer (a = {a})")
    return ax


def plot_rays_sideview(prefix, beta_center, beta_width, n_side, a=0.0,
                       rmax=15.0, disk=(None, 20.0), every=1, ax=None, nrfiles=1):
    """Rays seen from the side, crossing the equatorial disk (config 05_rays_sideview).

    Rays are coloured by their number of equatorial crossings, read from the
    EquatPasses file of the same run. Dots mark each crossing of the disk plane:
    that is where the ray picks up light. disk = (r_in, r_out) for the drawn disk;
    r_in = None means the horizon.
    """
    rays = load_rays(prefix, nrfiles)
    passes = load_values(prefix, "EquatPasses", nrfiles)
    rays = [r for r in rays if r[0] == 0]                       # one column is enough
    rays.sort(key=lambda r: r[1])
    rays = rays[::every]
    print("No of rays to be plotted:", len(rays))
    if ax is None:
        _, ax = plt.subplots(figsize=(8, 7))
    rh = _horizon(a)
    colors = {0: "lightgray", 1: "tab:blue", 2: "tab:orange", 3: "tab:red"}
    for i, j, traj in rays:
        n = int(abs(passes[(i, j)][0]))
        c = colors.get(n, "tab:purple")
        x, _, z = _cartesian(traj)
        ax.plot(x, z, color=c, lw=0.9)
        th = traj[:, 2] - np.pi / 2
        k = np.where(np.sign(th[:-1]) != np.sign(th[1:]))[0]
        k = k[traj[k, 1] > rh * 1.02]
        ax.plot(x[k], z[k], "o", color=c, ms=4, mec="k", mew=0.4, zorder=6)
    r_in = rh if disk[0] is None else disk[0]
    for s in (-1, 1):
        ax.plot([s * r_in, s * disk[1]], [0, 0], color="goldenrod", lw=4, alpha=0.5, zorder=1)
    t = np.linspace(0, 2 * np.pi, 400)
    ax.fill(rh * np.cos(t), rh * np.sin(t), color="black", zorder=5)
    for n, c in colors.items():
        ax.plot([], [], color=c, label=f"{n} crossing{'s' if n != 1 else ''}")
    ax.plot([], [], color="tab:purple", label="4 or more")
    ax.set_xlim(-rmax, rmax)
    ax.set_ylim(-rmax, rmax)
    ax.set_aspect("equal")
    ax.set_xlabel("x / M")
    ax.set_ylabel("z / M   (spin axis)")
    ax.legend(loc="upper left", fontsize=8)
    ax.set_title("Rays from the observer (upper right, far away) to the disk")
    return ax


# ---------------------------------------------------------------- subrings

def _imshow(ax, grid, width, title, vmin=None):
    g = np.where(grid > 0, grid, np.nan)
    vmax = np.nanmax(g)
    vmin = vmin if vmin is not None else vmax * 1e-4
    h = w2 = width / 2
    im = ax.imshow(g, origin="lower", extent=[-h, h, -w2, w2], cmap="afmhot",
                   norm=LogNorm(vmin=vmin, vmax=vmax))
    ax.set_facecolor("black")
    ax.set_title(title)
    ax.set_xlabel("alpha / M")
    ax.set_ylabel("beta / M")
    return im


def plot_subrings_by_passes(prefix, n_side, width, nrfiles=1, selections=(1, 2, 3)):
    """Quick view: full image, then only rays with exactly 1, 2, 3 crossings.

    Uses one run (03_subrings_all). Each panel shows the total intensity of the rays
    that cross the equator exactly n times, which picks out the lensing bands.
    """
    vals = load_values(prefix, "EquatorialEmission", nrfiles)
    inten = to_grid(vals, n_side, 0)
    npass = np.abs(to_grid(vals, n_side, 1))
    fig, axs = plt.subplots(1, len(selections) + 1, figsize=(4.5 * (len(selections) + 1), 4.5))
    vmin = np.nanmax(inten) * 1e-4
    _imshow(axs[0], inten, width, "All light (log scale)", vmin)
    for ax, n in zip(axs[1:], selections):
        _imshow(ax, np.where(npass == n, inten, 0), width,
                f"Rays with exactly {n} crossing{'s' if n > 1 else ''}", vmin)
    fig.tight_layout()
    return fig


def plot_subring_layers(prefixes, n_side, width, nrfiles=1):
    """Exact layers by subtraction.

    prefixes = ["Output/subrings_N1", "Output/subrings_N2", "Output/subrings_N3"]
    from runs with EquatPassUpperBound = 1, 2, 3. Layer n (n = 0 direct image,
    n = 1 first subring, ...) is I(N = n+1) - I(N = n). The runs must integrate the
    same pixels: the 03_subrings_* configs steer the mesh with the four-colour
    screen, which does not depend on EquatPassUpperBound.
    """
    runs = [load_values(p, "EquatorialEmission", nrfiles) for p in prefixes]
    common = set(runs[0])
    for r in runs[1:]:
        common &= set(r)
    layers = []
    prev = {k: 0.0 for k in common}
    for r in runs:
        layers.append({k: np.array([r[k][0] - prev[k]]) for k in common})
        prev = {k: r[k][0] for k in common}
    grids = [to_grid(l, n_side, 0) for l in layers]
    fig, axs = plt.subplots(1, len(grids), figsize=(4.5 * len(grids), 4.5))
    vmin = np.nanmax(grids[0]) * 1e-5
    for n, (ax, g) in enumerate(zip(np.atleast_1d(axs), grids)):
        _imshow(ax, g, width, ["n = 0: direct image", "n = 1 subring", "n = 2 subring",
                               f"n = {n} subring"][min(n, 3)], vmin)
    fig.tight_layout()
    return fig, grids


def plot_subring_lineout(grids, width, labels=None, row=None, ax=None):
    """Intensity along the horizontal line through the centre, log scale.

    grids is the list returned by plot_subring_layers (or any list of grids).
    """
    n_side = grids[0].shape[0]
    row = n_side // 2 if row is None else row
    x = np.linspace(-width / 2, width / 2, n_side)
    if ax is None:
        _, ax = plt.subplots(figsize=(9, 4))
    labels = labels or [f"n = {n}" for n in range(len(grids))]
    for g, lab in zip(grids, labels):
        y = np.where(g[row] > 0, g[row], np.nan)
        ax.semilogy(x, y, lw=1, label=lab)
    ax.set_xlabel("alpha / M (beta = 0)")
    ax.set_ylabel("intensity")
    ax.legend()
    ax.set_title("Each subring is a thinner, fainter copy of the one before")
    return ax


if __name__ == "__main__":
    # Example use, after running the configs in cfgs/ from the FOORT folder.
    # Ray diagrams (configs 04 and 05: SimpleSquareMesh with 400 pixels, so n_side = 20)
    plot_rays_topdown("Output/rays_topdown_schw", alpha_center=4.0, alpha_width=8.0, n_side=20)
    plot_rays_topdown("Output/rays_topdown_kerr", alpha_center=0.0, alpha_width=16.0,
                      n_side=20, a=0.94)
    plot_rays_sideview("Output/rays_sideview", beta_center=0.0, beta_width=16.0, n_side=20)

    # Subrings (configs 03: InitialPixels 10000, MaxSubdivide 5, so n_side = 99 * 16 + 1)
    N, W = 1585, 16.0
    plot_subrings_by_passes("Output/subrings_all", N, W, nrfiles=2)
    fig, grids = plot_subring_layers(
        ["Output/subrings_N1", "Output/subrings_N2", "Output/subrings_N3"], N, W, nrfiles=2)
    plot_subring_lineout(grids, W)
    plt.show()
