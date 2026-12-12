//
// Created by Michael Adeyelure on 12/12/2026.
//

#ifndef EXCELLENT_ELECTROSTATICS_FIELD_H
#define EXCELLENT_ELECTROSTATICS_FIELD_H

#include "Particles.h"

struct Field {
    double ex = 0;
    double ey = 0;
};

inline Field field_at(Particles &p, const double x, const double y,
                      const std::size_t skip = static_cast<std::size_t>(-1)) {
    constexpr double k = 8.99e9;
    constexpr double eps = 1e-12;
    Field total;

    for (std::size_t i = 0; i < p.x.size(); i++) {
        if (i == skip || !p.alive[i])
            continue;

        const double dx = x - p.x[i];
        const double dy = y - p.y[i];
        const double r2 = dx * dx + dy * dy + eps * eps;
        const double s = k * p.charge[i] / (r2 * std::sqrt(r2));

        total.ex += s * dx;
        total.ey += s * dy;
    }

    return total;
};

#endif // EXCELLENT_ELECTROSTATICS_FIELD_H
