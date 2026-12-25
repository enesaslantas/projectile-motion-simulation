#pragma once

#include <string>

struct ProjectileParams {
    double v0;       // Initial launch speed (m/s)
    double thetaDeg; // Launch angle (degrees)
    double m0;       // Initial mass (kg)
    double alpha;    // Constant mass-loss rate (kg/s)
    double ve;       // Exhaust speed relative to projectile (m/s)
};

struct SimpsonResult {
    int n;           // Number of subintervals (must be positive and even)
    double approxX;  // Numerical landing position via Simpson 1/3 (m)
    double absError; // Absolute error |approxX - exactX| (m)
    double relError; // Relative error (%)
};

class Rocket {
private:
    ProjectileParams params_;

    double thetaRad() const;

public:
    explicit Rocket(const ProjectileParams& params);

    bool isValidInput() const;
    bool hasEnoughFuel() const;

    double flightTime() const;
    double maxHeight() const;
    double burnedFuel() const;
    double remainingMass() const;
    double fuelEnergy() const;

    double massAt(double t) const;
    double horizontalAcceleration(double t) const;
    double horizontalVelocity(double t) const;
    double horizontalPosition(double t) const;
    double verticalPosition(double t) const;

    double ballisticLandingX() const;
    double landingX() const;

    double landingXSimpson(int n) const;
    SimpsonResult evaluateSimpson(int n) const;
};

// Free helper functions for CSV data export
bool exportTrajectoryCSV(const Rocket& rocket, const std::string& filepath, int samples = 300);
bool exportSimpsonConvergenceCSV(const Rocket& rocket, const std::string& filepath, int maxN = 200);
