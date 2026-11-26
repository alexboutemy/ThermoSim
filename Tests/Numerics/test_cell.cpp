//
// Created by alexb on 26/11/2026.
//
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "Cell.h"
#include "Material.h"

using thermosim::physics::Material;

namespace {
// Representative aluminium properties in W/(m K), kg/m^3, and J/(kg K).
const Material aluminium(205.0, 2700.0, 900.0);

// A 10 cm long cell with a 1 cm^2 cross section at room temperature.
constexpr double roomTemperature = 293.15; // K
constexpr double cellLength = 0.10; // m
constexpr double cellArea = 1.0e-4; // m^2
}

// Constructor and input validation

TEST(CellTest, ConstructorAcceptsValidValues) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_DOUBLE_EQ(cell.getTemperature(), roomTemperature);
    EXPECT_DOUBLE_EQ(cell.getLength(), cellLength);
    EXPECT_DOUBLE_EQ(cell.getCrossSectionArea(), cellArea);
}

TEST(CellTest, ConstructorRejectNegativeTemperature) {
    EXPECT_THROW(Cell(aluminium, -roomTemperature, cellLength, cellArea),
        std::invalid_argument);
}

TEST(CellTest, ConstructorRejectNullLength) {
    EXPECT_THROW(Cell(aluminium, roomTemperature, 0.0, cellArea),
        std::invalid_argument);
}

TEST(CellTest, ConstructorRejectNegativeLength) {
    EXPECT_THROW(Cell(aluminium, roomTemperature, -cellLength, cellArea),
        std::invalid_argument);
}

TEST(CellTest, ConstructorRejectNullCrossSectionArea) {
    EXPECT_THROW(Cell(aluminium, roomTemperature, cellLength, 0.0),
        std::invalid_argument);
}

TEST(CellTest, ConstructorRejectNegativeCrossSectionArea) {
    EXPECT_THROW(Cell(aluminium, roomTemperature, cellLength, -cellArea),
        std::invalid_argument);
}

// Volume
TEST(CellTest, CellObjectHasValidVolumeValue) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_DOUBLE_EQ(cell.getVolume(), 1.0e-5);
}

TEST(CellTest, CellObjectHasValidVolumeValue2) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_THAT(cell.getVolume(), testing::Not(testing::DoubleEq(0.0)));
}

// Mass
TEST(CellTest, CellObjectHasValidMassValue) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_DOUBLE_EQ(cell.getMass(), 0.027);
}

TEST(CellTest, CellObjectHasValidMassValue2) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_THAT(cell.getMass(), testing::Not(testing::DoubleEq(0.0)));
}

// Thermal capacity
TEST(CellTest, CellObjectHasValidThermalCapacityValue) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_DOUBLE_EQ(cell.getThermalCapacity(), 24.3);
}

TEST(CellTest, CellObjectHasValidThermalCapacityValue2) {
    const Cell cell(aluminium, roomTemperature, cellLength, cellArea);
    EXPECT_THAT(cell.getThermalCapacity(), testing::Not(testing::DoubleEq(0.0)));
}