//
// Created by alexb on 08/12/2026.
//
#include <limits>
#include <stdexcept>

#include <gtest/gtest.h>

#include "Cell.h"
#include "Material.h"
#include "NeumannBC.h"

using thermosim::physics::Material;
using thermosim::physics::boundary::NeumannBC;

namespace {
    // Typical properties of 6061-T6 aluminium from the Kaiser Aluminum datasheet.
    constexpr double aluminiumConductivity = 167.0; // W/(m K)
    constexpr double aluminiumDensity = 2700.0; // kg/m^3
    constexpr double aluminiumSpecificHeatCapacity = 896.0; // J/(kg K) at 100 C

    constexpr double copperConductivity = 400.0; // W/(m K)
    constexpr double copperDensity = 8960.0; // kg/m^3
    constexpr double copperSpecificHeatCapacity = 385.0; // J/(kg K)

    constexpr double positiveHeatFluxDensity = 1.0; // W/m^2
    constexpr double negativeHeatFluxDensity = -1.0; // W/m^2
    constexpr double zeroHeatFluxDensity = 0.0; // W/m^2
    constexpr double infiniteHeatFluxDensity = std::numeric_limits<double>::infinity();
    constexpr double nanHeatFluxDensity = std::numeric_limits<double>::quiet_NaN();
    constexpr double zeroThermalPower = 0.0; // W
    constexpr double doublingFactor = 2.0;

    constexpr double cellTemperature = 293.15; // K
    constexpr double cellLength = 0.10; // m
    constexpr double cellArea = 1.0e-4; // m^2

    const Material aluminium(aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity);
    const Cell cell(aluminium, cellTemperature, cellLength, cellArea);
}

TEST(NeumannBCTest, ConstructorAcceptsPositiveHeatFluxDensity) {
    const NeumannBC boundary(positiveHeatFluxDensity);
    EXPECT_DOUBLE_EQ(boundary.getHeatFluxDensity(), positiveHeatFluxDensity);
}

TEST(NeumannBCTest, ConstructorAcceptsNegativeHeatFluxDensity) {
    const NeumannBC boundary(negativeHeatFluxDensity);
    EXPECT_DOUBLE_EQ(boundary.getHeatFluxDensity(), negativeHeatFluxDensity);
}

TEST(NeumannBCTest, ConstructorAcceptsZeroHeatFluxDensity) {
    const NeumannBC boundary(zeroHeatFluxDensity);
    EXPECT_DOUBLE_EQ(boundary.getHeatFluxDensity(), zeroHeatFluxDensity);
}

TEST(NeumannBCTest, ConstructorThrowsOnPlusInfiniteHeatFluxDensity) {
    EXPECT_THROW(
        NeumannBC boundary(infiniteHeatFluxDensity),
        std::invalid_argument
    );
}

TEST(NeumannBCTest, ConstructorThrowsOnMinusInfiniteHeatFluxDensity) {
    EXPECT_THROW(
        NeumannBC boundary(-infiniteHeatFluxDensity),
        std::invalid_argument
    );
}

TEST(NeumannBCTest, ConstructorThrowsOnNaNHeatFluxDensity) {
    EXPECT_THROW(
        NeumannBC boundary(nanHeatFluxDensity),
        std::invalid_argument
    );
}
TEST(NeumannBCTest, ComputesPositiveThermalPower) {
    const NeumannBC boundary(positiveHeatFluxDensity);

    EXPECT_GT(boundary.computeHeatFlux(cell), zeroThermalPower);
}

TEST(NeumannBCTest, ComputesNegativeThermalPower) {
    const NeumannBC boundary(negativeHeatFluxDensity);

    EXPECT_LT(boundary.computeHeatFlux(cell), zeroThermalPower);
}

TEST(NeumannBCTest, ComputesZeroThermalPowerForZeroHeatFluxDensity) {
    const NeumannBC boundary(zeroHeatFluxDensity);

    EXPECT_DOUBLE_EQ(boundary.computeHeatFlux(cell), zeroThermalPower);
}

TEST(NeumannBCTest, ComputesExpectedThermalPower) {
    // Arrange
    const NeumannBC boundary(positiveHeatFluxDensity);
    constexpr double expectedPower = 1.0e-4; // W

    // Act
    const double actualPower = boundary.computeHeatFlux(cell);

    // Assert
    EXPECT_DOUBLE_EQ(actualPower, expectedPower);
}

TEST(NeumannBCTest, DoublingAreaDoublesThermalPower) {

    // Arrange
    const Cell cellWithDoubledArea(
        aluminium,
        cellTemperature,
        cellLength,
        doublingFactor * cellArea
    );

    const NeumannBC boundary(positiveHeatFluxDensity);

    // Act
    const double originalPower = boundary.computeHeatFlux(cell);

    const double doubledAreaPower = boundary.computeHeatFlux(cellWithDoubledArea);

    // Assert
    EXPECT_DOUBLE_EQ(
        doubledAreaPower,
        doublingFactor * originalPower
    );
}

TEST(NeumannBCTest, DoublingHeatFluxDensityDoublesThermalPower) {
    // Arrange

    const NeumannBC boundary(positiveHeatFluxDensity);

    const NeumannBC boundaryWithDoubledHeatFluxDensity(doublingFactor * positiveHeatFluxDensity);

    // Act
    const double originalPower = boundary.computeHeatFlux(cell);

    const double doubledPower = boundaryWithDoubledHeatFluxDensity.computeHeatFlux(cell);

    // Assert
    EXPECT_DOUBLE_EQ(doubledPower, doublingFactor * originalPower);
}

TEST(NeumannBCTest, ThermalPowerIsIndependentOfCellTemperature) {
    // Arrange
    const Cell hotterCell(
        aluminium,
        doublingFactor * cellTemperature,
        cellLength,
        cellArea
    );

    const NeumannBC boundary(positiveHeatFluxDensity);

    // Act
    const double originalPower = boundary.computeHeatFlux(cell);
    const double hotterCellPower = boundary.computeHeatFlux(hotterCell);

    // Assert
    EXPECT_DOUBLE_EQ(hotterCellPower, originalPower);
}
TEST(NeumannBCTest, ThermalPowerIsIndependentOfCellLength) {
    // Arrange
    const Cell longerCell(
        aluminium,
        cellTemperature,
        doublingFactor * cellLength,
        cellArea
    );

    const NeumannBC boundary(positiveHeatFluxDensity);

    // Act
    const double originalPower = boundary.computeHeatFlux(cell);
    const double longerCellPower = boundary.computeHeatFlux(longerCell);

    // Assert
    EXPECT_DOUBLE_EQ(longerCellPower, originalPower);
}

TEST(NeumannBCTest, ThermalPowerIsIndependentOfMaterial) {
    // Arrange
    const Material copper(copperConductivity, copperDensity, copperSpecificHeatCapacity);

    const Cell copperCell(
        copper,
        cellTemperature,
        cellLength,
        cellArea
    );

    const NeumannBC boundary(positiveHeatFluxDensity);

    // Act
    const double aluminiumPower = boundary.computeHeatFlux(cell);
    const double copperPower = boundary.computeHeatFlux(copperCell);

    // Assert
    EXPECT_DOUBLE_EQ(copperPower, aluminiumPower);
}