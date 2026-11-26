//
// Created by alexb on 25/11/2026.
//

#ifndef THERMOSIM_CELL_H
#define THERMOSIM_CELL_H
#include <stdexcept>

#include "Material.h"

class Cell {
private:
    thermosim::physics::Material material_;
    double temperature_;
    double length_;
    double crossSectionArea_;

public:
    Cell(const thermosim::physics::Material& material, double temperature, double length, double crossSectionArea):material_(material),temperature_(temperature),length_(length),crossSectionArea_(crossSectionArea) {
        if (temperature_ < 0 ) {
            throw std::invalid_argument("Temperature must be positive");
        }
        if (length_ <= 0 ) {
            throw std::invalid_argument("Length must be strictly positive");
        }
        if (crossSectionArea_ <= 0 ) {
            throw std::invalid_argument("Cross Section Area must be strictly positive");

        }
    }

    [[nodiscard]] const thermosim::physics::Material& getMaterial() const {
        return material_;
    };
    [[nodiscard]] double getTemperature() const {
        return temperature_;
    };
    [[nodiscard]] double getLength() const {
        return length_;
    };
    [[nodiscard]] double getCrossSectionArea() const {
        return crossSectionArea_;
    };


    [[nodiscard]] double getVolume() const {
        return getCrossSectionArea()*getLength();;
    };
    [[nodiscard]] double getMass() const {
        return (getMaterial().getDensity())*getVolume();
    };
    [[nodiscard]] double getThermalCapacity() const {
        return getMass()*(getMaterial().getSpecificHeatCapacity_());
    };


    void setTemperature(double temp) {
        if (temp < 0) {
            throw std::invalid_argument("Temperature must be positive");
        }
        this->temperature_ = temp;
    }
};
#endif //THERMOSIM_CELL_H
