# Analytical and Numerical Analysis of a Variable-Mass Guided Projectile with Horizontal Propulsion

**Language & Toolchain:** C++20, CMake (≥ 3.20), Python 3 (`matplotlib`)

---

## Abstract

This repository presents a theoretical, numerical, and computational study of a two-dimensional variable-mass guided projectile subject to constant downward gravitational acceleration and constant-rate horizontal propulsion. Neglecting aerodynamic drag, the equations of motion are decoupled into independent vertical and horizontal components. Using Newton's second and third laws alongside an energy balance on the projectile–exhaust system, closed-form expressions are derived for the time of flight $t_f$, instantaneous horizontal velocity $v_x(t)$, landing position $x_f$, and total propulsive fuel energy $E_{\text{fuel}}$.

The analytical model is implemented in a modular C++20 simulation and verified independently via composite Simpson's 1/3 numerical integration across $n \in \{4, 10, 100\}$ (and an extended sweep up to $n = 200$). For the assigned benchmark parameters of **Group G** ($v_0 = 50\text{ m/s}$, $\theta = 36.87^\circ$, $m_0 = 18\text{ kg}$, $\alpha = 1.5\text{ kg/s}$, $v_e = 18\text{ m/s}$, $g = 10\text{ m/s}^2$), the projectile achieves a flight time of $6.00\text{ s}$, a maximum altitude of $45.00\text{ m}$, a landing coordinate of $(273.14,\; 0.00)\text{ m}$ ($+33.14\text{ m}$ beyond the unpowered ballistic range), and a total spent fuel energy of $1458.00\text{ J}$. Composite Simpson's 1/3 integration confirms fourth-order $\mathcal{O}(n^{-4})$ convergence, reducing absolute error from $3.76 \times 10^{-3}\text{ m}$ at $n = 4$ to $1.05 \times 10^{-8}\text{ m}$ at $n = 100$.

**Keywords:** *Variable-mass mechanics, Newtonian propulsion, Tsiolkovsky rocket equation, Energy balance, Simpson's 1/3 rule, C++20 scientific computing.*

---

## 1. Physical Model and Assumptions

A guided projectile of initial mass $m_0$ is launched from the origin $(0, 0)$ at $t = 0$ with initial speed $v_0$ at elevation angle $\theta$ above flat ground ($y = 0$). During flight, fuel is consumed at a constant mass-loss rate $\alpha$, yielding a linear instantaneous mass profile:

$$m(t) = m_0 - \alpha t$$

The mathematical formulation is governed by the following assumptions:

1. Aerodynamic drag and wind disturbances are neglected.
2. Gravitational acceleration is uniform and constant at $g = 10\text{ m/s}^2$ in the $-y$ direction.
3. Exhaust gas is expelled purely horizontally in the $-x$ direction at a constant speed $v_e$ relative to the projectile.
4. Mechanical conversion efficiency of the propulsion system is ideal ($100\%$).
5. Fuel is not exhausted prior to ground impact, requiring $m(t_f) > 0$.

---

## 2. Mathematical Formulation

Decomposing the initial velocity vector at $t = 0$ yields $v_{x0} = v_0 \cos\theta$ and $v_{y0} = v_0 \sin\theta$. Because gravity acts exclusively along $-y$ and propulsion exclusively along $+x$, the two coordinate axes are decoupled.

### 2.1 Vertical Kinematics

With no vertical thrust component, Newton's second law along the $y$-axis gives:

$$m(t)\frac{dv_y}{dt} = -m(t)g \implies \frac{dv_y}{dt} = -g$$

Since $m(t) > 0$ cancels, mass depletion does not alter vertical acceleration. Integrating twice with $v_y(0) = v_{y0}$ and $y(0) = 0$ gives the altitude $y(t) = v_{y0}t - \frac{1}{2}gt^2$, from which the apex time, maximum altitude, and total time of flight follow directly:

$$t_{\max} = \frac{v_{y0}}{g}, \qquad y_{\max} = \frac{v_{y0}^2}{2g}, \qquad t_f = \frac{2 v_0 \sin\theta}{g}$$

The total burned fuel mass and remaining mass at impact are $\Delta m = \alpha t_f$ and $m(t_f) = m_0 - \alpha t_f > 0$.

### 2.2 Horizontal Dynamics (Newtonian Formulation)

