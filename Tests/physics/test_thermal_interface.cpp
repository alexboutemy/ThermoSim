//
// Created by alexb on 09/12/2026.
//

#include <limits>
#include <stdexcept>

#include <gtest/gtest.h>

#include "Thermal_Interface.h"

namespace {

using thermosim::physics::Material;
using thermosim::physics::ThermalInterface;

constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double nan = std::numeric_limits<double>::quiet_NaN();
constexpr double maxFinite = std::numeric_limits<double>::max();
constexpr double minNormal = std::numeric_limits<double>::min();

// Material properties from the Neumann boundary condition tests.
constexpr double aluminiumConductivity = 167.0;
constexpr double aluminiumDensity = 2700.0;
constexpr double aluminiumSpecificHeatCapacity = 896.0;
constexpr double copperConductivity = 400.0;
constexpr double copperDensity = 8960.0;
constexpr double copperSpecificHeatCapacity = 385.0;

constexpr double leftTemperature = 330.0;
constexpr double rightTemperature = 300.0;
constexpr double cellLength = 4.0;
constexpr double leftArea = 4.0;
constexpr double rightArea = 2.0;
constexpr double unitArea = 1.0;
constexpr double unitLength = 1.0;
constexpr double absoluteZero = 0.0;
constexpr double referenceDensity = 1.0;
constexpr double referenceSpecificHeatCapacity = 1.0;

const Material aluminium{aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity};
const Material copper{copperConductivity, copperDensity, copperSpecificHeatCapacity};
const Cell left{aluminium, leftTemperature, cellLength, leftArea};
const Cell right{copper, rightTemperature, cellLength, rightArea};

TEST(ThermalInterfaceTest, HalfCellResistanceUsesSuppliedCrossSection) {
    EXPECT_DOUBLE_EQ(ThermalInterface::computeHalfCellResistance(left, rightArea), 1.0 / 167.0);
    EXPECT_DOUBLE_EQ(ThermalInterface::computeHalfCellResistance(left, leftArea), 1.0 / 334.0);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsNonPositiveCrossSection) {
    for (const double area : {0.0, -0.0, -1.0}) {
        EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(left, area), std::runtime_error);
    }
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsNaNCrossSection) {
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(left, nan), std::runtime_error);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsInfiniteCrossSection) {
    for (const double area : {infinity, -infinity}) {
        EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(left, area), std::overflow_error);
    }
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsDenominatorOverflow) {
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(left, maxFinite), std::overflow_error);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsDenominatorUnderflowToZero) {
    const Material material{minNormal, referenceDensity, referenceSpecificHeatCapacity};
    const Cell cell{material, rightTemperature, unitLength, unitArea};
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(cell, minNormal), std::runtime_error);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsNaNLength) {
    const Cell cell{aluminium, rightTemperature, nan, unitArea};
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(cell, unitArea), std::runtime_error);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsInfiniteLength) {
    const Cell cell{aluminium, rightTemperature, infinity, unitArea};
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(cell, unitArea), std::overflow_error);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsQuotientOverflow) {
    const Cell cell{aluminium, rightTemperature, maxFinite, unitArea};
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(cell, 1.0 / 1024.0), std::overflow_error);
}

TEST(ThermalInterfaceTest, HalfCellResistanceRejectsQuotientUnderflowToZero) {
    const Cell cell{aluminium, rightTemperature, minNormal, unitArea};
    EXPECT_THROW((void)ThermalInterface::computeHalfCellResistance(cell, maxFinite / 512.0), std::runtime_error);
}

TEST(ThermalInterfaceTest, TotalResistanceAddsBothHalvesUsingSmallerArea) {
    EXPECT_DOUBLE_EQ(ThermalInterface::computeThermalResistance(left, right), 567.0 / 66800.0);
    EXPECT_DOUBLE_EQ(ThermalInterface::computeThermalResistance(right, left), 567.0 / 66800.0);
}

TEST(ThermalInterfaceTest, TotalResistanceAcceptsEqualAreas) {
    const Cell cell{aluminium, leftTemperature, cellLength, rightArea};
    EXPECT_DOUBLE_EQ(ThermalInterface::computeThermalResistance(cell, right), 567.0 / 66800.0);
}

