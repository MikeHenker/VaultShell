cmake_minimum_required(VERSION 3.16)
project(VaultShell VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files for main VaultShell executable
set(VAULTSHELL_SOURCES
    src/main.cpp
    src/VaultShell.cpp
    src/Utils.cpp
)

# Create main executable
add_executable(vaultshell ${VAULTSHELL_SOURCES})

# Link Windows libraries
if(WIN32)
    target_link_libraries(vaultshell 
        kernel32
        user32
        shell32
        psapi
    )
    
    # Set console subsystem for Windows
    set_target_properties(vaultshell PROPERTIES
        WIN32_EXECUTABLE FALSE
    )
    
    # Enable Unicode support
    target_compile_definitions(vaultshell PRIVATE
        UNICODE
        _UNICODE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
endif()

# Compiler-specific settings
if(MSVC)
    # Enable all warnings and treat warnings as errors in Release builds
    target_compile_options(vaultshell PRIVATE
        /W4
        /std:c++17
        /permissive-
    )
    
    # Disable specific warnings that are too noisy
    target_compile_options(vaultshell PRIVATE
        /wd4996  # Disable deprecated function warnings
    )
    
    # Set runtime library
    set_property(TARGET vaultshell PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
        
elseif(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(vaultshell PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -std=c++17
    )
endif()

# System Information Plugin
add_library(sysinfo_vsh_plugin SHARED plugins/sysinfo_plugin.cpp)

if(WIN32)
    target_link_libraries(sysinfo_vsh_plugin
        kernel32
        user32
        psapi
        advapi32
    )
    
    # Set output name to include .vsh
    set_target_properties(sysinfo_vsh_plugin PROPERTIES
        OUTPUT_NAME "sysinfo_vsh_plugin"
        SUFFIX ".dll"
        PREFIX ""
    )
    
    target_compile_definitions(sysinfo_vsh_plugin PRIVATE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
    )
endif()

# Copy plugins to output directory after build
add_custom_command(TARGET sysinfo_vsh_plugin POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:vaultshell>/plugins
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:sysinfo_vsh_plugin> $<TARGET_FILE_DIR:vaultshell>/plugins/
)

# Installation rules
install(TARGETS vaultshell
    RUNTIME DESTINATION bin
)

install(TARGETS sysinfo_vsh_plugin
    LIBRARY DESTINATION lib/vaultshell/plugins
    RUNTIME DESTINATION bin/plugins
)

# Install headers for plugin development
install(DIRECTORY include/
    DESTINATION include/vaultshell
    FILES_MATCHING PATTERN "*.h"
)

# Create plugins directory in build output
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/plugins)

# Package configuration
set(CPACK_PACKAGE_NAME "VaultShell")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "VaultShell - The Extensible Terminal")
set(CPACK_PACKAGE_VENDOR "VaultShell Development Team")

if(WIN32)
    set(CPACK_GENERATOR "ZIP")
    set(CPACK_PACKAGE_EXECUTABLES "vaultshell;VaultShell")
endif()

include(CPack)