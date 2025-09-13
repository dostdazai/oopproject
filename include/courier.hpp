#pragma once
#include "employee.hpp"

class Courier : public Employee {
public:
    Courier(int id, const std::string& name, double baseRatePerHour, double expressBonusCoeff = 1.1);
    double calcSalary(double hours) const override;
    double expressBonusCoeff() const { return expressBonusCoeff_; }

private:
    double expressBonusCoeff_{};
};