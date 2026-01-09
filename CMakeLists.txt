# CMakeLists.txt for XML Framework v4.2.8 Enterprise Edition
# Author: Bennie Shearer (retired)
# Date: 2026-01-09

cmake_minimum_required(VERSION 3.20)
project(W3C_Object_Oriented_XML_Framework
    VERSION 4.2.8
    DESCRIPTION "W3C Object Oriented XML Framework"
    LANGUAGES CXX
)

# ============================================================================
# C++20 Standard Required
# ============================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================================
# Build Options
# ============================================================================
option(XML_BUILD_TESTS "Build test suite" ON)
option(XML_BUILD_EXAMPLES "Build example programs" ON)
option(XML_BUILD_BENCHMARKS "Build benchmarks" ON)
option(XML_ENABLE_WARNINGS "Enable compiler warnings" ON)
option(XML_ENABLE_SANITIZERS "Enable address and undefined sanitizers" OFF)

# ============================================================================
# Compiler Warnings
# ============================================================================
if(XML_ENABLE_WARNINGS)
    if(MSVC)
        add_compile_options(/W4 /WX-)
    else()
        add_compile_options(
            -Wall 
            -Wextra 
            -Wpedantic 
            -Wno-unused-parameter
        )
    endif()
endif()

# ============================================================================
# Sanitizers (Debug builds)
# ============================================================================
if(XML_ENABLE_SANITIZERS AND NOT MSVC)
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

# ============================================================================
# Platform-specific settings
# ============================================================================
if(WIN32)
    add_definitions(-DNOMINMAX)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

# ============================================================================
# Header-only library interface
# ============================================================================
add_library(xml_framework INTERFACE)
target_include_directories(xml_framework INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# ============================================================================
# Optional: Compiled library for faster builds
# ============================================================================
add_library(xml_framework_compiled STATIC src/xml_framework.cpp)
target_include_directories(xml_framework_compiled PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(xml_framework_compiled PUBLIC cxx_std_20)

# ============================================================================
# Tests
# ============================================================================
if(XML_BUILD_TESTS)
    enable_testing()
    
    add_executable(test_xml_framework tests/test_xml_framework.cpp)
    target_link_libraries(test_xml_framework PRIVATE xml_framework_compiled)
    
    if(WIN32)
        target_compile_definitions(test_xml_framework PRIVATE NOMINMAX)
    endif()
    
    add_test(NAME XmlFrameworkTests COMMAND test_xml_framework)
endif()

# ============================================================================
# Examples
# ============================================================================
if(XML_BUILD_EXAMPLES)
    # Basic usage example
    add_executable(example_basic examples/example_basic.cpp)
    target_link_libraries(example_basic PRIVATE xml_framework_compiled)
    
    # v4.0.0 features example
    add_executable(example_v400_features examples/example_v400_features.cpp)
    target_link_libraries(example_v400_features PRIVATE xml_framework_compiled)
    
    if(WIN32)
        target_compile_definitions(example_basic PRIVATE NOMINMAX)
        target_compile_definitions(example_v400_features PRIVATE NOMINMAX)
    endif()
endif()

# ============================================================================
# Benchmarks
# ============================================================================
if(XML_BUILD_BENCHMARKS)
    add_executable(benchmark_xml_framework benchmarks/benchmark_xml_framework.cpp)
    target_link_libraries(benchmark_xml_framework PRIVATE xml_framework_compiled)
    
    if(WIN32)
        target_compile_definitions(benchmark_xml_framework PRIVATE NOMINMAX)
    endif()
    
    # Optimize benchmarks even in debug mode
    if(NOT MSVC)
        target_compile_options(benchmark_xml_framework PRIVATE -O2)
    endif()
endif()

# ============================================================================
# Installation
# ============================================================================
include(GNUInstallDirs)

install(TARGETS xml_framework xml_framework_compiled
    EXPORT xml_framework_targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(FILES include/xml_framework.hpp
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT xml_framework_targets
    FILE xml_framework_targets.cmake
    NAMESPACE xml::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xml_framework
)

# ============================================================================
# Package configuration
# ============================================================================
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/xml_framework_config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/xml_framework_config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xml_framework
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/xml_framework_config_version.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/xml_framework_config.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/xml_framework_config_version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xml_framework
)

# ============================================================================
# Summary
# ============================================================================
message(STATUS "")
message(STATUS "XML Framework v${PROJECT_VERSION} Configuration Summary")
message(STATUS "========================================")
message(STATUS "Build type:      ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard:    C++${CMAKE_CXX_STANDARD}")
message(STATUS "Build tests:     ${XML_BUILD_TESTS}")
message(STATUS "Build examples:  ${XML_BUILD_EXAMPLES}")
message(STATUS "Build benchmarks: ${XML_BUILD_BENCHMARKS}")
message(STATUS "Warnings:        ${XML_ENABLE_WARNINGS}")
message(STATUS "Sanitizers:      ${XML_ENABLE_SANITIZERS}")
message(STATUS "")
