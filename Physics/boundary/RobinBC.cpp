//
// Created by alexb on 04/12/2026.
//

#include "BoundaryCondition.h"
#include "Cell.h"
#include <stdexcept>

namespace thermosim::physics::boundary {

    class RobinBC final : public BoundaryCondition {
    private:
        double ambientTemperature_;
        double heatTransferCoefficient_;

    public:
        RobinBC(
            double ambientTemperature,
            double heatTransferCoefficient
        ):ambientTemperature_(ambientTemperature),heatTransferCoefficient_(heatTransferCoefficient) {
            if (!std::isfinite(ambientTemperature_) || ambientTemperature_ < 0.0) {
                throw std::invalid_argument(
                    "Ambient temperature must be finite and non-negative."
                );
    }

            if (!std::isfinite(heatTransferCoefficient_) || heatTransferCoefficient_ < 0.0) {
                throw std::invalid_argument(
                    "Heat transfer coefficient must be finite and non-negative."
                );
                }
        }

        [[nodiscard]]
        double getAmbientTemperature() const {
            return ambientTemperature_;
        }

        [[nodiscard]]
        double getHeatTransferCoefficient() const {
            return heatTransferCoefficient_;
        }

        [[nodiscard]]
        double computeHeatFlux(
            const Cell& cell
        ) const override {
            const double conductivity= cell.getMaterial().getConductivity();
            const double area=cell.getCrossSectionArea();
            const double delta_x=cell.getLength();
            const double Tc=cell.getTemperature();
            const double T_infinite=ambientTemperature_;
            const double h=heatTransferCoefficient_;

            return (2*conductivity*h*area*(T_infinite-Tc))/(2*conductivity+h*delta_x);
        }
    };

}
