#pragma once

#include <cmath>
#include <stdexcept>
#include <string>

namespace thermosim::validation {

    namespace detail {

        inline void validateNotNaN(double value, const char* name) {
            if (std::isnan(value)) {
                throw std::runtime_error(std::string(name) + " is NaN.");
            }
        }

        inline void validateNotInfinite(double value, const char* name) {
            if (std::isinf(value)) {
                throw std::overflow_error(std::string(name) + " must be finite.");
            }
        }

    }

    inline void validateNotNanAndFinite(double value, const char* name) {
        detail::validateNotNaN(value, name);
        detail::validateNotInfinite(value, name);
    }

    inline void validateStrictlyPositive(double value, const char* name) {
        if (!(value > 0.0)) {
            throw std::runtime_error(std::string(name) + " must be strictly positive.");
        }
    }

    inline void validateNonNegative(double value, const char* name) {
        if (!(value >= 0.0)) {
            throw std::runtime_error(std::string(name) + " must be non-negative.");
        }
    }

}
