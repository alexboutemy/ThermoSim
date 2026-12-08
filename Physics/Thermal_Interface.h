//
// Created by alexb on 08/12/2026.
//

#ifndef THERMOSIM_THERMAL_INTERFACE_H
#define THERMOSIM_THERMAL_INTERFACE_H

#include "Cell.h"

namespace thermosim::physics {

    class ThermalInterface final {
    public:
        [[nodiscard]] static double computeHalfCellResistance(const Cell& cell, double crossSection);
        static double computeThermalResistance(const Cell& leftCell, const Cell& rightCell);
        [[nodiscard]] static double computeHeatFlux(const Cell& leftCell, const Cell& rightCell);
    };

}

#endif //THERMOSIM_THERMAL_INTERFACE_H
