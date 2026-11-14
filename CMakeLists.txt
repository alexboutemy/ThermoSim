cmake_minimum_required(VERSION 4.4)
project(ThermoSim)

set(CMAKE_CXX_STANDARD 20)

add_executable(ThermoSim main.cpp
        Numerics/Material.cpp
        Numerics/Material.h)
