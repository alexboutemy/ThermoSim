//
// Created by alexb on 14/11/2026.
//

#ifndef THERMOSIM_MATERIAL_H
#define THERMOSIM_MATERIAL_H
#include <cmath>
#include <stdexcept>

#pragma once


namespace thermosim::physics {
    class Material {
    private:
        double conductivity_;
        double density_;
        double specificHeatCapacity_;


    public:

        Material(const double cond, const double d, const double cap) : conductivity_(cond), density_(d),specificHeatCapacity_(cap)
        {
            if (!std::isfinite(cond) || cond <= 0) {
                throw std::invalid_argument(
                    "Conductivity must be finite and positive"
                );
            }

            if (!std::isfinite(d) || d <= 0) {
                throw std::invalid_argument(
                    "Density must be finite and positive"
                );
            }

            if (!std::isfinite(cap) || cap <= 0) {
                throw std::invalid_argument(
                    "Heat capacity must be finite and positive"
                );
            }
        }

        [[nodiscard]] double getConductivity() const {
            return conductivity_;
        }

        [[nodiscard]] double getDensity() const {
            return density_;
        }

        [[nodiscard]] double getSpecificHeatCapacity_() const {
            return specificHeatCapacity_;
        }
    };
};
#endif //THERMOSIM_MATERIAL_H
