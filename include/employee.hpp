#pragma once
#include <string>

class Employee {
public:
    virtual ~Employee() = default;
    virtual double calcSalary(double hours) const = 0;

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    double baseRatePerHour() const { return baseRatePerHour_; }

protected:
    int id_{};
    std::string name_{};
    double baseRatePerHour_{};
};