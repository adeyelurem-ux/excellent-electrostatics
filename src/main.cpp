//
// Created by Michael Adeyelure on 12/12/2026.
//
#include "../include/ParticleManager.h"
#include <iostream>

int main() {
    ParticleManager manager;
    manager.make_particle(-0.5e-9, 0, 1.6e-19, 1.67e-27);
    manager.make_particle(0.5e-9, 0, 1.6e-19, 1.67e-27);

    for (int step = 0; step < 1000; step++) {
        manager.update(1e-15);
        std::cout << manager.print_particle_info(0) << "\n"
                  << manager.print_particle_info(1) << "\n\n";
    }

    return 0;
}
