cmake_minimum_required(VERSION 3.12)
project(http_send VERSION 1.0.0 LANGUAGES CXX)

# C++17 Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Ensure symbols are visible for dlopen() in firmware
set(CMAKE_CXX_VISIBILITY_PRESET default)
set(CMAKE_VISIBILITY_INLINES_HIDDEN OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Print build information
message(STATUS "========================================")
message(STATUS "Building ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Library type: STATIC")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
if(CMAKE_CROSSCOMPILING)
    message(STATUS "Cross-compiling for: ${CMAKE_SYSTEM_PROCESSOR}")
    message(STATUS "Target system: ${CMAKE_SYSTEM_NAME}")
    message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
endif()
message(STATUS "========================================")

# ----------------------
# Find Dependencies (Conan)
# ----------------------
list(PREPEND CMAKE_MODULE_PATH ${CMAKE_BINARY_DIR})
list(PREPEND CMAKE_PREFIX_PATH ${CMAKE_BINARY_DIR})

# Find CURL from Conan
find_package(CURL REQUIRED)

if(CURL_FOUND)
    message(STATUS "Found CURL: ${CURL_LIBRARIES}")
    message(STATUS "CURL Include: ${CURL_INCLUDE_DIRS}")
endif()

# ----------------------
# Source files
# ----------------------
set(HTTPSEND_SOURCES
    src/http_client.cpp
)

set(HTTPSEND_HEADERS
    include/http_client.hpp
    include/http_response.hpp
    include/httpsend_export.hpp
)

# ----------------------
# Build STATIC library
# ----------------------
add_library(http_send STATIC ${HTTPSEND_SOURCES})

# Set library properties
set_target_properties(http_send PROPERTIES
    OUTPUT_NAME "http_send"
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# Include directories
target_include_directories(http_send
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Link libraries (CURL from Conan)
target_link_libraries(http_send
    PUBLIC 
        CURL::libcurl
)

# Compiler flags - NOW AFTER add_library()
# Different flags for MSVC vs GCC/Clang
if(MSVC)
    target_compile_options(http_send PRIVATE
        /W4                          # Warning level 4
        $<$<CONFIG:Debug>:/Od /Zi>   # Debug: No optimization, debug info
        $<$<CONFIG:Release>:/O2>     # Release: Optimize for speed
    )
else()
    target_compile_options(http_send PRIVATE
        -Wall
        -Wextra
        -fPIC
        -fvisibility=default  # Make all symbols visible
        $<$<CONFIG:Debug>:-g -O0>
        $<$<CONFIG:Release>:-O3 -DNDEBUG>
    )
endif()

# Static library definition
# Changed to PUBLIC so that consumers of the library also get this definition
target_compile_definitions(http_send 
    PUBLIC 
        HTTPSEND_STATIC
)

# ----------------------
# Architecture Verification (POST_BUILD) - Simplified for WSL compatibility
# ----------------------
if(CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_PROCESSOR STREQUAL "i686")
    add_custom_command(TARGET http_send POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo "=========================================="
        COMMAND ${CMAKE_COMMAND} -E echo "i686 Cross-Compilation Build Complete"
        COMMAND ${CMAKE_COMMAND} -E echo "=========================================="
        COMMAND ${CMAKE_COMMAND} -E echo "Library: $<TARGET_FILE:http_send>"
        COMMAND ${CMAKE_COMMAND} -E echo "To verify architecture manually, run:"
        COMMAND ${CMAKE_COMMAND} -E echo "  file libhttp_send.a"
        COMMAND ${CMAKE_COMMAND} -E echo "  ar t libhttp_send.a | head -1 | xargs -I{} ar p libhttp_send.a {} > /tmp/test.o && file /tmp/test.o"
        COMMAND ${CMAKE_COMMAND} -E echo "=========================================="
        COMMENT "i686 library built successfully"
        VERBATIM
    )
endif()

# ----------------------
# Installation
# ----------------------
include(GNUInstallDirs)

install(TARGETS http_send
    EXPORT http_send-targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/httpsend
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)

install(EXPORT http_send-targets
    FILE http_send-targets.cmake
    NAMESPACE httpsend::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/httpsend
)

# ----------------------
# Example executable (Optional)
# ----------------------
option(BUILD_EXAMPLES "Build example programs" ON)

if(BUILD_EXAMPLES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/upload_example.cpp")
    add_executable(upload_example examples/upload_example.cpp)
    
    target_link_libraries(upload_example 
        PRIVATE 
            http_send
    )
endif()

# Add toolchain paths if cross-compiling
if(CMAKE_CROSSCOMPILING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/toolchains")
    set(TOOLCHAIN_PREFIX ${CMAKE_CURRENT_SOURCE_DIR}/toolchains/gcc-linaro-9.2.1-2019.12-x86_64_i686-pc-linux-gnu)
    
    link_directories(
        ${TOOLCHAIN_PREFIX}/i686-pc-linux-gnu/lib
        ${TOOLCHAIN_PREFIX}/lib/gcc/i686-pc-linux-gnu/9.2.1
    )
    
    include_directories(SYSTEM
        ${TOOLCHAIN_PREFIX}/i686-pc-linux-gnu/include/c++/9.2.1
        ${TOOLCHAIN_PREFIX}/i686-pc-linux-gnu/include/c++/9.2.1/i686-pc-linux-gnu
    )
endif()

# ----------------------
# Summary
# ----------------------
message(STATUS "")
message(STATUS "Configuration Summary:")
message(STATUS "  Library type: STATIC (.a)")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "  Build examples: ${BUILD_EXAMPLES}")
message(STATUS "")