#include "../include/courier.hpp"
#include <stdexcept>

Courier::Courier(int id, const std::string& name, double baseRatePerHour, double expressBonusCoeff) {
    id_ = id;
    name_ = name;
    baseRatePerHour_ = baseRatePerHour;
    expressBonusCoeff_ = expressBonusCoeff;
}

double Courier::calcSalary(double hours) const {
    return baseRatePerHour_ * hours;
}