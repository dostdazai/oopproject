#pragma once
#include <string>

enum class OrderStatus { New, Assigned, Delivered, Failed };

struct Order {
    int id{};
    double distanceKm{};
    double weightKg{};
    bool isExpress{};

    OrderStatus status{OrderStatus::New};
    int assignedVehicleId{-1};
    int assignedCourierId{-1};
    double finalCost{0.0};
    double etaHours{0.0};
};