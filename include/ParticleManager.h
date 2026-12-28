//
// Created by Michael Adeyelure on 12/12/2026.
//

#ifndef EXCELLENT_ELECTROSTATICS_PARTICLESYSTEM_H
#define EXCELLENT_ELECTROSTATICS_PARTICLESYSTEM_H

#include "Particles.h"
#include <cstddef>
#include <string>

class ParticleManager {
private:
    std::vector<std::size_t> free_indices;

public:
    Particles particles;

    bool make_particle(double x, double y, double charge = 0, double mass = 1, double vx = 0,
                       double vy = 0, bool fixed = false);
    bool destroy_particle(std::size_t index);
    bool update(double dt);

    std::string print_particle_info(std::size_t index);
};
#endif // EXCELLENT_ELECTROSTATICS_PARTICLESYSTEM_H
