//
// Created by alexb on 07/12/2026.
//

#include <limits>
#include <stdexcept>

#include <gtest/gtest.h>

#include "Cell.h"
#include "RobinBC.h"
#include "Material.h"

using thermosim::physics::Material;
using thermosim::physics::boundary::RobinBC;

namespace {
    // Typical properties of 6061-T6 aluminium from the Kaiser Aluminum datasheet.
    constexpr double aluminiumConductivity = 167.0; // W/(m K)
    constexpr double aluminiumDensity = 2700.0; // kg/m^3
    constexpr double aluminiumSpecificHeatCapacity = 896.0; // J/(kg K) at 100 C

    constexpr double zeroTemperature = 0.0; // K
    constexpr double exteriorTemperature = 300.0; // K
    constexpr double temperatureDifference = 10.0; // K
    constexpr double naturalConvectionCoefficient = 10.0; // W/(m^2 K)
    constexpr double forcedConvectionCoefficient = 100.0; // W/(m^2 K)
    constexpr double zeroHeatTransferCoefficient = 0.0; // W/(m^2 K)

    constexpr double cellTemperature = 293.15; // K
    constexpr double cellLength = 0.10; // m
    constexpr double cellArea = 1.0e-4; // m^2

    const Material aluminium(aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity);
    const Cell cell(aluminium, cellTemperature, cellLength, cellArea);
}

TEST(RobinBCTest, ConstructorAcceptsValidValues) {
    const RobinBC boundary(exteriorTemperature, naturalConvectionCoefficient);
    EXPECT_DOUBLE_EQ(boundary.getAmbientTemperature(), exteriorTemperature);
    EXPECT_DOUBLE_EQ(boundary.getHeatTransferCoefficient(), naturalConvectionCoefficient);

}

TEST(RobinBCTest, ConstructorAcceptsTemperatureOfZeros) {
    const RobinBC boundary(zeroTemperature, naturalConvectionCoefficient);
    EXPECT_DOUBLE_EQ(boundary.getAmbientTemperature(), zeroTemperature);
}

TEST(RobinBCTest, ConstructorAcceptsHeatTransferCoefficientOfZeros) {
    const RobinBC boundary(exteriorTemperature, zeroHeatTransferCoefficient);
    EXPECT_DOUBLE_EQ(boundary.getHeatTransferCoefficient(), zeroHeatTransferCoefficient);
}


TEST(RobinBCTest, ConstructorThrowsOnNegativeTemperature) {
    EXPECT_THROW(RobinBC(-exteriorTemperature, naturalConvectionCoefficient), std::invalid_argument);
}

TEST(RobinBCTest, ConstructorThrowsOnNegativeHeatTransferCoefficient) {
    EXPECT_THROW(RobinBC(exteriorTemperature, -naturalConvectionCoefficient), std::invalid_argument);
}

TEST(RobinBCTest, ConstructorThrowsOnBothNegativeValues) {
    EXPECT_THROW(RobinBC(-exteriorTemperature, -naturalConvectionCoefficient), std::invalid_argument);
}

TEST(RobinBCTest, ConstructorThrowsOnInfiniteTemperature) {
    EXPECT_THROW(
        RobinBC(std::numeric_limits<double>::infinity(), naturalConvectionCoefficient),
        std::invalid_argument
    );
}

TEST(RobinBCTest, ConstructorThrowsOnNaNTemperature) {
    EXPECT_THROW(
        RobinBC(std::numeric_limits<double>::quiet_NaN(), naturalConvectionCoefficient),
        std::invalid_argument
    );
}

TEST(RobinBCTest, ConstructorThrowsOnInfiniteHeatTransferCoefficient) {
    EXPECT_THROW(
        RobinBC(
            exteriorTemperature,
            std::numeric_limits<double>::infinity()
        ),
        std::invalid_argument
    );
}

TEST(RobinBCTest, ConstructorThrowsOnNaNHeatTransferCoefficient) {
    EXPECT_THROW(
        RobinBC(
            exteriorTemperature,
            std::numeric_limits<double>::quiet_NaN()
        ),
        std::invalid_argument
    );
}

TEST(RobinBCTest, ComputesPositiveThermalPower) {
    const RobinBC boundary(cellTemperature + temperatureDifference, naturalConvectionCoefficient);

    EXPECT_GT(boundary.computeHeatFlux(cell), 0.0);
}

