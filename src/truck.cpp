#include "../include/truck.hpp"
#include "../include/utils.hpp"
#include <stdexcept>

Truck::Truck(int id, const std::string& model) {
    id_ = id;
    model_ = model;
}

double Truck::deliveryTimeHours(double distanceKm, double weightKg, bool isExpress) const {
    if (distanceKm <= 0 || weightKg > getMaxLoadKg()) {
        throw std::invalid_argument("Invalid distance or weight for Truck.");
    }
    double time = distanceKm / 60.0;
    return isExpress ? time * EXPRESS_TIME_COEFF : time;
}

double Truck::deliveryCost(double distanceKm, double weightKg, bool isExpress) const {
    if (distanceKm <= 0 || weightKg > getMaxLoadKg()) {
        throw std::invalid_argument("Invalid distance or weight for Truck.");
    }
    double cost = getBaseCostPerKm() * distanceKm;
    cost *= (1.2 + static_cast<int>(weightKg / 1000) * 0.2);
    return isExpress ? cost * EXPRESS_COST_COEFF : cost;
}