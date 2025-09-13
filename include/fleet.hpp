#pragma once
#include <memory>
#include <vector>
#include <optional>
#include "vehicle.hpp"
#include "courier.hpp"
#include "order.hpp"

class Fleet {
public:
    bool addVehicle(std::unique_ptr<Vehicle> v);
    bool addCourier(std::unique_ptr<Courier> c);

    std::optional<int> assignVehicle(Order& o) const;
    std::optional<int> assignCourier(Order& o) const;

    const Vehicle* getVehicleById(int id) const;
    const Courier* getCourierById(int id) const;

    const std::vector<std::unique_ptr<Vehicle>>& vehicles() const { return vehicles_; }
    const std::vector<std::unique_ptr<Courier>>& couriers() const { return couriers_; }

private:
    std::vector<std::unique_ptr<Vehicle>> vehicles_;
    std::vector<std::unique_ptr<Courier>> couriers_;
};