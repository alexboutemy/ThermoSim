//
// Created by alexb on 14/11/2026.
//
#include <stdexcept>
#include <gtest/gtest.h>
#include "Material.h"

using thermosim::physics::Material;

TEST(MaterialTest, ConstructorAcceptsValidValues) {
    Material aluminium(205.0, 2700.0, 900.0);

    EXPECT_DOUBLE_EQ(aluminium.getConductivity(), 205.0);
    EXPECT_DOUBLE_EQ(aluminium.getDensity(), 2700.0);
    EXPECT_DOUBLE_EQ(aluminium.getSpecificHeatCapacity_(), 900.0);
}

TEST(MaterialTest, ConstructorRejectsNullConductivity) {
    EXPECT_THROW(
        Material(0, 2700.0, 900.0),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNegativeConductivity) {
    EXPECT_THROW(
        Material(-205.0, 2700.0, 900.0),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNullDensity) {
    EXPECT_THROW(
        Material(205.0, 0, 900.0),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNegativeDensity) {
    EXPECT_THROW(
        Material(205.0, -2700.0, 900.0),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNullSpecificHeatCapacity) {

    EXPECT_THROW(
        Material(205.0, 2700.0, 0),
        std::invalid_argument
    );
}

TEST(MaterialTest, ConstructorRejectsNegativeSpecificHeatCapacity) {

    EXPECT_THROW(
        Material(205.0, 2700.0, -900.0),
        std::invalid_argument
    );
}