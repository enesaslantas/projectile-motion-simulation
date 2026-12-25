import csv
import os
import matplotlib.pyplot as plt

os.makedirs("figures", exist_ok=True)

t = []
x_guided = []
x_ballistic = []
y = []
vx = []
ax = []
mass = []

with open("data/trajectory.csv", "r") as f:
    reader = csv.DictReader(f)
    for row in reader:
        t.append(float(row["t"]))
        x_guided.append(float(row["x_guided"]))
        x_ballistic.append(float(row["x_ballistic"]))
        y.append(float(row["y"]))
        vx.append(float(row["vx"]))
        ax.append(float(row["ax"]))
        mass.append(float(row["mass"]))

plt.figure(figsize=(7, 4))
plt.plot(x_guided, y, label="With Thrust")
plt.plot(x_ballistic, y, linestyle="--", label="Without Thrust")
plt.title("Projectile Trajectory")
plt.xlabel("x (m)")
plt.ylabel("y (m)")
plt.ylim(bottom=0)
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig("figures/fig1_trajectory_comparison.png")
plt.close()

plt.figure(figsize=(10, 3.2))

plt.subplot(1, 3, 1)
plt.plot(t, mass)
plt.title("Mass")
plt.xlabel("t (s)")
plt.ylabel("m (kg)")
plt.grid(True)

plt.subplot(1, 3, 2)
plt.plot(t, ax)
plt.title("Horizontal Acceleration")
plt.xlabel("t (s)")
plt.ylabel("ax (m/s^2)")
plt.grid(True)

plt.subplot(1, 3, 3)
plt.plot(t, vx)
plt.title("Horizontal Velocity")
plt.xlabel("t (s)")
plt.ylabel("vx (m/s)")
plt.grid(True)

plt.tight_layout()
plt.savefig("figures/fig2_kinematics_mass.png")
plt.close()

n = []
abs_error = []

with open("data/simpson_convergence.csv", "r") as f:
    reader = csv.DictReader(f)
    for row in reader:
        n.append(int(row["n"]))
        abs_error.append(float(row["abs_error"]))

plt.figure(figsize=(7, 4))
plt.plot(n, abs_error)
plt.yscale("log")
plt.title("Simpson 1/3 Error vs n")
plt.xlabel("n")
plt.ylabel("Absolute Error (m)")
plt.grid(True)
plt.tight_layout()
plt.savefig("figures/fig3_simpson_convergence.png")
plt.close()