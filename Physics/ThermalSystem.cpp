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

    const Mesh& ThermalSystem::getMesh() const noexcept{
        return mesh_;
    }

    Mesh& ThermalSystem::getMesh() noexcept {
        return mesh_;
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
    std::vector<double>
    ThermalSystem::computeNetThermalPowers() const {

        const std::size_t cellCount = mesh_.getCellCount();

        std::vector<double> netPowers(cellCount, 0.0);

        // Left boundary
        netPowers.front() +=
            leftBoundary_->computeHeatFlux(
                mesh_.getCell(0)
            );

        // Internal thermal exchanges
        for (std::size_t i = 0; i + 1 < cellCount; ++i) {

            const auto& leftCell = mesh_.getCell(i);
            const auto& rightCell = mesh_.getCell(i + 1);

            const double heatFlux =
                ThermalInterface::computeHeatFlux(
                    leftCell,
                    rightCell
                );

            netPowers[i] -= heatFlux;
            netPowers[i + 1] += heatFlux;
        }

        // Right boundary
        netPowers.back() +=
            rightBoundary_->computeHeatFlux(
                mesh_.getCell(cellCount - 1)
            );

        return netPowers;
    }
    [[nodiscard]]
    double ThermalSystem::computeTemperatureDerivative(
        std::size_t cellIndex
    ) const {

        const auto& cell = mesh_.getCell(cellIndex);

        const double netPower =
            computeNetThermalPower(cellIndex);

        const double mass =
            cell.getMass();

        const double specificHeatCapacity =
            cell.getMaterial().getSpecificHeatCapacity();

        return netPower / (mass * specificHeatCapacity);
    }

    [[nodiscard]]std::vector<double>
    ThermalSystem::computeTemperatureDerivatives() const {

        const std::size_t cellCount = mesh_.getCellCount();

        std::vector<double> derivatives(cellCount);

        for (std::size_t i = 0; i < cellCount; ++i) {

            const auto& cell = mesh_.getCell(i);

            const double netPower =
                computeNetThermalPower(i);

            const double mass =
                cell.getMass();

            const double specificHeatCapacity =
                cell.getMaterial().getSpecificHeatCapacity();

            derivatives[i] =
                netPower / (mass * specificHeatCapacity);
        }

        return derivatives;
    }
}
