cmake_minimum_required(VERSION 3.20)
project(ThermoSim LANGUAGES CXX)

include(CTest)

add_library(thermosim_core Physics/Material.cpp Numerics/Cell.cpp Numerics/Cell.h
        Numerics/Mesh.cpp
        Numerics/Mesh.h
        Physics/boundary/BoundaryCondition.cpp
        Physics/boundary/BoundaryCondition.h
        Physics/boundary/DirichletBC.cpp
        Physics/boundary/DirichletBC.h
        Physics/boundary/NeumannBC.cpp
        Physics/boundary/NeumannBC.h
        Physics/boundary/RobinBC.cpp
        Physics/boundary/RobinBC.h
        Physics/Thermal_Interface.cpp
        Physics/Thermal_Interface.h
        NumericValidation.h
        Physics/ThermalSystem.cpp
        Physics/ThermalSystem.h)
target_compile_features(thermosim_core PUBLIC cxx_std_20)
target_include_directories(thermosim_core
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}"
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/Physics"
        "${CMAKE_CURRENT_SOURCE_DIR}/Physics/boundary"
        "${CMAKE_CURRENT_SOURCE_DIR}/Numerics"
)

add_executable(ThermoSim main.cpp)
target_link_libraries(ThermoSim PRIVATE thermosim_core)

if(BUILD_TESTING)
    add_subdirectory(Tests)
endif()
