# License: Apache 2.0. See LICENSE file in root directory.
# Copyright(c) 2019-2024 RealSense, Inc. All Rights Reserved.
cmake_minimum_required(VERSION 3.10)

project(RealsenseExamplesMulticamD457)

if(BUILD_GRAPHICAL_EXAMPLES)
    add_executable(rs-multicam-d457 rs-multicam-d457.cpp ../example.hpp ${IMGUI_SOURCES})
    set_property(TARGET rs-multicam-d457 PROPERTY CXX_STANDARD 11)
    include_directories(../)
    target_link_libraries(rs-multicam-d457 ${DEPENDENCIES})
    set_target_properties (rs-multicam-d457 PROPERTIES FOLDER Examples)
    install(TARGETS rs-multicam-d457 RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
