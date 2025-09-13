#pragma once
#include "fleet.hpp"
#include <vector>

class Simulator {
public:
    explicit Simulator(Fleet& fleet) : fleet_(fleet) {}
    bool runDelivery(Order& o);

private:
    Fleet& fleet_;
};