# Variable-Mass Rocket Simulation (C++20)

A C++20 console simulation that computes the 2D trajectory metrics, fuel consumption, expended fuel energy, and exact landing position of a rocket whose mass decreases over time as it burns fuel.

Instead of numerical time-stepping (`dt`), the simulation uses the **analytical (exact) integrals** derived from conservation of momentum and the Tsiolkovsky rocket equation, eliminating numerical approximation error.

## Features

- **Analytical Physics Engine:** Combines classical projectile motion along the vertical axis with variable-mass momentum conservation along the horizontal axis for exact results.
- **Safety Checks:**
  - Prevents invalid logarithm calculations when fuel is depleted before landing ($m_f \le 0$).
  - Guards against division by zero when the mass loss rate is zero ($\alpha = 0$), falling back to classical projectile range.
- **Modular Design:** Object-oriented `Rocket` class with a clean separation between header interface (`.hpp`) and implementation (`.cpp`).

## Project Structure

```text
.
├── CMakeLists.txt
├── include/
│   └── Rocket.hpp        # Rocket class declaration and public interface
└── src/
    ├── Rocket.cpp        # Physics equations and member function definitions
    └── main.cpp          # User input, validation, and formatted output
```

## Physical Model

The simulation neglects air resistance and assumes that rocket thrust acts exclusively along the horizontal ($+x$) axis while constant gravity ($g = 10.0\text{ m/s}^2$) acts along the vertical ($-y$) axis.

- **Instantaneous mass:** $m(t) = m_0 - \alpha t$
- **Flight time:** $t_f = \dfrac{2 v_0 \sin(\theta)}{g}$
- **Burned fuel and remaining mass:** $\Delta m = \alpha t_f$, $\quad m_f = m_0 - \Delta m$
- **Landing position ($\alpha > 0$):**
  $$x_f = v_{x0} t_f + v_e \left( t_f - \frac{m_f}{\alpha} \ln\left(\frac{m_0}{m_f}\right) \right)$$
- **Expended fuel energy:** $E_{\text{fuel}} = \dfrac{1}{2} \Delta m \, v_e^2$

## Requirements

- A C++20-compatible compiler (`clang++` or `g++`)
- CMake (optional, recommended)

## Build and Run

### Option 1: Using CMake (Recommended)

Run the following commands from the project root directory:

```bash
cmake -S . -B build
cmake --build build
./build/simulation
```

> **Note:** If the target name in `add_executable(...)` inside your `CMakeLists.txt` differs, replace `./build/simulation` with your target name.

### Option 2: Direct Compilation (`clang++` / `g++`)

To compile with a single command without CMake:

```bash
clang++ -std=c++20 -Wall -Wextra -Iinclude src/main.cpp src/Rocket.cpp -o rocket_sim
./rocket_sim
```

*(On Linux or with GCC, replace `clang++` with `g++`.)*

## Example Usage

When executed, the program prompts for 5 input parameters in order:

- `v0` : Initial launch speed (`m/s`)
- `thetaDeg` : Launch angle (`degrees`)
- `m0` : Initial mass (`kg`)
- `alpha` : Fuel burn / mass loss rate (`kg/s`)
- `ve` : Exhaust velocity relative to the rocket (`m/s`)

**Sample Input:** `v0 = 50`, `thetaDeg = 30`, `m0 = 10`, `alpha = 0.5`, `ve = 100`

**Expected Output:**
```text
Flight Time          : 5.00 s
Burned Fuel          : 2.50 kg
Remaining Mass       : 7.50 kg
Landing Position (x) : 284.98 m
Fuel Energy          : 12500.00 J
```