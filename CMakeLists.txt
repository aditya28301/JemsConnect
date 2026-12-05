# =============================================================================
# Copyright (c) 2026 Aditya Inc. All rights reserved.
#
# IDENTIFICATION
#   CMakeLists.txt
#
# DESCRIPTION
#   Root build definition subsystem for the jemsConnect application architecture. 
#   Configures compilation environment state parameters, resolves core 
#   framework dependencies, and maps downstream deployment routines.
# =============================================================================

# -----------------------------------------------------------------------------
# Phase 1: Subsystem Initialization & Environment State
# -----------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.16)
project(jemsConnect)

# Intercept and restrict stream messaging output to clear informational noise
set(CMAKE_MESSAGE_LOG_LEVEL NOTICE)

# Enforce host platform toolchain compliance with ISO C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enforce explicit runtime binary target routing via CMake configuration state
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# -----------------------------------------------------------------------------
# Phase 2: Meta-Object & UI Asset Pipeline Automation
# -----------------------------------------------------------------------------
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# -----------------------------------------------------------------------------
# Phase 3: External Framework Dependency Resolution
# -----------------------------------------------------------------------------
find_package(Qt6 REQUIRED COMPONENTS core Widgets Network Sql)   

# -----------------------------------------------------------------------------
# Phase 4: Target Definition & Linker Phase Binding
# -----------------------------------------------------------------------------
add_executable(jemsConnect
    main.cpp
    Ui/src/mainWindow.cpp
    Database/src/DatabaseManager.cpp
    Network/src/WebServerManager.cpp
)

target_link_libraries(jemsConnect PRIVATE Qt6::Core Qt6::Widgets Qt6::Network Qt6::Sql)

# -----------------------------------------------------------------------------
# Phase 5: Host-Specific Post-Build Target Deployment
# -----------------------------------------------------------------------------
# Replace your existing if(WIN32) block with this:
if(WIN32)
    # Get the path to the bin directory of the current Qt installation
    get_target_property(_qmake_executable Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE NAMES windeployqt HINTS "${_qt_bin_dir}")

    add_custom_command(TARGET jemsConnect POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}" "$<TARGET_FILE:jemsConnect>"
        COMMENT "Deploying Qt libraries automatically..."
    )
endif()

# -----------------------------------------------------------------------------
# Phase 6: Clean Subsystem Customization (Wipe Untracked Qt Assets)
# -----------------------------------------------------------------------------
# Register the entire managed bin directory to be purged during the clean phase
set_directory_properties(PROPERTIES ADDITIONAL_CLEAN_FILES 
    "${CMAKE_BINARY_DIR}/bin"
)