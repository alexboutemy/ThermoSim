//
// Created by alexb on 03/12/2026.
//

#ifndef THERMOSIM_NEUMANNBC_H
#define THERMOSIM_NEUMANNBC_H

#include "BoundaryCondition.h"
namespace thermosim::physics::boundary {

    class NeumannBC final : public BoundaryCondition {

    private:
        double heatFluxDensity_;

    public:
        explicit NeumannBC(double heatFluxDensity);

        [[nodiscard]]
        double getHeatFluxDensity() const;

        [[nodiscard]]
        double computeHeatFlux(const Cell& cell) const override;
    };

}

#endif //THERMOSIM_NEUMANNBC_H
