/// @file
/// Command-line driver for the Newtonian n-body simulation.
/// The configuration lists one body per line as name | mass | x,y,z | vx,vy,vz.
/// Mass, position, and velocity are in kg, m, and m/s respectively. Blank lines and
/// comments beginning with '#' are ignored.
/// Simulation output begins with a CSV row containing years and timestep in seconds.

#include "geometry/vec3d.h"
#include "space/Particle.h"
#include "space/System.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <istream>
#include <limits>
#include <stdexcept>
#include <string>

namespace geometry {
std::ostream& operator<<(std::ostream& out, const vec3d& v) {
    out << v.x << "," << v.y << "," << v.z;
    return out;
}
} // namespace geometry

namespace space {
/// Write each particle's position and velocity in input order, omitting names and masses.
std::ostream& operator<<(std::ostream& out, const System& s) {
    for (const auto& particle : s.particles()) {
        out << particle.position() << " , ";
        out << particle.velocity() << " , ";
    }
    return out;
}
} // namespace space

namespace {
// Elapsed simulation days, retained across calls to simulate().
size_t day = 0;

/// Run 366 simulation days per year, writing snapshots to stdout and progress to stderr.
/// Snapshots are written before advancing each scheduled day and once more at the end.
/// Each day takes whole system steps until at least 24 hours of simulated time have elapsed.
/// @param print_interval Number of days between scheduled snapshots; must be positive.
void simulate(space::System& s, size_t years, size_t print_interval) {
    constexpr size_t days = 366;
    size_t print_day = print_interval;
    const auto snapshot_precision = std::cout.precision();
    std::cout << years << ',' << std::setprecision(std::numeric_limits<double>::max_digits10)
              << s.delta_t() << '\n';
    std::cout.precision(snapshot_precision);

    for (size_t year = 0; year < years; ++year) {
        for (size_t d = 0; d < days; ++d, ++day) {
            if (--print_day == 0) {
                std::cout << day << "  ,  " << s << std::endl;
                print_day = print_interval;
            }
            double t = 0;
            while (t < 3'600 * 24) {
                s.step();
                t += s.delta_t();
            }
        }
        std::cerr << '.';
    }
    std::cout << day << "  ,  " << s << std::endl;
    std::cerr << '\n';
}

std::string& ltrim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](auto c) {
                return not std::isspace(c);
            }));
    return s;
}

std::string& rtrim(std::string& s) {
    s.erase(
          std::find_if(s.rbegin(), s.rend(), [](auto c) { return not std::isspace(c); }).base(),
          s.end());
    return s;
}

std::string& trim(std::string& s) {
    return ltrim(rtrim(s));
}

std::string trim_copy(std::string s) {
    return trim(s);
}

std::string& remove_comment(std::string& s) {
    s.erase(std::find(s.begin(), s.end(), '#'), s.end());
    return s;
}

/// Split on separator, trimming leading whitespace from each field and omitting a trailing
/// empty field.
std::vector<std::string> split(std::string line, char separator) {
    std::vector<std::string> tokens;
    while (not ltrim(line).empty()) {
        auto pos = find(line.begin(), line.end(), separator);
        tokens.emplace_back(line.begin(), pos);
        if (pos != line.end()) {
            ++pos;
        }
        line.erase(line.begin(), pos);
    }
    return tokens;
}

/// Parse three comma-separated coordinates, throwing if the field count or conversion fails.
geometry::vec3d to_vec3d(const std::string& token) {
    const std::vector<std::string> coordinates = split(token, ',');
    if (coordinates.size() != 3) {
        throw std::invalid_argument("Invalid vec 3d specification: " + token);
    }

    const auto x = std::stod(coordinates[0]);
    const auto y = std::stod(coordinates[1]);
    const auto z = std::stod(coordinates[2]);

    return { x, y, z };
}

/// Parse particles in input order, adding line context to configuration errors.
std::vector<space::Particle> parse_configuration(std::istream& input) {
    std::vector<space::Particle> particles;
    std::string line;
    int line_number = 0;
    try {
        while (std::getline(input, line)) {
            ++line_number;
            trim(remove_comment(line));

            if (line.empty()) {
                continue;
            }

            const auto columns = split(line, '|');
            if (columns.size() != 4) {
                throw std::invalid_argument("Invalid line");
            }

            const auto body_name = trim_copy(columns[0]);
            const auto body_mass = std::stod(columns[1]);
            const auto body_position = to_vec3d(columns[2]);
            const auto body_velocity = to_vec3d(columns[3]);

            particles.emplace_back(body_name, body_mass, body_position, body_velocity);
        }
    } catch (const std::exception& e) {
        throw std::runtime_error(
              std::string(e.what()) + " [at line " + std::to_string(line_number) + "]: [" + line
              + "]");
    }
    return particles;
}
} // namespace

/// Read a configuration path, an observation period in years, and a time step in seconds.
/// The time step must be positive and finite so the simulation can advance.
int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0]
                  << " <configuration file> <years of observation> <delta t in seconds>\n";
        return -1;
    }

    const std::string config_file_name = argv[1];
    const size_t years = std::stoul(argv[2]);
    const double delta_t = std::stod(argv[3]);
    std::ifstream config_file(config_file_name);
    if (!config_file) {
        std::cerr << "Configuration file not found " << config_file_name << "\n";
        return -2;
    }

    std::cerr << "Reading configuration from " << config_file_name << "\n";

    try {
        const auto particles = parse_configuration(config_file);

        std::cerr << "Starting the simulation\n";

        space::System s(particles, delta_t);

        constexpr size_t print_interval = 1;
        std::cerr << "Monitoring period of " << years << " years\n";
        simulate(s, years, print_interval);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return -3;
    }
}
