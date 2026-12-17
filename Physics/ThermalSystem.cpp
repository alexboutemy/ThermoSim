//
// Created by alexb on 09/12/2026.
//

#include "ThermalSystem.h"
#include "Mesh.h"
#include <stdexcept>
#include <utility>

#include "NumericValidation.h"
#include "Thermal_Interface.h"

namespace thermosim::physics {

    ThermalSystem::ThermalSystem(
        Mesh mesh,
        std::unique_ptr<boundary::BoundaryCondition> leftBoundary,
        std::unique_ptr<boundary::BoundaryCondition> rightBoundary
    )
        : mesh_(std::move(mesh)),
          leftBoundary_(std::move(leftBoundary)),
          rightBoundary_(std::move(rightBoundary))
    {
        if (!leftBoundary_) {
            throw std::invalid_argument(
                "Left boundary condition cannot be null."
            );
        }

        if (!rightBoundary_) {
            throw std::invalid_argument(
                "Right boundary condition cannot be null."
            );
        }
    }

    double ThermalSystem::computeNetThermalPower(
        std::size_t cellIndex
    ) const {

        const auto& currentCell = mesh_.getCell(cellIndex);
        const std::size_t cellCount = mesh_.getCellCount();

        double leftPower = 0.0;
        double rightPower = 0.0;

        // Left thermal contribution
        if (cellIndex == 0) {

            leftPower =leftBoundary_->computeHeatFlux(currentCell);

        } else {

            const auto& leftCell = mesh_.getCell(cellIndex - 1);

            leftPower =ThermalInterface::computeHeatFlux(leftCell,currentCell);
        }

        // Right thermal contribution
        if (cellIndex == cellCount - 1) {
            rightPower =rightBoundary_->computeHeatFlux(currentCell);

        } else {

            const auto& rightCell = mesh_.getCell(cellIndex + 1);

            rightPower = -ThermalInterface::computeHeatFlux(currentCell,rightCell);
        }

        const double netPower = leftPower + rightPower;

        validation::validateNotNanAndFinite(
            netPower,
            "Net thermal power"
        );

        return netPower;
    }

    [[nodiscard]]
    double computeTemperatureDerivative(
        std::size_t cellIndex
    ) const;

    [[nodiscard]]
    std::vector<double>
    computeTemperatureDerivatives() const;
}
