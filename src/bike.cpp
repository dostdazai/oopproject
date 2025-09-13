#include "../include/bike.hpp"
#include "../include/utils.hpp"
#include <stdexcept>

Bike::Bike(int id, const std::string& model) {
    id_ = id;
    model_ = model;
}

double Bike::deliveryTimeHours(double distanceKm, double weightKg, bool isExpress) const {
    if (distanceKm <= 0 || weightKg > getMaxLoadKg()) {
        throw std::invalid_argument("Invalid distance or weight for Bike.");
    }
    double time = distanceKm / 15.0;
    return isExpress ? time * EXPRESS_TIME_COEFF : time;
}

double Bike::deliveryCost(double distanceKm, double weightKg, bool isExpress) const {
    if (distanceKm <= 0 || weightKg > getMaxLoadKg()) {
        throw std::invalid_argument("Invalid distance or weight for Bike.");
    }
    double cost = getBaseCostPerKm() * distanceKm;
    return isExpress ? cost * EXPRESS_COST_COEFF : cost;
}