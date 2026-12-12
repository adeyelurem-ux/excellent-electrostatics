//
// Created by Michael Adeyelure on 12/12/2026.
//
#include "../include/ParticleManager.h"
#include <iostream>

int main() {
    ParticleManager manager;
    manager.make_particle(1, 1, 1);
    manager.make_particle(2, 2, 1);

    std::cout << manager.print_particle_info(0) << "\n";

    manager.destroy_particle(0);
    manager.make_particle(3, 3, 1);

    std::cout << manager.print_particle_info(0) << "\n";
    return 0;
}