During an infinitesimal interval $dt$, a positive fuel mass $dm = \alpha\,dt$ is expelled backward at speed $v_e$ relative to the projectile. Its velocity relative to the ground shifts from $v_x$ to $(v_x - v_e)$, yielding $\Delta v_{\text{gas}} = -v_e$. By Newton's second and third laws, the reaction thrust force acting on the projectile in the $+x$ direction is constant:

$$F_{\text{thrust}} = -dm\frac{\Delta v_{\text{gas}}}{dt} = \alpha v_e$$

Applying Newton's second law to the instantaneous mass $m(t) = m_0 - \alpha t$ gives the governing horizontal differential equation:

$$m(t)\frac{dv_x}{dt} = \alpha v_e \implies a_x(t) = \frac{dv_x}{dt} = \frac{\alpha v_e}{m_0 - \alpha t}$$

Multiplying by $dt$ and substituting $dm = \alpha\,dt$ recovers the momentum-conservation identity $m\,dv_x = v_e\,dm$.

### 2.3 Propulsive Fuel Energy Balance

At $100\%$ mechanical conversion efficiency, the fuel energy $dE_{\text{fuel}}$ expended over $dt$ equals the net change in horizontal kinetic energy of the projectile–exhaust system:

$$dK_{\text{total}} = \frac{1}{2}(m - dm)(v_x + dv_x)^2 + \frac{1}{2}dm(v_x - v_e)^2 - \frac{1}{2}mv_x^2$$

Expanding and neglecting second-order differentials ($dv_x^2$, $dm\,dv_x$) yields:

$$dK_{\text{total}} = v_x\underbrace{(m\,dv_x - v_e\,dm)}_{=\,0} + \frac{1}{2}v_e^2\,dm = \frac{1}{2}v_e^2\,dm$$

Because $m\,dv_x = v_e\,dm$, the ground-frame velocity cancels completely. Integrating over the burned fuel mass $\Delta m$ gives:

$$E_{\text{fuel}} = \int_0^{\Delta m} \frac{1}{2}v_e^2\,dm = \frac{1}{2}\Delta m\, v_e^2$$

### 2.4 Closed-Form Analytical Integration

Integrating $a_x(t)$ from $\tau = 0$ to $\tau = t$ via the substitution $u = m_0 - \alpha\tau$ yields the Tsiolkovsky horizontal velocity profile:

$$v_x(t) = v_{x0} + v_e \ln\!\left(\frac{m_0}{m_0 - \alpha t}\right)$$

Integrating $v_x(\tau)$ a second time from $\tau = 0$ to $\tau = t$ using integration by parts ($\int \ln u\,du = u\ln u - u$) yields the closed-form horizontal position:

$$x(t) = v_{x0}t + v_e\left[t - \frac{m(t)}{\alpha}\ln\!\left(\frac{m_0}{m(t)}\right)\right]$$

Evaluating at $t = t_f$ produces the exact landing range $x_f = x(t_f)$. In the unpowered limit $\alpha \to 0$, the propulsion bracket vanishes and reduces to the classical ballistic range $x_{\text{ballistic}} = v_{x0}t_f$; the C++ implementation handles $\alpha = 0$ explicitly to prevent floating-point $0/0$ indeterminacy.

---

## 3. Numerical Verification (Composite Simpson's 1/3 Rule)

To verify the closed-form position integral independently, $x_f = \int_0^{t_f} v_x(t)\,dt$ is approximated numerically in C++ using composite Simpson's 1/3 rule over an even number $n$ of equal subintervals of width $h = t_f / n$ ($t_i = i \cdot h$):

$$x_f \approx \frac{h}{3}\left[v_x(t_0) + 4\sum_{\substack{i=1 \\ i\text{ odd}}}^{n-1} v_x(t_i) + 2\sum_{\substack{i=2 \\ i\text{ even}}}^{n-2} v_x(t_i) + v_x(t_n)\right]$$

Because $v_x(t)$ is smooth on $[0, t_f]$ with $m(t_f) > 0$, the global truncation error scales as:

$$E_S = -\frac{t_f h^4}{180}\,v_x^{(4)}(\xi) = \mathcal{O}(n^{-4})$$

Thus, increasing $n$ by a factor of $10$ reduces integration error by approximately $10^4$.

