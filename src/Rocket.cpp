#include "Rocket.hpp"
#include <cmath>

constexpr double gravity = 10.0;
constexpr double pi = 3.14159265358979323846;

Rocket::Rocket(double v0, double thetaDeg, double m0, double alpha, double ve):
    v0_(v0), thetaDeg_(thetaDeg),m0_(m0), alpha_(alpha), ve_(ve) {}

double Rocket::thetaRad() const {
    return thetaDeg_ * pi / 180.0;
}

double Rocket::flightTime() const {
    return (2.0 * v0_ * std::sin(thetaRad())) / gravity;
}

double Rocket::burnedFuel() const {
    return alpha_ * flightTime();
}

double Rocket::remainingMass() const {
    return m0_ - burnedFuel();
}

bool Rocket::hasEnoughFuel() const {
    return remainingMass() > 0.0;
}

double Rocket::fuelEnergy() const {
    
}