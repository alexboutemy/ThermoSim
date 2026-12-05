//
// Created by alexb on 05/12/2026.
//

#include <type_traits>
#include <gtest/gtest.h>
#include "BoundaryCondition.h"
using thermosim::physics::boundary::BoundaryCondition;

TEST(BoundaryConditionTest, IsAbstract) {
    EXPECT_TRUE(
        std::is_abstract_v<BoundaryCondition>
    );
}

TEST(BoundaryConditionTest, HasVirtualDestructor) {
    EXPECT_TRUE(
        std::has_virtual_destructor_v<BoundaryCondition>
    );
}
