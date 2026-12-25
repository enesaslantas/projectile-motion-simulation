#include "Rocket.hpp"

#include <array>
#include <filesystem>
#include <iomanip>
#include <iostream>

int main() {
    std::cout << "====================================================================\n";
    std::cout << "       Variable-Mass Guided Projectile Simulation (C++20)           \n";
    std::cout << "====================================================================\n\n";

    ProjectileParams params{};

    std::cout << "--- INPUTS ---\n";
    std::cout << "Initial velocity v0 (m/s)        : ";
    std::cin >> params.v0;
    std::cout << "Launch angle theta (deg)         : ";
    std::cin >> params.thetaDeg;
    std::cout << "Initial mass m0 (kg)             : ";
    std::cin >> params.m0;
    std::cout << "Mass-loss rate alpha (kg/s)      : ";
    std::cin >> params.alpha;
    std::cout << "Exhaust velocity ve (m/s)        : ";
    std::cin >> params.ve;

    Rocket rocket(params);

    if (!rocket.isValidInput()) {
        std::cerr << "\n[Error] Invalid physical input parameters.\n";
        std::cerr << "Ensure v0 > 0, 0 < theta < 180, m0 > 0, alpha >= 0, ve >= 0.\n";
        return 1;
    }

    if (!rocket.hasEnoughFuel()) {
        std::cerr << "\n[Error] Fuel is exhausted before impact (m(tf) <= 0).\n";
        std::cerr << "Remaining mass at tf: " << std::fixed << std::setprecision(2)
                  << rocket.remainingMass() << " kg\n";
        return 1;
    }

    const double tf = rocket.flightTime();
    const double exactX = rocket.landingX();
    const double ballisticX = rocket.ballisticLandingX();

    std::cout << "\n--- ANALYTICAL RESULTS ---\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Flight time (tf)                 : " << tf << " s\n";
    std::cout << "Maximum height (ymax)            : " << rocket.maxHeight() << " m\n";
    std::cout << "Total fuel burned (Delta m)      : " << rocket.burnedFuel() << " kg\n";
    std::cout << "Remaining mass m(tf)             : " << rocket.remainingMass() << " kg\n";
    std::cout << "Final horizontal speed vx(tf)    : " << rocket.horizontalVelocity(tf) << " m/s\n";
    std::cout << "Ballistic range (no thrust)      : (" << ballisticX << ", 0.00) m\n";
    std::cout << "Exact landing coordinates (xf,y) : (" << exactX << ", 0.00) m\n";
    std::cout << "Thrust range gain (Delta x)      : +" << (exactX - ballisticX) << " m\n";
    std::cout << "Total fuel energy spent (E_fuel) : " << rocket.fuelEnergy() << " J\n";

    std::cout << "\n--- SIMPSON 1/3 NUMERICAL INTEGRATION COMPARISON ---\n";
    std::cout << "Analytical x_f: " << std::fixed << std::setprecision(6) << exactX << " m\n\n";

    std::cout << std::left
              << std::setw(8)  << "n"
              << std::setw(18) << "Simpson x_f (m)"
              << std::setw(18) << "Abs Error (m)"
              << "Rel Error (%)\n";
    std::cout << "------------------------------------------------------------\n";

    const std::array<int, 3> requiredN = {4, 10, 100};
    for (int n : requiredN) {
        const SimpsonResult res = rocket.evaluateSimpson(n);
        std::cout << std::left << std::setw(8) << res.n
                  << std::fixed << std::setprecision(6) << std::setw(18) << res.approxX
                  << std::scientific << std::setprecision(4) << std::setw(18) << res.absError
                  << std::scientific << std::setprecision(4) << res.relError << "\n";
    }

    // Export smooth datasets for matplotlib visualization
    std::filesystem::create_directories("data");
    const bool trajOk = exportTrajectoryCSV(rocket, "data/trajectory.csv", 300);
    const bool simpOk = exportSimpsonConvergenceCSV(rocket, "data/simpson_convergence.csv", 200);

    std::cout << "\n--- DATA EXPORT ---\n";
    if (trajOk && simpOk) {
        std::cout << "Saved: data/trajectory.csv (300 smooth time steps)\n";
        std::cout << "Saved: data/simpson_convergence.csv (n = 2..200, step 2)\n";
    } else {
        std::cerr << "[Warning] Could not write CSV output files.\n";
    }

    std::cout << "====================================================================\n";
    return 0;
}
