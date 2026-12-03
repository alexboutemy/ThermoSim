//
// Created by alexb on 03/12/2026.
//

#include "DirichletBC.h"

#include "Cell.h"

#include <stdexcept>

namespace thermosim::physics::boundary {

    DirichletBC::DirichletBC(double temperature) : temperature_(temperature) {
        if (temperature_ < 0.0) {
            throw std::invalid_argument("Temperature must be non-negative");
        }
    }

    double DirichletBC::computeHeatFlux(const Cell& cell) const {
        const double conductivity = cell.getMaterial().getConductivity();
        const double area = cell.getCrossSectionArea();
        const double temperatureDifference = temperature_ - cell.getTemperature();
        const double distanceToCenter = cell.getLength() / 2.0;
        return conductivity * area * temperatureDifference / distanceToCenter;
    }

}
