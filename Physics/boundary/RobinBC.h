//
// Created by alexb on 04/12/2026.
//

#ifndef THERMOSIM_ROBINBC_H
#define THERMOSIM_ROBINBC_H

#include "BoundaryCondition.h"


namespace thermosim::physics::boundary {

    class RobinBC final : public BoundaryCondition {
    private:
        double ambientTemperature_;
        double heatTransferCoefficient_;

    public:
        RobinBC(
            double ambientTemperature,
            double heatTransferCoefficient
        );

        [[nodiscard]]
        double getAmbientTemperature() const;

        [[nodiscard]]
        double getHeatTransferCoefficient() const;

        [[nodiscard]]
        double computeHeatFlux(
            const Cell& cell
        ) const override;
    };

}


#endif //THERMOSIM_ROBINBC_H
