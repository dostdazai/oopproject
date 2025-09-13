#pragma once
#include <string>
#include <vector>
#include <memory>
#include "fleet.hpp"
#include "order.hpp"
#include "vehicle.hpp"
#include "courier.hpp"

namespace io {
    bool saveAll(const std::string& filename, const Fleet& f, const std::vector<Order>& orders);
    bool loadAll(const std::string& filename, Fleet& f, std::vector<Order>& orders);
    std::unique_ptr<Vehicle> createVehicle(const std::string& type, int id, const std::string& model);
    std::unique_ptr<Courier> createCourier(int id, const std::string& name, double rate, double bonus);
}