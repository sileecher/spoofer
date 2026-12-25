cmake_minimum_required(VERSION 3.21)
project(HardwareInfo VERSION 1.1 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "HardwareInfo requires Windows.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Qt6 6.8 REQUIRED COMPONENTS Widgets Concurrent)
add_compile_definitions(UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX _WIN32_WINNT=0x0A00)
if(MSVC)
    add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:/utf-8;/W4;/permissive->")
else()
    add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>")
endif()

add_library(inventory STATIC
    src/Registry.cpp src/Registry.h
    src/Wmi.cpp src/Wmi.h
    src/WindowsInfo.cpp src/WindowsInfo.h
    src/HardwareInfo.cpp src/HardwareInfo.h
    src/TpmInfo.cpp src/TpmInfo.h
    src/Report.cpp src/Report.h)
target_include_directories(inventory PUBLIC src)
target_link_libraries(inventory PRIVATE advapi32 ole32 oleaut32 wbemuuid tbs)

add_library(info_ui OBJECT
    ui/Window.cpp ui/Window.h
    ui/Icons.cpp ui/Icons.h
    ui/Theme.qrc)
set_target_properties(info_ui PROPERTIES AUTORCC ON)
target_include_directories(info_ui PUBLIC ui)
target_link_libraries(info_ui PUBLIC inventory Qt6::Widgets Qt6::Concurrent)
qt_add_executable(HardwareInfo WIN32 ui/Main.cpp)
target_link_libraries(HardwareInfo PRIVATE info_ui)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT HardwareInfo)
install(TARGETS HardwareInfo RUNTIME DESTINATION bin)
if(MINGW)
    get_filename_component(compiler_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
    install(CODE "set(ENV{PATH} \"${compiler_dir};\$ENV{PATH}\")")
endif()
install(CODE [[
    execute_process(
        COMMAND "$<TARGET_FILE_DIR:Qt6::Core>/windeployqt.exe"
            --no-translations --no-opengl-sw --no-system-d3d-compiler
            --no-system-dxc-compiler --compiler-runtime
            --skip-plugin-types generic,imageformats,networkinformation,tls,styles,iconengines
            "${CMAKE_INSTALL_PREFIX}/bin/HardwareInfo.exe"
        COMMAND_ERROR_IS_FATAL ANY)
]])

# EAC Bypass System
add_subdirectory(src/eac)

# Add EAC window to UI
target_sources(info_ui PRIVATE
    src/eac/EacWindow.cpp
    src/eac/EacConfig.cpp
)

# Link EAC libraries
target_link_libraries(info_ui PRIVATE eac_spoof eac_context)

# Driver build (ring0)
if(ENABLE_DRIVER_BUILD)
    add_subdirectory(ring0/EacHooker)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(InventoryTests tests/InventoryTests.cpp)
    target_link_libraries(InventoryTests PRIVATE inventory)
    add_test(NAME report COMMAND InventoryTests)
    add_test(NAME local_read COMMAND InventoryTests --local)
    set_tests_properties(local_read PROPERTIES TIMEOUT 60)
    add_executable(WindowTests tests/WindowTests.cpp)
    target_link_libraries(WindowTests PRIVATE info_ui)
    add_test(NAME qt_window COMMAND WindowTests -platform offscreen)
    set_tests_properties(qt_window PROPERTIES TIMEOUT 40 ENVIRONMENT "QT_QPA_FONTDIR=$ENV{WINDIR}/Fonts")
endif()
