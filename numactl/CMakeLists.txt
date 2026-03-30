cmake_minimum_required(VERSION 3.21)
project(numactl)

add_executable(numactl numactl.cpp)

target_link_libraries(numactl PRIVATE argument-parser)

target_compile_features(numactl PRIVATE cxx_std_17)