TEST(RobinBCTest, ComputesNegativeThermalPower) {
    const RobinBC boundary(cellTemperature - temperatureDifference, naturalConvectionCoefficient);

    EXPECT_LT(boundary.computeHeatFlux(cell), 0.0);
}

TEST(RobinBCTest, TestcomputeHeatFluxWithEquilibrium) {
    const RobinBC boundary(cellTemperature, naturalConvectionCoefficient);

    EXPECT_DOUBLE_EQ(boundary.computeHeatFlux(cell), 0.0);
}

TEST(RobinBCTest, ZeroHeatTransferCoefficientProducesZeroPower) {
    // Arrange
    const RobinBC boundary(exteriorTemperature, zeroHeatTransferCoefficient);

    // Act
    const double power = boundary.computeHeatFlux(cell);

    // Assert
    EXPECT_DOUBLE_EQ(power, 0.0);
}

TEST(RobinBCTest, ComputesExpectedThermalPower) {
    // Arrange
    constexpr double referenceCellTemperature = 300.0; // K
    constexpr double referenceAmbientTemperature = 320.0; // K
    constexpr double referenceCellLength = 0.20; // m
    constexpr double referenceCellArea = 0.01; // m^2
    constexpr double powerTolerance = 1e-10; // W

    const Cell referenceCell(
        aluminium,
        referenceCellTemperature,
        referenceCellLength,
        referenceCellArea
    );

    const RobinBC boundary(referenceAmbientTemperature, forcedConvectionCoefficient);

    // From the series thermal resistances L/(2*k*A) and 1/(h*A).
    constexpr double expectedPower = 18.870056497175142; // W

    // Act
    const double actualPower =
        boundary.computeHeatFlux(referenceCell);

    // Assert
    EXPECT_NEAR(actualPower, expectedPower, powerTolerance);
}

TEST(RobinBCTest, DoublingAreaDoublesThermalPower) {

    // Arrange
    const Cell cellWithTwiceArea(
        aluminium,
        cellTemperature,
        cellLength,
        2.0 * cellArea
    );

    const RobinBC boundary(exteriorTemperature, naturalConvectionCoefficient);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double doubledAreaPower =
        boundary.computeHeatFlux(cellWithTwiceArea);

    // Assert
    EXPECT_DOUBLE_EQ(
        doubledAreaPower,
        2.0 * originalPower
    );
}

TEST(RobinBCTest, DoublingTemperatureDifferenceDoublesThermalPower) {
    // Arrange

    const RobinBC boundary(
        cellTemperature + temperatureDifference,
        naturalConvectionCoefficient
    );

    const RobinBC boundaryWithTwiceDifference(
        cellTemperature + 2.0 * temperatureDifference,
        naturalConvectionCoefficient
    );

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double doubledPower =
        boundaryWithTwiceDifference.computeHeatFlux(cell);

    // Assert
    EXPECT_DOUBLE_EQ(doubledPower, 2.0 * originalPower);
}

TEST(RobinBCTest, ReversingTemperatureDifferenceReversesThermalPower) {
    // Arrange

    const RobinBC hotBoundary(
        cellTemperature + temperatureDifference,
        naturalConvectionCoefficient
    );

    const RobinBC coldBoundary(
        cellTemperature - temperatureDifference,
        naturalConvectionCoefficient
    );

    // Act
    const double heatingPower =
        hotBoundary.computeHeatFlux(cell);

    const double coolingPower =
        coldBoundary.computeHeatFlux(cell);

    // Assert
    EXPECT_DOUBLE_EQ(heatingPower, -coolingPower);
}

TEST(RobinBCTest, IncreasingHeatTransferCoefficientIncreasesThermalPower) {
    // Arrange
    const RobinBC weakConvection(
        exteriorTemperature,
        naturalConvectionCoefficient
    );

    const RobinBC strongConvection(
        exteriorTemperature,
        forcedConvectionCoefficient
    );

    // Act
    const double weakPower =
        weakConvection.computeHeatFlux(cell);

    const double strongPower =
        strongConvection.computeHeatFlux(cell);

    // Assert
    EXPECT_GT(strongPower, weakPower);
}
