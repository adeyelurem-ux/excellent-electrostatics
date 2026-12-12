//
// Created by Michael Adeyelure on 12/12/2026.
//

#include "ParticleManager.h"

bool ParticleManager::make_particle(const double x, const double y, const double charge,
                                    const double vx, const double vy, const bool fixed) {
    if (!free_indices.empty()) {
        const std::size_t target = free_indices.back();
        free_indices.pop_back();

        particles.x[target] = x;
        particles.y[target] = y;
        particles.charge[target] = charge;
        particles.vx[target] = vx;
        particles.vy[target] = vy;
        particles.alive[target] = true;
        particles.fixed[target] = fixed;

        return true;
    }

    if (free_indices.empty()) {
        particles.x.push_back(x);
        particles.y.push_back(y);
        particles.charge.push_back(charge);
        particles.vx.push_back(vx);
        particles.vy.push_back(vy);
        particles.alive.push_back(true);
        particles.fixed.push_back(fixed);

        return true;
    }

    return false;
}

bool ParticleManager::destroy_particle(const std::size_t index) {
    if (!particles.alive.empty()) {
        particles.alive[index] = false;
        free_indices.push_back(index);

        return true;
    }

    return false;
}

std::string ParticleManager::print_particle_info(const std::size_t index) {
    if (particles.alive[index]) {
        std::string final;

        final += "x: " + std::to_string(particles.x[index]) + "\n";
        final += "y: " + std::to_string(particles.y[index]) + "\n";
        final += "charge: " + std::to_string(particles.charge[index]) + "\n";
        final += "vx: " + std::to_string(particles.vx[index]) + "\n";
        final += "vy: " + std::to_string(particles.vy[index]) + "\n";

        return final;
    }

    return "dead particle\n";
}
