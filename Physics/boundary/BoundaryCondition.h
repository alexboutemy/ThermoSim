//
// Created by alexb on 27/11/2026.
//

#ifndef THERMOSIM_BOUNDARYCONDITION_H
#define THERMOSIM_BOUNDARYCONDITION_H

#pragma once

namespace thermosim::mesh {
    class Cell;
}

namespace thermosim::physics::boundary {

    class BoundaryCondition {
    public:
        virtual ~BoundaryCondition() = default;

        [[nodiscard]]
        virtual double computeHeatFlux(
            const mesh::Cell& cell
        ) const = 0;
    };

}

#endif //THERMOSIM_BOUNDARYCONDITION_H
