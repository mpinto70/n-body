#pragma once

#include "space/Particle.h"

#include <vector>

namespace space {

/// A collection of particles interacting through Newtonian gravity on a fixed time step.
/// The gravitational constant is in SI units: use kilograms, meters, and seconds.
class System {
public:
    /// Create a system that owns its particles and uses delta_t for every step.
    /// @param particles Particles with their initial positions and velocities.
    /// @param delta_t Duration of each time step in seconds.
    explicit System(std::vector<Particle> particles, double delta_t);

    /// Return a read-only view of the current particle states in their original order.
    [[nodiscard]] const std::vector<Particle>& particles() const { return particles_; }

    /// Return the fixed time step in seconds.
    [[nodiscard]] double delta_t() const { return delta_t_; }

    /// Compute gravitational accelerations from the positions at the start of the step,
    /// then advance each particle with its acceleration held constant over the step.
    /// @pre No two particles occupy the same position; gravity is singular at zero separation.
    void step();

private:
    std::vector<Particle> particles_;
    const double delta_t_;
    const std::vector<double> Gm_;
    std::vector<std::vector<geometry::vec3d>> unity_matrix_;
};
} // namespace space