TEST(ThermalInterfaceTest, TotalResistancePropagatesInvalidHalfCellResistance) {
    const Cell cell{aluminium, rightTemperature, nan, rightArea};
    EXPECT_THROW((void)ThermalInterface::computeThermalResistance(left, cell), std::runtime_error);
}

TEST(ThermalInterfaceTest, TotalResistanceRejectsOverflowWhenAddingFiniteHalves) {
    constexpr double conductivity = 0.5;
    const Material material{conductivity, referenceDensity, referenceSpecificHeatCapacity};
    const Cell cell{material, rightTemperature, maxFinite, unitArea};
    EXPECT_THROW((void)ThermalInterface::computeThermalResistance(cell, cell), std::overflow_error);
}

TEST(ThermalInterfaceTest, HeatFluxChangesSignWhenCellsAreSwapped) {
    EXPECT_DOUBLE_EQ(ThermalInterface::computeHeatFlux(left, right), 2004000.0 / 567.0);
    EXPECT_DOUBLE_EQ(ThermalInterface::computeHeatFlux(right, left), -2004000.0 / 567.0);
}

TEST(ThermalInterfaceTest, HeatFluxIsZeroAtEqualTemperatures) {
    const Cell cell{aluminium, rightTemperature, cellLength, leftArea};
    EXPECT_DOUBLE_EQ(ThermalInterface::computeHeatFlux(cell, right), 0.0);
}

TEST(ThermalInterfaceTest, HeatFluxRejectsNaNTemperatureDifference) {
    const Cell cell{aluminium, infinity, cellLength, leftArea};
    EXPECT_THROW((void)ThermalInterface::computeHeatFlux(cell, cell), std::runtime_error);
}

TEST(ThermalInterfaceTest, HeatFluxRejectsBothInfiniteResults) {
    const Cell cell{aluminium, maxFinite, cellLength, leftArea};
    const Cell cold{copper, absoluteZero, cellLength, rightArea};
    EXPECT_THROW((void)ThermalInterface::computeHeatFlux(cell, cold), std::overflow_error);
    EXPECT_THROW((void)ThermalInterface::computeHeatFlux(cold, cell), std::overflow_error);
}

TEST(ThermalInterfaceTest, HeatFluxPropagatesInvalidThermalResistance) {
    const Cell cell{aluminium, rightTemperature, infinity, rightArea};
    EXPECT_THROW((void)ThermalInterface::computeHeatFlux(left, cell), std::overflow_error);
}

TEST(ThermalInterfaceTest, DoublingLengthDoublesResistance) {
    const Cell longerCell{aluminium,leftTemperature,2.0 * cellLength,leftArea};
    const double originalResistance = ThermalInterface::computeHalfCellResistance(left, rightArea);
    const double newResistance = ThermalInterface::computeHalfCellResistance(longerCell, rightArea);
    EXPECT_DOUBLE_EQ(newResistance, 2.0 * originalResistance);
}

TEST(ThermalInterfaceTest, DoublingConductivityHalvesResistance) {
    const Material conductiveMaterial{2.0 * aluminiumConductivity,aluminiumDensity,aluminiumSpecificHeatCapacity};
    const Cell conductiveCell{conductiveMaterial,leftTemperature,cellLength,leftArea};
    const double originalResistance = ThermalInterface::computeHalfCellResistance(left, rightArea);
    const double newResistance = ThermalInterface::computeHalfCellResistance(conductiveCell, rightArea);
    EXPECT_DOUBLE_EQ(newResistance, originalResistance / 2.0);
}

TEST(ThermalInterfaceTest, DoublingTemperatureDifferenceDoublesHeatFlux) {
    const Cell hotterCell{aluminium,rightTemperature+ 2.0 * (leftTemperature - rightTemperature),cellLength,leftArea};
    const double originalPower = ThermalInterface::computeHeatFlux(left, right);
    const double newPower = ThermalInterface::computeHeatFlux(hotterCell, right);
    EXPECT_DOUBLE_EQ(newPower, 2.0 * originalPower);
}

TEST(ThermalInterfaceTest, ResistanceIsIndependentOfTemperature) {
    const Cell hotterCell{aluminium,600.0,cellLength,leftArea};
    EXPECT_DOUBLE_EQ(ThermalInterface::computeThermalResistance(hotterCell, right), ThermalInterface::computeThermalResistance(left, right));
}

} // namespace
