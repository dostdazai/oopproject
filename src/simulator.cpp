#include "../include/simulator.hpp"
#include <iostream>

bool Simulator::runDelivery(Order& o) {
    if (o.status != OrderStatus::Assigned) {
        std::cout << "Error: Order not assigned. Cannot simulate delivery." << std::endl;
        return false;
    }

    const Vehicle* vehicle = fleet_.getVehicleById(o.assignedVehicleId);
    if (!vehicle) {
        std::cout << "Error: Assigned vehicle not found." << std::endl;
        o.status = OrderStatus::Failed;
        return false;
    }

    const Courier* courier = fleet_.getCourierById(o.assignedCourierId);
    if (!courier) {
        std::cout << "Error: Assigned courier not found." << std::endl;
        o.status = OrderStatus::Failed;
        return false;
    }

    std::cout << "--- Simulating Delivery for Order ID " << o.id << " ---" << std::endl;
    std::cout << "Transport: " << vehicle->type() << " (" << vehicle->model() << ")" << std::endl;
    std::cout << "Courier: " << courier->name() << std::endl;
    std::cout << "Distance: " << o.distanceKm << " km, Weight: " << o.weightKg << " kg" << std::endl;
    std::cout << "Expected delivery time: " << o.etaHours << " hours" << std::endl;
    std::cout << "Final Cost: $" << o.finalCost << std::endl;
    
    o.status = OrderStatus::Delivered;
    std::cout << "Delivery completed. Status changed to 'Delivered'." << std::endl;
    return true;
}