#include "../include/vehicle.hpp"
#include <stdexcept>

void Vehicle::setId(int v) {
    if (v < 0) {
        throw std::invalid_argument("ID cannot be negative.");
    }
    id_ = v;
}

void Vehicle::setModel(const std::string& m) {
    if (m.empty()) {
        throw std::invalid_argument("Model cannot be empty.");
    }
    model_ = m;
}
