//
// Created by alexb on 04/12/2026.
//

#include "RobinBC.h"

#include "Cell.h"

#include <cmath>
#include <stdexcept>

namespace thermosim::physics::boundary {

    RobinBC::RobinBC(double ambientTemperature, double heatTransferCoefficient)
        : ambientTemperature_(ambientTemperature),
          heatTransferCoefficient_(heatTransferCoefficient) {
        if (!std::isfinite(ambientTemperature_) || ambientTemperature_ < 0.0) {
            throw std::invalid_argument("Ambient temperature must be finite and non-negative.");
        }

        if (!std::isfinite(heatTransferCoefficient_) || heatTransferCoefficient_ < 0.0) {
            throw std::invalid_argument("Heat transfer coefficient must be finite and non-negative.");
        }
    }

    double RobinBC::getAmbientTemperature() const {
        return ambientTemperature_;
    }

    double RobinBC::getHeatTransferCoefficient() const {
        return heatTransferCoefficient_;
    }

    double RobinBC::computeHeatFlux(const Cell& cell) const {
        const double conductivity = cell.getMaterial().getConductivity();
        const double area = cell.getCrossSectionArea();
        const double length = cell.getLength();
        const double temperatureDifference = ambientTemperature_ - cell.getTemperature();
        const double h = heatTransferCoefficient_;

        return (2 * conductivity * h * area * temperatureDifference) / (2 * conductivity + h * length);
    }

}
