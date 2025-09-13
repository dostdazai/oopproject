#pragma once
#include <string>
#include "../include/vehicle.hpp"

class Vehicle {
public:
    virtual ~Vehicle() = default;

    virtual double deliveryTimeHours(double distanceKm, double weightKg, bool isExpress) const = 0;
    virtual double deliveryCost(double distanceKm, double weightKg, bool isExpress) const = 0;
    virtual std::string type() const = 0;
    virtual double getMaxLoadKg() const = 0;
    virtual double getBaseCostPerKm() const = 0;

    int id() const { return id_; }
    const std::string& model() const { return model_; }

protected:
    int id_{};
    std::string model_{};
};

