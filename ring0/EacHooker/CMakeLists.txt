cmake_minimum_required(VERSION 3.20)
project(EacHookerDriver VERSION 1.0.0 LANGUAGES C CXX)

# Driver configuration
set(DRIVER_NAME "EacHooker")
set(DRIVER_VERSION "${PROJECT_VERSION}")

# Driver type
set(DRIVER_TYPE WDM)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include WDK (try to find, but make optional for standalone builds)
find_package(WDK QUIET OPTIONAL)
if(WDK_FOUND)
    message(STATUS "[+] WDK found: ${WDK_DIR}")
    add_compile_definitions(__WDK__=1)
else()
    message(STATUS "[i] WDK not found - using standalone mode with stub headers")
    add_compile_definitions(__WDK_STANDALONE__=1)
    add_compile_definitions(__WDK__=0)
endif()

# Source files
set(DRIVER_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/EacDriver.c
    ${CMAKE_CURRENT_SOURCE_DIR}/HwidSpoof.c
    ${CMAKE_CURRENT_SOURCE_DIR}/TpmSpoof.c
    ${CMAKE_CURRENT_SOURCE_DIR}/EacDetection.c
    ${CMAKE_CURRENT_SOURCE_DIR}/RegistryHooks.c
    ${CMAKE_CURRENT_SOURCE_DIR}/WmiSpoof.c
)

# Header files
set(DRIVER_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/EacDriver.h
    ${CMAKE_CURRENT_SOURCE_DIR}/HwidSpoof.h
    ${CMAKE_CURRENT_SOURCE_DIR}/TpmSpoof.h
    ${CMAKE_CURRENT_SOURCE_DIR}/EacDetection.h
    ${CMAKE_CURRENT_SOURCE_DIR}/RegistryHooks.h
    ${CMAKE_CURRENT_SOURCE_DIR}/WmiSpoof.h
)

# Create driver target
add_driver(${DRIVER_NAME}
    ${DRIVER_SOURCES}
    ${DRIVER_HEADERS}
)

# Set driver properties
set_driver_properties(${DRIVER_NAME}
    VERSION ${DRIVER_VERSION}
    DESCRIPTION "EAC Hooker Driver"
    COMPANY_NAME "EAC Bypass Team"
    DRIVER_TYPE ${DRIVER_TYPE}
)

# Add include directories
target_include_directories(${DRIVER_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Add preprocessor definitions
target_compile_definitions(${DRIVER_NAME}
    PRIVATE
        NTDDI_VERSION=NTDDI_WIN10
        _WIN10_19H1
        WINVER=_WIN10_19H1
        _AMD64_
        AMD64
)

# Set driver options
set_driver_options(${DRIVER_NAME}
    SAFE_SEH ON
    BUFFER_OVERFLOW_CHECK OFF
    FUNCTION_LEVEL_LINKING ON
    INLINING ANY
)

# Add INF file
add_driver_inf(${DRIVER_NAME}
    INF_NAME ${DRIVER_NAME}.inf
    INF_AUTHOR "EAC Bypass Team"
    INF_CLASS "System"
    INF_CLASS_GUID "4D36E96D-E325-11CE-BFC1-08002BE10318"
)

# Add INF files
set(INF_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/${DRIVER_NAME}.inf
)

# Add INF to driver target
add_inf_to_driver(${DRIVER_NAME} ${INF_FILES})

# Add catalog file generation
add_driver_catalog(${DRIVER_NAME}
    CATALOG_NAME ${DRIVER_NAME}
    CERTIFICATE_NAME ${DRIVER_NAME}
)

# Add post-build events
add_custom_command(TARGET ${DRIVER_NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:${DRIVER_NAME}>
        ${CMAKE_BINARY_DIR}/bin/
    COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_PDB_FILE:${DRIVER_NAME}>
        ${CMAKE_BINARY_DIR}/bin/
    COMMENT "Copying driver files to output directory"
)

# Add install target
add_custom_target(install
    COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:${DRIVER_NAME}>
        ${CMAKE_INSTALL_PREFIX}/System32/drivers/
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/${DRIVER_NAME}.inf
        ${CMAKE_INSTALL_PREFIX}/System32/drivers/
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/${DRIVER_NAME}.cat
        ${CMAKE_INSTALL_PREFIX}/System32/drivers/
    DEPENDS ${DRIVER_NAME}
    COMMENT "Installing driver to system directory"
)

# Add clean target
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${CMAKE_BINARY_DIR}/bin
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${CMAKE_BINARY_DIR}/obj
    DEPENDS ${DRIVER_NAME}
    COMMENT "Cleaning all build artifacts"
)

# Add test target
add_custom_target(test
    COMMAND ${CMAKE_COMMAND} -E echo "Running driver tests..."
    COMMAND ${CMAKE_COMMAND} -E echo "Driver: ${DRIVER_NAME}"
    COMMAND ${CMAKE_COMMAND} -E echo "Version: ${DRIVER_VERSION}"
    DEPENDS ${DRIVER_NAME}
    COMMENT "Running driver tests"
)

# Print configuration summary
message(STATUS "")
message(STATUS "========================================")
message(STATUS "  EAC Hooker Driver Configuration")
message(STATUS "========================================")
message(STATUS "")
message(STATUS "Driver Name:        ${DRIVER_NAME}")
message(STATUS "Driver Version:     ${DRIVER_VERSION}")
message(STATUS "Driver Type:        ${DRIVER_TYPE}")
message(STATUS "Output Directory:   ${CMAKE_BINARY_DIR}/bin")
message(STATUS "")
message(STATUS "Source Files:")
foreach(SOURCE_FILE ${DRIVER_SOURCES})
    message(STATUS "  - ${SOURCE_FILE}")
endforeach()
message(STATUS "")
message(STATUS "Header Files:")
foreach(HEADER_FILE ${DRIVER_HEADERS})
    message(STATUS "  - ${HEADER_FILE}")
endforeach()
message(STATUS "")
message(STATUS "Build Configuration:")
message(STATUS "  CMake Version:      ${CMAKE_VERSION}")
message(STATUS "  Compiler:           ${CMAKE_C_COMPILER_ID}")
message(STATUS "  Compiler Version:   ${CMAKE_C_COMPILER_VERSION}")
message(STATUS "")
message(STATUS "========================================")
message(STATUS "")
