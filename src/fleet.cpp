#include "../include/fleet.hpp"
#include <limits>
#include <iostream>

bool Fleet::addVehicle(std::unique_ptr<Vehicle> v) {
    if (!v) return false;
    vehicles_.push_back(std::move(v));
    return true;
}

bool Fleet::addCourier(std::unique_ptr<Courier> c) {
    if (!c) return false;
    couriers_.push_back(std::move(c));
    return true;
}

std::optional<int> Fleet::assignVehicle(Order& o) const {
    const Vehicle* bestVehicle = nullptr;
    double minCost = std::numeric_limits<double>::max();
    
    for (const auto& v : vehicles_) {
        try {
            if (o.weightKg <= v->getMaxLoadKg()) {
                double currentCost = v->deliveryCost(o.distanceKm, o.weightKg, o.isExpress);
                if (currentCost < minCost) {
                    minCost = currentCost;
                    bestVehicle = v.get();
                }
            }
        } catch (const std::invalid_argument&) {
            continue; // Игнорируем транспорт, который не подходит
        }
    }

    if (bestVehicle) {
        o.assignedVehicleId = bestVehicle->id();
        o.finalCost = minCost;
        o.etaHours = bestVehicle->deliveryTimeHours(o.distanceKm, o.weightKg, o.isExpress);
        o.status = OrderStatus::Assigned;
        return o.assignedVehicleId;
    }

    return std::nullopt;
}

std::optional<int> Fleet::assignCourier(Order& o) const {
    if (o.status != OrderStatus::Assigned) {
        return std::nullopt;
    }

    if (couriers_.empty()) {
        return std::nullopt;
    }
    
    // Простейшая стратегия: назначение первого доступного курьера
    o.assignedCourierId = couriers_.front()->id();
    return o.assignedCourierId;
}

const Vehicle* Fleet::getVehicleById(int id) const {
    for (const auto& v : vehicles_) {
        if (v->id() == id) {
            return v.get();
        }
    }
    return nullptr;
}

const Courier* Fleet::getCourierById(int id) const {
    for (const auto& c : couriers_) {
        if (c->id() == id) {
            return c.get();
        }
    }
    return nullptr;
}