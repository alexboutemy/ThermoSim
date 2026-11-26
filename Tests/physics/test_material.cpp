//
// Created by alexb on 14/11/2026.
//
#include <stdexcept>
#include <gtest/gtest.h>
#include "Material.h"

using thermosim::physics::Material;

namespace {
// Representative aluminium properties.
constexpr double aluminiumConductivity = 205.0; // W/(m K)
constexpr double aluminiumDensity = 2700.0; // kg/m^3
constexpr double aluminiumSpecificHeatCapacity = 900.0; // J/(kg K)
}

// Constructor and property getters
TEST(MaterialTest, ConstructorAcceptsValidValues) {
    const Material aluminium(aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity);

    EXPECT_DOUBLE_EQ(aluminium.getConductivity(), aluminiumConductivity);
    EXPECT_DOUBLE_EQ(aluminium.getDensity(), aluminiumDensity);
    EXPECT_DOUBLE_EQ(aluminium.getSpecificHeatCapacity_(), aluminiumSpecificHeatCapacity);
}

// Conductivity validation
TEST(MaterialTest, ConstructorRejectsNullConductivity) {
    EXPECT_THROW(
        Material(0.0, aluminiumDensity, aluminiumSpecificHeatCapacity),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNegativeConductivity) {
    EXPECT_THROW(
        Material(-aluminiumConductivity, aluminiumDensity, aluminiumSpecificHeatCapacity),
        std::invalid_argument
    );
}

// Density validation
TEST(MaterialTest, ConstructorRejectsNullDensity) {
    EXPECT_THROW(
        Material(aluminiumConductivity, 0.0, aluminiumSpecificHeatCapacity),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNegativeDensity) {
    EXPECT_THROW(
        Material(aluminiumConductivity, -aluminiumDensity, aluminiumSpecificHeatCapacity),
        std::invalid_argument
    );
}

// Specific heat capacity validation
TEST(MaterialTest, ConstructorRejectsNullSpecificHeatCapacity) {
    EXPECT_THROW(
        Material(aluminiumConductivity, aluminiumDensity, 0.0),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNegativeSpecificHeatCapacity) {
    EXPECT_THROW(
        Material(aluminiumConductivity, aluminiumDensity, -aluminiumSpecificHeatCapacity),
        std::invalid_argument
    );
}