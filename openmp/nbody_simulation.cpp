#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <omp.h>

struct Body {
    double x, y;        // Position
    double vx, vy;      // Velocity
    double mass;        // Mass
};

// Constants
const double G = 6.67430e-11; // Gravitational constant
const double DT = 0.01;       // Time step
const double SOFTENING = 1e-9; // Softening parameter to avoid division by zero

void computeForces(const std::vector<Body>& bodies, std::vector<double>& fx, std::vector<double>& fy, int n) {
    #pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        double fx_local = 0.0;
        double fy_local = 0.0;
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dist = std::sqrt(dx * dx + dy * dy + SOFTENING);
                double force = (G * bodies[i].mass * bodies[j].mass) / (dist * dist * dist);
                fx_local += force * dx;
                fy_local += force * dy;
            }
        }
        fx[i] = fx_local;
        fy[i] = fy_local;
    }
}

void updateBodies(std::vector<Body>& bodies, const std::vector<double>& fx, const std::vector<double>& fy, int n) {
    #pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        // Update velocities
        bodies[i].vx += DT * fx[i] / bodies[i].mass;
        bodies[i].vy += DT * fy[i] / bodies[i].mass;
        // Update positions
        bodies[i].x += DT * bodies[i].vx;
        bodies[i].y += DT * bodies[i].vy;
    }
}

int main() {
    // Simulation parameters
    const int N = 100;        // Number of bodies
    const int STEPS = 100;    // Number of time steps
    std::vector<Body> bodies(N);
    std::vector<double> fx(N), fy(N);

    // Random number generation for initial conditions
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> pos_dist(-1.0, 1.0);
    std::uniform_real_distribution<> vel_dist(-0.1, 0.1);
    std::uniform_real_distribution<> mass_dist(1e10, 1e12);

    // Initialize bodies
    for (int i = 0; i < N; ++i) {
        bodies[i].x = pos_dist(gen);
        bodies[i].y = pos_dist(gen);
        bodies[i].vx = vel_dist(gen);
        bodies[i].vy = vel_dist(gen);
        bodies[i].mass = mass_dist(gen);
    }

    // Simulation loop
    auto start = std::chrono::high_resolution_clock::now();
    for (int step = 0; step < STEPS; ++step) {
        computeForces(bodies, fx, fy, N);
        updateBodies(bodies, fx, fy, N);
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    // Output simulation time
    std::cout << "Parallel simulation took " << duration.count() << " seconds\n";
    std::cout << "Number of threads used: " << omp_get_max_threads() << "\n";

    // Output final positions of first few bodies for verification
    for (int i = 0; i < std::min(5, N); ++i) {
        std::cout << "Body " << i << ": x=" << bodies[i].x << ", y=" << bodies[i].y << "\n";
    }

    return 0;
}