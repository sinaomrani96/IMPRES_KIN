from pathlib import Path

from scipy.io import netcdf_file
import numpy as np


PATH = str(Path(__file__).with_name("halite_event.e"))


def decode_names(chars):
    return [b"".join(row).decode(errors="ignore").rstrip("\x00 ") for row in chars]


with netcdf_file(PATH, "r", mmap=False) as exo:
    time = exo.variables["time_whole"][:].copy()
    x = exo.variables["coordx"][:].copy()
    y = exo.variables["coordy"][:].copy()
    conn = exo.variables["connect1"][:].copy().astype(int) - 1
    centers_x = x[conn].mean(axis=1)
    centers_y = y[conn].mean(axis=1)

    nodal_names = decode_names(exo.variables["name_nod_var"][:])
    elem_names = decode_names(exo.variables["name_elem_var"][:])

    nodal = {
        name: exo.variables[f"vals_nod_var{i + 1}"][:].copy()
        for i, name in enumerate(nodal_names)
    }
    elem = {
        name: exo.variables[f"vals_elem_var{i + 1}eb1"][:].copy()
        for i, name in enumerate(elem_names)
    }


# Take the lower row only. The two y rows should be symmetric apart from the
# slight truncation of the source line at the top boundary.
row = np.where(centers_y < 5.0)[0]
row = row[np.argsort(centers_x[row])]


def elem_average(nodal_history):
    return nodal_history[:, conn].mean(axis=2)


solid = elem_average(nodal["solid_salt"])
xsalt = elem_average(nodal["xsalt"])
sat_gas = elem_average(nodal["sat_gas"])
yh2o = elem_average(nodal["yh2o"])


def print_snapshot(target):
    it = int(np.argmin(abs(time - target)))
    print(f"\nSNAPSHOT requested={target:.0f} actual={time[it]:.0f} index={it}")
    print("cell x c_halite solid_salt poro perm sat_gas sat_liq xsalt yh2o")
    for cell_no, e in enumerate(row, 1):
        print(
            f"{cell_no:2d} {centers_x[e]:.3f} "
            f"{elem['c_halite'][it,e]:.9g} {solid[it,e]:.9g} "
            f"{elem['poro'][it,e]:.9g} {elem['perm'][it,e]:.9g} "
            f"{sat_gas[it,e]:.9g} {elem['sat_liq'][it,e]:.9g} "
            f"{xsalt[it,e]:.9g} {yh2o[it,e]:.9g}"
        )


for target in (1.50e6, 1.55e6, 1.60e6, 1.61e6, 1.62e6, 1.63e6, 1.64e6, 1.65e6):
    print_snapshot(target)


print("\nHISTORY near event for first ten radial cells")
print("time " + " ".join(f"c{j}_x{centers_x[e]:.2f}" for j, e in enumerate(row, 1)))
event = np.where((time >= 1.50e6) & (time <= 1.65e6))[0]
for it in event:
    values = " ".join(f"{elem['c_halite'][it,e]:.8g}" for e in row)
    print(f"{time[it]:.0f} {values}")


print("\nINFERRED dc_halite/dt near event")
print("time " + " ".join(f"c{j}" for j in range(1, len(row) + 1)))
for it in event:
    if it == 0:
        continue
    dt = time[it] - time[it - 1]
    rates = (elem["c_halite"][it, row] - elem["c_halite"][it - 1, row]) / dt
    print(f"{time[it]:.0f} " + " ".join(f"{v:.8g}" for v in rates))
