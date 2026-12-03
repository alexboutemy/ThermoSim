//
// Created by alexb on 03/12/2026.
//


#ifndef THERMOSIM_DIRICHLETBC_H
#define THERMOSIM_DIRICHLETBC_H

#include "BoundaryCondition.h"

namespace thermosim::physics::boundary {

    class DirichletBC final : public BoundaryCondition {
    private:
        double temperature_;

    public:
        explicit DirichletBC(double temperature);

        [[nodiscard]]
        double getTemperature() const {
            return temperature_;
        }

        [[nodiscard]]
        double computeHeatFlux(const Cell& cell) const override;
    };

}


#endif //THERMOSIM_DIRICHLETBC_H
