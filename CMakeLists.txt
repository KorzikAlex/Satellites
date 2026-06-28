cmake_minimum_required(VERSION 3.19)

project(Satellites VERSION 0.2 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Network)

qt_standard_project_setup(REQUIRES 6.5)

set(PROJECT_SOURCES
    src/main.cpp
    src/ui/main_window/main_window.cpp
    src/ui/main_window/main_window.h
    src/ui/main_window/main_window.ui
    src/utils/tle_parser/tle_parser.h
    src/utils/tle_parser/tle_parser.cpp
    src/utils/tle_record.h
    src/utils/tle_statistics.h
    resources/resources.qrc
    resources/icons/icon.rc
    src/ui/info_window/info_window.cpp
    src/ui/info_window/info_window.h
    src/ui/info_window/info_window.ui
    src/application/satellites_application.cpp
    src/application/satellites_application.h)

qt_add_executable(Satellites
    ${PROJECT_SOURCES}
)

target_include_directories(Satellites
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(Satellites
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
)

set_target_properties(Satellites PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

install(TARGETS Satellites
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Satellites
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