---

## 4. Benchmark Results (Group G)

### 4.1 Assigned Parameters

| Parameter | Symbol | Value | Unit |
| :--- | :---: | :---: | :---: |
| Initial launch speed | $v_0$ | $50$ | $\text{m/s}$ |
| Launch angle | $\theta$ | $36.87$ ($\sin\theta = 0.6,\; \cos\theta = 0.8$) | $\text{deg}$ |
| Initial mass | $m_0$ | $18$ | $\text{kg}$ |
| Mass-loss rate | $\alpha$ | $1.5$ | $\text{kg/s}$ |
| Relative exhaust speed | $v_e$ | $18$ | $\text{m/s}$ |
| Gravitational acceleration | $g$ | $10$ | $\text{m/s}^2$ |

### 4.2 Analytical vs. C++ Simulation Outputs

| Quantity | Symbol | Exact ($3\text{–}4\text{–}5$ Triangle) | C++ Output ($\theta = 36.87^\circ$) |
| :--- | :---: | :---: | :---: |
| Time of flight | $t_f$ | $6.000000\text{ s}$ | $6.000014\text{ s}$ ($6.00\text{ s}$) |
| Maximum altitude | $y_{\max}$ | $45.000000\text{ m}$ | $45.000214\text{ m}$ ($45.00\text{ m}$) |
| Total burned fuel | $\Delta m$ | $9.000000\text{ kg}$ | $9.000021\text{ kg}$ ($9.00\text{ kg}$) |
| Remaining mass at impact | $m(t_f)$ | $9.000000\text{ kg}$ | $8.999979\text{ kg}$ ($9.00\text{ kg}$) |
| Impact horizontal speed | $v_x(t_f)$ | $52.476649\text{ m/s}$ | $52.476639\text{ m/s}$ ($52.48\text{ m/s}$) |
| Ballistic range ($\alpha = 0$) | $(x_{\text{ballistic}}, 0)$ | $(240.00,\; 0.00)\text{ m}$ | $(240.00,\; 0.00)\text{ m}$ |
| **Exact landing coordinates** | **$(x_f, 0)$** | **$(273.14,\; 0.00)\text{ m}$** (`273.140104`) | **$(273.14,\; 0.00)\text{ m}$** (`273.140533`) |
| Thrust range gain | $\Delta x$ | $+33.14\text{ m}$ ($+13.81\%$) | $+33.14\text{ m}$ ($+13.81\%$) |
| **Propulsive fuel energy** | **$E_{\text{fuel}}$** | **$1458.00\text{ J}$** | **$1458.00\text{ J}$** (`1458.0035`) |

*Note:* The $4.3 \times 10^{-4}\text{ m}$ discrepancy between hand evaluation and floating-point C++ arises solely from $\arcsin(0.6) \approx 36.869898^\circ$ versus the rounded input $\theta = 36.87^\circ$.

### 4.3 Simpson's 1/3 Convergence Benchmarks

Compared against the analytical landing position $x_f = 273.140533\text{ m}$ ($\theta = 36.87^\circ$):

| Subintervals ($n$) | Step Size $h$ (s) | Simpson $x_f$ (m) | Absolute Error (m) | Relative Error (%) |
| :---: | :---: | :---: | :---: | :---: |
| $2$ | $3.0000$ | `273.190188` | `4.9655e-02` | `1.8179e-02` |
| **$4$** | **$1.5000$** | **`273.144291`** | **`3.7583e-03`** | **`1.3760e-03`** |
| **$10$** | **$0.6000$** | **`273.140636`** | **`1.0339e-04`** | **`3.7853e-05`** |
| **$100$** | **$0.0600$** | **`273.140533`** | **`1.0499e-08`** | **`3.8437e-09`** |
| $200$ | $0.0300$ | `273.140533` | `6.5631e-10` | `2.4028e-10` |

### 4.4 Visualizations

| Guided vs. Ballistic Trajectory | Simpson's 1/3 Error Convergence |
| :---: | :---: |
| ![Projectile Trajectory](figures/fig1_trajectory_comparison.png) | ![Simpson Error](figures/fig3_simpson_convergence.png) |

![Mass and Horizontal Kinematics](figures/fig2_kinematics_mass.png)

