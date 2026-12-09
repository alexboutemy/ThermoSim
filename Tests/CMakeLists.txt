include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(thermosim_tests
        physics/test_material.cpp
        Numerics/test_cell.cpp
        ../Numerics/Mesh.cpp
        ../Numerics/Mesh.h
        Numerics/test_mesh.cpp
        physics/boundary/test_boundary_condition.cpp
        physics/boundary/test_dirichletBC.cpp
        physics/boundary/test_robinBC.cpp
        physics/boundary/test_NeumannBC.cpp
        test_numericalvalidation.cpp
        physics/test_thermal_interface.cpp
)

target_link_libraries(thermosim_tests
        PRIVATE
        thermosim_core
        GTest::gmock
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(thermosim_tests)
