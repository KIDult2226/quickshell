# Build glue for the two Clavis native plugins that DMS actually imports.
# Sources come from the sparse checkout one level up (StatIndet/quickshell,
# only core/plugin/{windowpreview,weather} + the weather core sources).
# Usage: ./build.sh [install-prefix]
cmake_minimum_required(VERSION 3.21)
project(dms_clavis_plugins LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)
set(CMAKE_INSTALL_RPATH "$ORIGIN")
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)

get_filename_component(CLAVIS_SOURCE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
if(NOT DEFINED CLAVIS_QML_BUILD_DIR)
    set(CLAVIS_QML_BUILD_DIR "${CMAKE_INSTALL_PREFIX}")
endif()
# Upstream writes built modules straight into CLAVIS_QML_BUILD_DIR/Clavis/<Module>.
set(QT_QML_OUTPUT_DIRECTORY "${CLAVIS_QML_BUILD_DIR}")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick Network)
find_package(PkgConfig REQUIRED)
qt_standard_project_setup(REQUIRES 6.5)

# Minimal subset of upstream core/src: the ClavisWeatherCore static library the
# weather plugin links against. Upstream defines it next to other core targets
# that need udev/keychain/cava; only this one is pulled in here.
qt_add_library(ClavisWeatherCore STATIC)
target_sources(ClavisWeatherCore PRIVATE
    "${CLAVIS_SOURCE_ROOT}/core/src/weather_types.cpp"
    "${CLAVIS_SOURCE_ROOT}/core/src/weather_calculator.cpp"
    "${CLAVIS_SOURCE_ROOT}/core/src/weather_cache.cpp"
    "${CLAVIS_SOURCE_ROOT}/core/src/weather_climate_normals.cpp"
    "${CLAVIS_SOURCE_ROOT}/core/src/weather_normals_cache.cpp"
    "${CLAVIS_SOURCE_ROOT}/core/src/openmeteo_client.cpp"
    "${CLAVIS_SOURCE_ROOT}/core/src/weather_backend.cpp"
)
set_target_properties(ClavisWeatherCore PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(ClavisWeatherCore PRIVATE Qt6::Core Qt6::Network)
target_include_directories(ClavisWeatherCore PUBLIC "${CLAVIS_SOURCE_ROOT}/core/src")

add_subdirectory("${CLAVIS_SOURCE_ROOT}/core/plugin/weather" "${CMAKE_CURRENT_BINARY_DIR}/weather")
add_subdirectory("${CLAVIS_SOURCE_ROOT}/core/plugin/windowpreview" "${CMAKE_CURRENT_BINARY_DIR}/windowpreview")
