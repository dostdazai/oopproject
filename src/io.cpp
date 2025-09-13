#include "../include/io.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <memory>
#include "../include/bike.hpp"
#include "../include/car.hpp"
#include "../include/truck.hpp"

namespace io {

    bool saveAll(const std::string& filename, const Fleet& f, const std::vector<Order>& orders) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file " << filename << " for writing." << std::endl;
            return false;
        }

        // Vehicles
        for (const auto& v : f.vehicles()) {
            file << "vehicle;" << v->type() << ";" << v->id() << ";" << v->model() << ";" << std::endl;
        }

        // Couriers
        for (const auto& c : f.couriers()) {
            file << "courier;" << c->id() << ";" << c->name() << ";" << c->baseRatePerHour() << ";" << c->expressBonusCoeff() << std::endl;
        }

        // Orders
        for (const auto& o : orders) {
            file << "order;" << o.id << ";" << o.distanceKm << ";" << o.weightKg << ";" << o.isExpress << ";"
                 << static_cast<int>(o.status) << ";" << o.assignedVehicleId << ";" << o.assignedCourierId << ";"
                 << o.finalCost << ";" << o.etaHours << std::endl;
        }
        
        file.close();
        return true;
    }

    bool loadAll(const std::string& filename, Fleet& f, std::vector<Order>& orders) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open file " << filename << " for reading." << std::endl;
            return false;
        }

        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string type;
            std::getline(ss, type, ';');

            if (type == "vehicle") {
                std::string vehicleType, model;
                int id;
                ss >> vehicleType; ss.ignore();
                ss >> id; ss.ignore();
                std::getline(ss, model, ';');
                f.addVehicle(createVehicle(vehicleType, id, model));
            } else if (type == "courier") {
                std::string name;
                int id;
                double rate, bonus;
                ss >> id; ss.ignore();
                std::getline(ss, name, ';');
                ss >> rate; ss.ignore();
                ss >> bonus; ss.ignore();
                f.addCourier(std::make_unique<Courier>(id, name, rate, bonus));
            } else if (type == "order") {
                Order o;
                int status;
                ss >> o.id; ss.ignore();
                ss >> o.distanceKm; ss.ignore();
                ss >> o.weightKg; ss.ignore();
                ss >> o.isExpress; ss.ignore();
                ss >> status; ss.ignore();
                o.status = static_cast<OrderStatus>(status);
                ss >> o.assignedVehicleId; ss.ignore();
                ss >> o.assignedCourierId; ss.ignore();
                ss >> o.finalCost; ss.ignore();
                ss >> o.etaHours; ss.ignore();
                orders.push_back(o);
            }
        }
        
        file.close();
        return true;
    }

    std::unique_ptr<Vehicle> createVehicle(const std::string& type, int id, const std::string& model) {
        if (type == "Bike") {
            return std::make_unique<Bike>(id, model);
        }
        if (type == "Car") {
            return std::make_unique<Car>(id, model);
        }
        if (type == "Truck") {
            return std::make_unique<Truck>(id, model);
        }
        return nullptr;
    }

    std::unique_ptr<Courier> createCourier(int id, const std::string& name, double rate, double bonus) {
        return std::make_unique<Courier>(id, name, rate, bonus);
    }
}