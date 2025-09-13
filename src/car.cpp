#include "../include/car.hpp"
#include "../include/utils.hpp"
#include <stdexcept>

Car::Car(int id, const std::string& model) {
    id_ = id;
    model_ = model;
}

double Car::deliveryTimeHours(double distanceKm, double weightKg, bool isExpress) const {
    if (distanceKm <= 0 || weightKg > getMaxLoadKg()) {
        throw std::invalid_argument("Invalid distance or weight for Car.");
    }
    double time = distanceKm / 45.0;
    return isExpress ? time * EXPRESS_TIME_COEFF : time;
}

double Car::deliveryCost(double distanceKm, double weightKg, bool isExpress) const {
    if (distanceKm <= 0 || weightKg > getMaxLoadKg()) {
        throw std::invalid_argument("Invalid distance or weight for Car.");
    }
    double cost = getBaseCostPerKm() * distanceKm;
    if (weightKg > 50) {
        cost *= 1.1;
    }
    return isExpress ? cost * EXPRESS_COST_COEFF : cost;
}