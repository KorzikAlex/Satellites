cmake_minimum_required(VERSION 3.19)

project(Satellites VERSION 1.5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network Svg)

qt_standard_project_setup()

set(APPLICATION_SOURCES
    src/application/satellites_application.cpp
    src/application/satellites_application.h
)

set(RESOURCES_SOURCES
    resources/icons/window.qrc
)

set(UI_SOURCES
    src/ui/main_window.cpp
    src/ui/main_window.h
    src/ui/main_window.ui

    src/ui/info_window.cpp
    src/ui/info_window.h
    src/ui/info_window.ui

    src/cmd_parser/cmd_parser.cpp
    src/cmd_parser/cmd_parser.h
)

set(DOMAIN_SOURCES
    src/domain/tle_parser.h
    src/domain/tle_parser.cpp
    src/domain/models/tle_record.h
    src/domain/models/tle_statistics.h
    src/domain/i_tle_parser.h
    src/domain/repository/i_tle_repository.h
)

set(DATA_SOURCES
    src/data/file_tle_parser.h
    src/data/file_tle_parser.cpp
    src/data/repository/tle_repository.h
)


qt_add_executable(${PROJECT_NAME}
    WIN32 
    MACOSX_BUNDLE

    src/main.cpp

    ${APPLICATION_SOURCES}
    ${RESOURCES_SOURCES}
    ${UI_SOURCES}
    ${DOMAIN_SOURCES}
    ${DATA_SOURCES}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt::Svg
)

install(TARGETS ${PROJECT_NAME}
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ${PROJECT_NAME}
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

# Google Tests
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)