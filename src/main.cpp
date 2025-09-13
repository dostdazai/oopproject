#include <iostream>
#include <memory>
#include <vector>
#include "bike.hpp"
#include "car.hpp"
#include "truck.hpp"
#include "courier.hpp"
#include "fleet.hpp"
#include "simulator.hpp"
#include "io.hpp"

// Простая функция для отчетов
void generateReports(const Fleet& fleet, const std::vector<Order>& orders) {
    double totalRevenue = 0.0;
    std::map<std::string, int> deliveriesByType;
    std::map<std::string, double> totalCostByType;
    std::map<std::string, int> countByType;

    for (const auto& o : orders) {
        if (o.status == OrderStatus::Delivered) {
            totalRevenue += o.finalCost;
            const auto* vehicle = fleet.getVehicleById(o.assignedVehicleId);
            if (vehicle) {
                deliveriesByType[vehicle->type()]++;
                totalCostByType[vehicle->type()] += o.finalCost;
                countByType[vehicle->type()]++;
            }
        }
    }

    std::cout << "\n--- REPORTS ---" << std::endl;
    std::cout << "1. Total Revenue: $" << totalRevenue << std::endl;
    std::cout << "2. Deliveries by Vehicle Type:" << std::endl;
    for (const auto& pair : deliveriesByType) {
        std::cout << "   - " << pair.first << ": " << pair.second << " deliveries" << std::endl;
    }
    
    std::string cheapestType = "N/A";
    double minAvgCost = std::numeric_limits<double>::max();
    for (const auto& pair : totalCostByType) {
        if (countByType.at(pair.first) > 0) {
            double avgCost = pair.second / countByType.at(pair.first);
            if (avgCost < minAvgCost) {
                minAvgCost = avgCost;
                cheapestType = pair.first;
            }
        }
    }
    std::cout << "3. Cheapest Vehicle Type (based on average cost): " << cheapestType << std::endl;
}

int main() {
    Fleet fleet;
    std::vector<Order> orders;
    Simulator sim(fleet);
    int nextVehicleId = 1;
    int nextCourierId = 1;
    int nextOrderId = 1;

    bool running = true;
    while (running) {
        std::cout << "\n--- MENU ---\n"
                  << "1) Add vehicle\n"
                  << "2) Add courier\n"
                  << "3) Create order\n"
                  << "4) Assign\n"
                  << "5) Simulate delivery\n"
                  << "6) Reports\n"
                  << "7) Save / Load\n"
                  << "0) Exit\n"
                  << "> ";
        int cmd;
        if (!(std::cin >> cmd)) break;

        switch (cmd) {
            case 1: {
                std::string type, model;
                std::cout << "Enter vehicle type (Bike, Car, Truck): ";
                std::cin >> type;
                std::cout << "Enter model: ";
                std::cin >> model;
                if (io::createVehicle(type, nextVehicleId, model)) {
                    fleet.addVehicle(io::createVehicle(type, nextVehicleId, model));
                    std::cout << "Vehicle " << type << " added with ID " << nextVehicleId << std::endl;
                    nextVehicleId++;
                } else {
                    std::cout << "Invalid vehicle type." << std::endl;
                }
                break;
            }
            case 2: {
                std::string name;
                double rate, bonus;
                std::cout << "Enter courier name: ";
                std::cin >> name;
                std::cout << "Enter base rate per hour: ";
                std::cin >> rate;
                std::cout << "Enter express bonus coefficient (e.g., 1.1): ";
                std::cin >> bonus;
                fleet.addCourier(std::make_unique<Courier>(nextCourierId, name, rate, bonus));
                std::cout << "Courier " << name << " added with ID " << nextCourierId << std::endl;
                nextCourierId++;
                break;
            }
            case 3: {
                double distance, weight;
                bool isExpress;
                std::cout << "Enter distance (km): ";
                std::cin >> distance;
                std::cout << "Enter weight (kg): ";
                std::cin >> weight;
                std::cout << "Is it an express delivery? (1 for yes, 0 for no): ";
                std::cin >> isExpress;
                orders.push_back({nextOrderId++, distance, weight, isExpress});
                std::cout << "Order created with ID " << orders.back().id << std::endl;
                break;
            }
            case 4: {
                int orderId;
                std::cout << "Enter order ID to assign: ";
                std::cin >> orderId;
                Order* order = nullptr;
                for (auto& o : orders) {
                    if (o.id == orderId) {
                        order = &o;
                        break;
                    }
                }
                if (order) {
                    if (fleet.assignVehicle(*order)) {
                        fleet.assignCourier(*order);
                        std::cout << "Assigned vehicle ID: " << order->assignedVehicleId << std::endl;
                        std::cout << "Assigned courier ID: " << order->assignedCourierId << std::endl;
                    } else {
                        std::cout << "Could not find a suitable vehicle." << std::endl;
                    }
                } else {
                    std::cout << "Order not found." << std::endl;
                }
                break;
            }
            case 5: {
                int orderId;
                std::cout << "Enter order ID to simulate: ";
                std::cin >> orderId;
                Order* order = nullptr;
                for (auto& o : orders) {
                    if (o.id == orderId) {
                        order = &o;
                        break;
                    }
                }
                if (order) {
                    sim.runDelivery(*order);
                } else {
                    std::cout << "Order not found." << std::endl;
                }
                break;
            }
            case 6: {
                generateReports(fleet, orders);
                break;
            }
            case 7: {
                std::cout << "1) Save\n2) Load\n> ";
                int saveLoadCmd;
                std::cin >> saveLoadCmd;
                if (saveLoadCmd == 1) {
                    if (io::saveAll("vehicles_orders_couriers.txt", fleet, orders)) {
                        std::cout << "State saved successfully." << std::endl;
                    }
                } else if (saveLoadCmd == 2) {
                    fleet = Fleet(); // Очищаем старые данные
                    orders.clear();
                    if (io::loadAll("vehicles_orders_couriers.txt", fleet, orders)) {
                        std::cout << "State loaded successfully." << std::endl;
                    }
                }
                break;
            }
            case 0:
                running = false;
                break;
        }
    }
    return 0;
}