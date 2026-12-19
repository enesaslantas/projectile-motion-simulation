#pragma once

class Rocket{
    private:
        double v0_;             // initial velocity
        double thetaDeg_;       // launch angle
        double m0_;             // initial mass
        double alpha_;          // mass loss rate
        double ve_;             // exhaust output velocity
        double thetaRad() const;

    public:
        Rocket(double v0, double thetaDeg, double m0, double alpha, double ve);

        double flightTime() const;
        double burnedFuel() const;
        double remainingMass() const;
        bool hasEnoughFuel() const;
        double landingX() const;
        double fuelEnergy() const;
};