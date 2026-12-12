//
// Created by Michael Adeyelure on 12/12/2026.
//

#ifndef EXCELLENT_ELECTROSTATICS_PARTICLES_H
#define EXCELLENT_ELECTROSTATICS_PARTICLES_H

#include <cmath>
#include <vector>

struct Particles {
    std::vector<double> x, y, charge, mass;
    std::vector<double> vx, vy;
    std::vector<bool> fixed, alive;
};

#endif // EXCELLENT_ELECTROSTATICS_PARTICLES_H
