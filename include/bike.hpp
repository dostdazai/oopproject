#pragma once
#include "vehicle.hpp"

class Bike : public Vehicle {
public:
    Bike(int id, const std::string& model);
    double deliveryTimeHours(double distanceKm, double weightKg, bool isExpress) const override;
    double deliveryCost(double distanceKm, double weightKg, bool isExpress) const override;
    std::string type() const override { return "Bike"; }
    double getMaxLoadKg() const override { return 10.0; }
    double getBaseCostPerKm() const override { return 0.5; }
};