Because fuel consumption removes $50\%$ of the initial mass ($18.0\text{ kg} \to 9.0\text{ kg}$) while thrust remains fixed at $27.0\text{ N}$, horizontal acceleration doubles nonlinearly from $1.50\text{ m/s}^2$ at launch to $3.00\text{ m/s}^2$ at impact, producing an asymmetric trajectory that travels $127.40\text{ m}$ during ascent and $145.74\text{ m}$ during descent.

---

## 5. Software Architecture

The simulation is organized as a modular C++20/CMake codebase separating physics logic, data structures, console I/O, and visualization:

```text
modular-project/
├── CMakeLists.txt                     # C++20 CMake build configuration
├── include/
│   └── Rocket.hpp                     # ProjectileParams, SimpsonResult structs, Rocket class & CSV API
├── src/
│   ├── Rocket.cpp                     # Analytical physics, input/fuel guards, Simpson 1/3, CSV export
│   └── main.cpp                       # CLI interface, formatted results, benchmark table
├── scripts/
│   └── plot_results.py                # Matplotlib script reading CSV exports
├── data/
│   ├── trajectory.csv                 # 300-step flight state export (t, x, y, vx, ax, mass)
│   └── simpson_convergence.csv        # Simpson error sweep (n = 2..200, step 2)
└── figures/
    ├── fig1_trajectory_comparison.png
    ├── fig2_kinematics_mass.png
    └── fig3_simpson_convergence.png
```

Key design choices include encapsulating user parameters inside `struct ProjectileParams`, returning integration diagnostics via `struct SimpsonResult`, enforcing physical domain and fuel-sufficiency checks (`isValidInput()`, `hasEnoughFuel()`) prior to evaluation, and explicitly guarding $\alpha = 0$ to preserve numerical stability.

---

## 6. Build and Reproduction

### Prerequisites
* C++20-compatible compiler (`clang++` or `g++`)
* CMake $\ge 3.20$
* Python 3 with `matplotlib` (optional, for regenerating plots)

### Compilation and Execution (macOS / Linux)

```bash
cmake -S . -B build
cmake --build build
./build/simulation
```

Enter the Group G parameters when prompted (`50`, `36.87`, `18`, `1.5`, `18`):

```text
--- ANALYTICAL RESULTS ---
Flight time (tf)                 : 6.00 s
Maximum height (ymax)            : 45.00 m
Total fuel burned (Delta m)      : 9.00 kg
Remaining mass m(tf)             : 9.00 kg
Final horizontal speed vx(tf)    : 52.48 m/s
Ballistic range (no thrust)      : (240.00, 0.00) m
Exact landing coordinates (xf,y) : (273.14, 0.00) m
Thrust range gain (Delta x)      : +33.14 m
Total fuel energy spent (E_fuel) : 1458.00 J

--- SIMPSON 1/3 NUMERICAL INTEGRATION COMPARISON ---
Analytical x_f: 273.140533 m

n       Simpson x_f (m)   Abs Error (m)     Rel Error (%)
------------------------------------------------------------
4       273.144291        3.7583e-03        1.3760e-03
10      273.140636        1.0339e-04        3.7853e-05
100     273.140533        1.0499e-08        3.8437e-09
```

### Regenerating Plots

```bash
python3 scripts/plot_results.py
```

---

## 7. Limitations and Future Work

The analytical solution relies on zero aerodynamic drag, constant gravity, purely horizontal thrust alignment, and $100\%$ propulsion efficiency. Introducing quadratic aerodynamic drag ($\vec{F}_{\text{drag}} \propto -|\vec{v}|\vec{v}$) couples the horizontal and vertical differential equations and eliminates closed-form integration. Future extensions can pair the existing Newtonian force formulation ($\vec{a} = \sum \vec{F} / m(t)$) with a time-stepping ODE integrator such as fourth-order Runge–Kutta (RK4) to simulate atmospheric drag, altitude-dependent air density, and thrust-vector alignment.

---

## 8. References

1. H. D. Young and R. A. Freedman, *University Physics with Modern Physics*, 15th ed. Harlow, UK: Pearson Education, 2020.
2. J. Stewart, *Calculus: Early Transcendentals*, 8th ed. Boston, MA: Cengage Learning, 2016.
3. B. Stroustrup, *A Tour of C++*, 3rd ed. Boston, MA: Addison-Wesley Professional, 2022.