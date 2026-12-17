//
// Created by alexb on 09/12/2026.
//

#ifndef THERMOSIM_THERMALSYSTEM_H
#define THERMOSIM_THERMALSYSTEM_H

#include <cstddef>
#include <memory>
#include <vector>

#include "Mesh.h"
#include "boundary/BoundaryCondition.h"

namespace thermosim::physics {

    class ThermalSystem {
    private:
        Mesh mesh_;

        std::unique_ptr<boundary::BoundaryCondition>
            leftBoundary_;

        std::unique_ptr<boundary::BoundaryCondition>
            rightBoundary_;

    public:
        ThermalSystem(
            Mesh mesh,
            std::unique_ptr<boundary::BoundaryCondition> leftBoundary,
            std::unique_ptr<boundary::BoundaryCondition> rightBoundary
        );

        [[nodiscard]]
        const Mesh& getMesh() const noexcept;

        [[nodiscard]]
        Mesh& getMesh() noexcept;

        [[nodiscard]]
        double computeNetThermalPower(
            std::size_t cellIndex
        ) const;

        [[nodiscard]]
        std::vector<double> computeNetThermalPowers(
        ) const;

        [[nodiscard]]
        double computeTemperatureDerivative(
            std::size_t cellIndex
        ) const;

        [[nodiscard]]
        std::vector<double>
        computeTemperatureDerivatives() const;
    };
}


#endif //THERMOSIM_THERMALSYSTEM_H
