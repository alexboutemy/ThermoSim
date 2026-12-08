//
// Created by alexb on 08/12/2026.
//

#include "Thermal_Interface.h"
#include "NumericValidation.h"

#include <algorithm>

namespace thermosim::physics {

    double ThermalInterface::computeHalfCellResistance(const Cell& cell, double crossSection) {

        validation::validateNotNanAndFinite(crossSection, "Cross Section");
        validation::validateStrictlyPositive(crossSection,"Cross Section");
        const double denominator = 2 * cell.getMaterial().getConductivity() * crossSection;
        validation::validateNotNanAndFinite(denominator, "Thermal resistance denominator");
        validation::validateStrictlyPositive(denominator, "denominator");

        const double resistance = cell.getLength() / denominator;
        validation::validateNotNanAndFinite(resistance, "Resistance");
        validation::validateStrictlyPositive(resistance, "Resistance");

        return resistance;
    }

    double ThermalInterface::computeThermalResistance(const Cell& leftCell, const Cell& rightCell) {
        const double commonCrossSection = std::min(leftCell.getCrossSectionArea(), rightCell.getCrossSectionArea());

        const double leftResistance = computeHalfCellResistance(leftCell, commonCrossSection);
        const double rightResistance = computeHalfCellResistance(rightCell, commonCrossSection);

        const double totalResistance = leftResistance + rightResistance;
        validation::validateNotNanAndFinite(totalResistance, "Total resistance");
        validation::validateStrictlyPositive(totalResistance, "Total resistance");

        return totalResistance;
    }

    double ThermalInterface::computeHeatFlux(const Cell& leftCell, const Cell& rightCell) {

        const double heatFlux = (leftCell.getTemperature() - rightCell.getTemperature())
            / computeThermalResistance(leftCell, rightCell);

        validation::validateNotNanAndFinite(heatFlux, "Heat Flux Between two cells");
        return heatFlux;
    }

}
