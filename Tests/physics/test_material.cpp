//
// Created by alexb on 14/11/2026.
//
#include <gtest/gtest.h>
#include "Material.h"

using thermosim::physics::Material;

TEST(MaterialTest, ConstructorAcceptsValidValues) {
    Material aluminium(205.0, 2700.0, 900.0);

    EXPECT_DOUBLE_EQ(aluminium.getConductivity(), 205.0);
    EXPECT_DOUBLE_EQ(aluminium.getDensity(), 2700.0);
    EXPECT_DOUBLE_EQ(aluminium.getSpecificHeatCapacity_(), 900.0);
}