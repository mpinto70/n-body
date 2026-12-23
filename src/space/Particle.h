#pragma once

#include "geometry/vec3d.h"

#include <string>

namespace space {

/// A named body with fixed mass and a position and velocity in three dimensions.
class Particle {
public:
    /// Create a particle with the given name, mass, initial position, and initial velocity.
    Particle(std::string name, double mass, geometry::vec3d position, geometry::vec3d velocity);

    /// Return the particle's name.
    [[nodiscard]] const std::string& name() const noexcept { return name_; }

    /// Return the particle's mass.
    [[nodiscard]] double mass() const noexcept { return mass_; }

    /// Return a read-only reference to the current Cartesian position.
    [[nodiscard]] const geometry::vec3d& position() const noexcept { return position_; }

    /// Return a read-only reference to the current Cartesian velocity.
    [[nodiscard]] const geometry::vec3d& velocity() const noexcept { return velocity_; }

    /// Advance the position and velocity assuming constant acceleration over the time step.
    /// The position update uses the average of the initial and final velocities.
    /// @param delta_t Duration of the timestep, in units consistent with velocity and acceleration.
    /// @param acceleration Cartesian acceleration supplied by the caller.
    void move(double delta_t, const geometry::vec3d& acceleration);

private:
    std::string name_;
    double mass_;
    geometry::vec3d position_;
    geometry::vec3d velocity_;
};
} // namespace space
