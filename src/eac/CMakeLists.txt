# EAC Bypass System CMakeLists.txt

# EAC Spoof library
add_library(eac_spoof STATIC
    EacSpoof.cpp
    EacSpoof.h
)

target_include_directories(eac_spoof PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(eac_spoof PUBLIC
    Qt6::Widgets
    eac_context
)

# EAC Context library
add_library(eac_context STATIC
    EacContext.cpp
    EacContext.h
)

target_include_directories(eac_context PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(eac_context PUBLIC
    Qt6::Core
)

# EAC Window (Qt UI)
add_library(eac_window STATIC
    EacWindow.cpp
    EacWindow.h
)

target_include_directories(eac_window PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(eac_window PUBLIC
    Qt6::Widgets
    eac_spoof
    eac_context
)

# Driver interface library
add_library(eac_driver INTERFACE)

target_include_directories(eac_driver INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/../eac
)

target_link_libraries(eac_driver INTERFACE
    eac_spoof
)

# Install EAC components
install(TARGETS eac_spoof eac_context eac_window
    LIBRARY DESTINATION lib/eac
    ARCHIVE DESTINATION lib/eac
    RUNTIME DESTINATION bin
)
