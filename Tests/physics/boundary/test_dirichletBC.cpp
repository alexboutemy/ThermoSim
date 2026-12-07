//
// Created by alexb on 07/12/2026.
//

#include <stdexcept>

#include <gtest/gtest.h>

#include "Cell.h"
#include "DirichletBC.h"
#include "Material.h"

using thermosim::physics::Material;
using thermosim::physics::boundary::DirichletBC;

namespace {
constexpr double aluminiumConductivity = 205.0; // W/(m K)
constexpr double aluminiumDensity = 2700.0; // kg/m^3
constexpr double aluminiumSpecificHeatCapacity = 900.0; // J/(kg K)

constexpr double roomTemperature = 293.15; // K
constexpr double exteriorTemperature = 300.0; // K
constexpr double negativeTemperature = -exteriorTemperature; // K
constexpr double cellLength = 0.10; // m
constexpr double cellArea = 1.0e-4; // m^2

const Material aluminium(aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity);
const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
}

TEST(DirichletBCTest, ConstructorAcceptsValidValues) {
    const DirichletBC boundary(exteriorTemperature);
    EXPECT_DOUBLE_EQ(boundary.getTemperature(), exteriorTemperature);
}

TEST(DirichletBCTest, ConstructorAcceptsTemperatureOfZero) {
    const DirichletBC boundary(0);
    EXPECT_DOUBLE_EQ(boundary.getTemperature(), 0);
}


TEST(DirichletBCTest, ConstructorThrowsOnNegativeTemperature) {
    EXPECT_THROW(DirichletBC{negativeTemperature}, std::invalid_argument);
}

TEST(DirichletBCTest, ComputesPositiveThermalPower) {
    const DirichletBC boundary(roomTemperature+100);

    EXPECT_GT(boundary.computeHeatFlux(cell), 0.0);
}

TEST(DirichletBCTest, ComputesNegativeThermalPower) {
    const DirichletBC boundary(roomTemperature-100);

    EXPECT_LT(boundary.computeHeatFlux(cell), 0.0);
}

TEST(DirichletBCTest, TestcomputeHeatFluxWithEquilibrium) {
    constexpr double expectedHeatFlux = 0.0;
    const DirichletBC boundary(roomTemperature);

    EXPECT_DOUBLE_EQ(boundary.computeHeatFlux(cell), expectedHeatFlux);
}

TEST(DirichletBCTest, MatchesAnalyticalSolution) {
    const DirichletBC boundary(exteriorTemperature);

    // Analytical reference obtained from Fourier's law.
    constexpr double expectedHeatFlux = 2.8085;

    EXPECT_NEAR(
        boundary.computeHeatFlux(cell),
        expectedHeatFlux,
        1e-9
    );
}
TEST(DirichletBCTest, DoublingAreaDoublesThermalPower) {

    // Arrange
    const Cell cellWithTwiceArea(
        aluminium,
        roomTemperature,
        cellLength,
        2.0 * cellArea
    );

    const DirichletBC boundary(exteriorTemperature);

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

TEST(DirichletBCTest, DoublingConductivityDoublesThermalPower) {
    const Material newMaterial(2*aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity);
    // Arrange
    const Cell cellWithTwiceConductivity(
        newMaterial,
        roomTemperature,
        cellLength,
        cellArea
    );

    const DirichletBC boundary(exteriorTemperature);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double doubledConductivityPower =
        boundary.computeHeatFlux(cellWithTwiceConductivity);

    // Assert
    EXPECT_DOUBLE_EQ(
        doubledConductivityPower,
        2.0 * originalPower
    );
}


TEST(DirichletBCTest, DoublingLengthHalvesThermalPower) {
    // Arrange
    const Cell cellWithTwiceLength(
        aluminium,
        roomTemperature,
        2*cellLength,
        cellArea
    );

    const DirichletBC boundary(exteriorTemperature);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double HalvedPower =
        boundary.computeHeatFlux(cellWithTwiceLength);

    // Assert
    EXPECT_DOUBLE_EQ(
        HalvedPower,
        originalPower/2.0
    );
}

TEST(DirichletBCTest, DensityDoesNotAffectThermalPower) {
    const Material newMaterial(aluminiumConductivity, 1, aluminiumSpecificHeatCapacity);
    // Arrange
    const Cell cellWithNewMaterial(
        newMaterial,
        roomTemperature,
        cellLength,
        cellArea
    );

    const DirichletBC boundary(exteriorTemperature);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double newMaterialPower =
        boundary.computeHeatFlux(cellWithNewMaterial);

    // Assert
    EXPECT_DOUBLE_EQ(
        newMaterialPower,
        originalPower
    );
}

TEST(DirichletBCTest, SpecificHeatCapacityDoesNotAffectThermalPower) {
    const Material newMaterial(aluminiumConductivity, aluminiumDensity, 1);
    // Arrange
    const Cell cellWithNewMaterial(
        newMaterial,
        roomTemperature,
        cellLength,
        cellArea
    );

    const DirichletBC boundary(exteriorTemperature);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double newMaterialPower =
        boundary.computeHeatFlux(cellWithNewMaterial);

    // Assert
    EXPECT_DOUBLE_EQ(
        newMaterialPower,
        originalPower
    );
}

TEST(DirichletBCTest, DoublingTemperatureDifferenceDoublesThermalPower) {

    // Arrange
    constexpr double temperatureDifference =
        exteriorTemperature - roomTemperature;

    constexpr double newExteriorTemperature =
        roomTemperature + 2.0 * temperatureDifference;

    const DirichletBC boundary(exteriorTemperature);
    const DirichletBC newBoundary(newExteriorTemperature);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double newPower =
        newBoundary.computeHeatFlux(cell);

    // Assert
    EXPECT_NEAR(
        newPower,
        2.0 * originalPower,
        1e-9
    );
}

TEST(DirichletBCTest, ReversingTemperatureGradientReversesThermalPower) {

    // Arrange
    constexpr double temperatureDifference =
        exteriorTemperature - roomTemperature;

    constexpr double newExteriorTemperature =
        roomTemperature - temperatureDifference;

    const DirichletBC boundary(exteriorTemperature);
    const DirichletBC newBoundary(newExteriorTemperature);

    // Act
    const double originalPower =
        boundary.computeHeatFlux(cell);

    const double newPower =
        newBoundary.computeHeatFlux(cell);

    // Assert
    EXPECT_NEAR(
        newPower,
        -originalPower,
        1e-9
    );
}