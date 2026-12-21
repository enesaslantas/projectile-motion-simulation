#include "Rocket.hpp"
#include <iostream>
#include <iomanip>


int main(){
    std::cout << "-------------------------------- Simulation has been started. --------------------------------\n";
    
    // INPUTS
    
    std::cout << "-------------------------------- INPUTS --------------------------------\n";

    double v0;
    std::cout << "enter a value for INITIAL VELOCITY (m/s): ";
    std::cin >> v0;
    double thetaDeg;
    std::cout << "enter a value for THETA DEGREE: ";
    std::cin >> thetaDeg;
    double m0;
    std::cout << "enter a value for INITIAL MASS (kg): ";
    std::cin >> m0;
    double alpha;
    std::cout << "enter a value for ALPHA (mass loss rate): ";
    std::cin >> alpha;
    double ve;
    std::cout << "enter a value for EXHAUST OUTPUT VELOCITY (m/s): ";
    std::cin >> ve;

    Rocket rocket(v0, thetaDeg, m0, alpha, ve);

    if(rocket.hasEnoughFuel() == 0){
        std::cout << "Fuel has been finished before the landing.";
        std::cout << "-------------------------------- Simulation has been ended. --------------------------------\n";
        return 1;
    }

    // OUTPUTS

    std::cout << "-------------------------------- OUTPUTS --------------------------------\n";

    std::cout << std::fixed << "Flight time (s): " << rocket.flightTime() << std::endl;
    std::cout << std::fixed << "Burned fuel (kg): " << rocket.burnedFuel() << std::endl;
    std::cout << std::fixed << "Remaining mass (kg): " << rocket.remainingMass() << std::endl;
    std::cout << std::fixed << "Landing point, horizontal range (x): " << rocket.landingX() << std::endl;
    std::cout << std::fixed << "Fuel energy consumed (J): " << rocket.fuelEnergy() << std::endl;
    std::cout << "-------------------------------- Simulation has been ended. --------------------------------\n";
}