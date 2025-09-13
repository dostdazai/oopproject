#pragma once
#include "vehicle.hpp"

class Truck : public Vehicle {
public:
    Truck(int id, const std::string& model);
    double deliveryTimeHours(double distanceKm, double weightKg, bool isExpress) const override;
    double deliveryCost(double distanceKm, double weightKg, bool isExpress) const override;
    std::string type() const override { return "Truck"; }
    double getMaxLoadKg() const override { return 2000.0; }
    double getBaseCostPerKm() const override { return 2.5; }
};