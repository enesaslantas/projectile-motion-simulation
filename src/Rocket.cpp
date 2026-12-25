#include "Rocket.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>

constexpr double gravity = 10.0;
constexpr double pi = 3.14159265358979323846;

Rocket::Rocket(const ProjectileParams& params) : params_(params) {}

double Rocket::thetaRad() const {
    return params_.thetaDeg * pi / 180.0;
}

bool Rocket::isValidInput() const {
    return params_.v0 > 0.0 &&
           params_.thetaDeg > 0.0 &&
           params_.thetaDeg < 180.0 &&
           params_.m0 > 0.0 &&
           params_.alpha >= 0.0 &&
           params_.ve >= 0.0;
}

double Rocket::flightTime() const {
    return (2.0 * params_.v0 * std::sin(thetaRad())) / gravity;
}

double Rocket::maxHeight() const {
    const double vy0 = params_.v0 * std::sin(thetaRad());
    return (vy0 * vy0) / (2.0 * gravity);
}

double Rocket::burnedFuel() const {
    return params_.alpha * flightTime();
}

double Rocket::remainingMass() const {
    return params_.m0 - burnedFuel();
}

bool Rocket::hasEnoughFuel() const {
    return remainingMass() > 0.0;
}

double Rocket::fuelEnergy() const {
    return 0.5 * burnedFuel() * (params_.ve * params_.ve);
}

double Rocket::massAt(double t) const {
    return params_.m0 - params_.alpha * t;
}

double Rocket::horizontalAcceleration(double t) const {
    if (params_.alpha == 0.0) {
        return 0.0;
    }
    return (params_.alpha * params_.ve) / massAt(t);
}

double Rocket::horizontalVelocity(double t) const {
    const double vx0 = params_.v0 * std::cos(thetaRad());
    if (params_.alpha == 0.0) {
        return vx0;
    }
    return vx0 + params_.ve * std::log(params_.m0 / massAt(t));
}

double Rocket::horizontalPosition(double t) const {
    const double vx0 = params_.v0 * std::cos(thetaRad());
    if (params_.alpha == 0.0) {
        return vx0 * t;
    }
    const double mt = massAt(t);
    return vx0 * t + params_.ve * (t - (mt / params_.alpha) * std::log(params_.m0 / mt));
}

double Rocket::verticalPosition(double t) const {
    const double vy0 = params_.v0 * std::sin(thetaRad());
    return vy0 * t - 0.5 * gravity * t * t;
}

double Rocket::ballisticLandingX() const {
    return params_.v0 * std::cos(thetaRad()) * flightTime();
}

double Rocket::landingX() const {
    return horizontalPosition(flightTime());
}

double Rocket::landingXSimpson(int n) const {
    if (n <= 0 || n % 2 != 0) {
        return 0.0;
    }

    const double tf = flightTime();
    const double h = tf / static_cast<double>(n);

    // Endpoints have weight 1
    double sum = horizontalVelocity(0.0) + horizontalVelocity(tf);

    // Interior points: odd indices have weight 4, even indices have weight 2
    for (int i = 1; i < n; ++i) {
        const double t = i * h;
        const double weight = (i % 2 == 1) ? 4.0 : 2.0;
        sum += weight * horizontalVelocity(t);
    }

    return (h / 3.0) * sum;
}

SimpsonResult Rocket::evaluateSimpson(int n) const {
    const double exactX = landingX();
    const double approxX = landingXSimpson(n);
    const double absError = std::abs(approxX - exactX);
    const double relError = (exactX != 0.0) ? (absError / std::abs(exactX)) * 100.0 : 0.0;

    return SimpsonResult{n, approxX, absError, relError};
}

bool exportTrajectoryCSV(const Rocket& rocket, const std::string& filepath, int samples) {
    if (samples < 2) {
        return false;
    }

    std::ofstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    const double tf = rocket.flightTime();
    const double vx0 = rocket.ballisticLandingX() / tf;

    file << "t,x_guided,x_ballistic,y,vx,ax,mass\n";
    file << std::fixed << std::setprecision(10);

    for (int i = 0; i <= samples; ++i) {
        const double t = tf * static_cast<double>(i) / static_cast<double>(samples);
        const double y = (i == samples) ? 0.0 : rocket.verticalPosition(t);

        file << t << ","
             << rocket.horizontalPosition(t) << ","
             << (vx0 * t) << ","
             << y << ","
             << rocket.horizontalVelocity(t) << ","
             << rocket.horizontalAcceleration(t) << ","
             << rocket.massAt(t) << "\n";
    }

    return true;
}

bool exportSimpsonConvergenceCSV(const Rocket& rocket, const std::string& filepath, int maxN) {
    if (maxN < 2) {
        return false;
    }

    std::ofstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    const double exactX = rocket.landingX();
    file << "n,simpson_x,analytical_x,abs_error,rel_error\n";
    file << std::setprecision(15);

    for (int n = 2; n <= maxN; n += 2) {
        const SimpsonResult res = rocket.evaluateSimpson(n);
        file << res.n << ","
             << res.approxX << ","
             << exactX << ","
             << res.absError << ","
             << res.relError << "\n";
    }

    return true;
}
