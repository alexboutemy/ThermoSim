//
// Created by alexb on 09/12/2026.
//

#include <limits>
#include <stdexcept>

#include <gtest/gtest.h>

#include "../NumericValidation.h"

namespace {

using thermosim::validation::validateNonNegative;
using thermosim::validation::validateNotNanAndFinite;
using thermosim::validation::validateStrictlyPositive;

constexpr auto valueName = "Test value";
constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double nan = std::numeric_limits<double>::quiet_NaN();
constexpr double maxFinite = std::numeric_limits<double>::max();

TEST(NumericValidationTest, FiniteCheckAcceptsFiniteValues) {
    EXPECT_NO_THROW(validateNotNanAndFinite(-maxFinite, valueName));
    EXPECT_NO_THROW(validateNotNanAndFinite(0.0, valueName));
    EXPECT_NO_THROW(validateNotNanAndFinite(maxFinite, valueName));
}

TEST(NumericValidationTest, FiniteCheckRejectsNaN) {
    EXPECT_THROW(validateNotNanAndFinite(nan, valueName), std::runtime_error);
}

TEST(NumericValidationTest, FiniteCheckRejectsBothInfinities) {
    EXPECT_THROW(validateNotNanAndFinite(infinity, valueName), std::overflow_error);
    EXPECT_THROW(validateNotNanAndFinite(-infinity, valueName), std::overflow_error);
}

TEST(NumericValidationTest, StrictlyPositiveCheckAcceptsPositiveValue) {
    EXPECT_NO_THROW(validateStrictlyPositive(0.5, valueName));
}

TEST(NumericValidationTest, StrictlyPositiveCheckRejectsBothSignedZeros) {
    EXPECT_THROW(validateStrictlyPositive(0.0, valueName), std::runtime_error);
    EXPECT_THROW(validateStrictlyPositive(-0.0, valueName), std::runtime_error);
}

TEST(NumericValidationTest, StrictlyPositiveCheckRejectsNegativeValueAndNaN) {
    EXPECT_THROW(validateStrictlyPositive(-0.5, valueName), std::runtime_error);
    EXPECT_THROW(validateStrictlyPositive(nan, valueName), std::runtime_error);
}

TEST(NumericValidationTest, NonNegativeCheckAcceptsPositiveValueAndBothSignedZeros) {
    EXPECT_NO_THROW(validateNonNegative(0.5, valueName));
    EXPECT_NO_THROW(validateNonNegative(0.0, valueName));
    EXPECT_NO_THROW(validateNonNegative(-0.0, valueName));
}

TEST(NumericValidationTest, NonNegativeCheckRejectsNegativeValueAndNaN) {
    EXPECT_THROW(validateNonNegative(-0.5, valueName), std::runtime_error);
    EXPECT_THROW(validateNonNegative(nan, valueName), std::runtime_error);
}

} // namespace
