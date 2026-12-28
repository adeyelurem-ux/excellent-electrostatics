//
// Created by Michael Adeyelure on 12/12/2026.
//

#include "ParticleManager.h"

#include "Field.h"

#include <format>

bool ParticleManager::make_particle(const double x, const double y, const double charge,
                                    const double mass, const double vx, const double vy,
                                    const bool fixed) {
    if (!free_indices.empty()) {
        const std::size_t target = free_indices.back();
        free_indices.pop_back();

        particles.x[target] = x;
        particles.y[target] = y;
        particles.charge[target] = charge;
        particles.mass[target] = mass;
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
        particles.mass.push_back(mass);
        particles.vx.push_back(vx);
        particles.vy.push_back(vy);
        particles.alive.push_back(true);
        particles.fixed.push_back(fixed);

        return true;
    }

    return false;
}

bool ParticleManager::destroy_particle(const std::size_t index) {
    if (!particles.alive[index] || index >= particles.alive.size()) {
        return false;
    }

    particles.alive[index] = false;
    free_indices.push_back(index);

    return true;
}

std::string ParticleManager::print_particle_info(const std::size_t index) {
    if (particles.alive[index] && index < particles.x.size()) {
        std::string final;

        final += std::format("x: {:.6e}", particles.x[index]) + "\n";
        final += std::format("y: {:.6e}", particles.y[index]) + "\n";
        final += std::format("charge: {:.6e}", particles.charge[index]) + "\n";
        final += std::format("mass: {:.6e}", particles.mass[index]) + "\n";
        final += std::format("vx: {:.6e}", particles.vx[index]) + "\n";
        final += std::format("vy: {:.6e}", particles.vy[index]) + "\n";

        return final;
    }

    return "dead particle\n";
}

bool ParticleManager::update(const double dt) {
    for (std::size_t i = 0; i < particles.x.size(); i++) {
        if (!particles.alive[i] || particles.fixed[i])
            continue;

        const auto [ex, ey] = field_at(particles, particles.x[i], particles.y[i], i);
        const double q_over_m = particles.charge[i] / particles.mass[i];
        particles.vx[i] += q_over_m * ex * dt;
        particles.vy[i] += q_over_m * ey * dt;
    }

    bool moved = false;
    for (std::size_t i = 0; i < particles.x.size(); i++) {
        if (!particles.alive[i] || particles.fixed[i])
            continue;

        particles.x[i] += particles.vx[i] * dt;
        particles.y[i] += particles.vy[i] * dt;
        moved = true;
    }
    return moved;
}
