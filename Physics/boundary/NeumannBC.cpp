//
// Created by alexb on 03/12/2026.
//

#include "NeumannBC.h"

#include "Cell.h"

namespace thermosim::physics::boundary {

    NeumannBC::NeumannBC(double heatFluxDensity) : heatFluxDensity_(heatFluxDensity) {
        if (!std::isfinite(heatFluxDensity)) {
            throw std::invalid_argument(
                "Heat flux density must be finite"
            );
        };
    }

    double NeumannBC::getHeatFluxDensity() const {
        return heatFluxDensity_;
    }

    double NeumannBC::computeHeatFlux(const Cell& cell) const {
        return heatFluxDensity_ * cell.getCrossSectionArea();
    }

}
