cmake_minimum_required(VERSION 3.24)

project(steamstreamcursor VERSION 1.0 LANGUAGES CXX)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(KF6 REQUIRED COMPONENTS CoreAddons)
find_package(KWin REQUIRED)

kcoreaddons_add_plugin(steamstreamcursor
    SOURCES
        src/main.cpp
        src/steamstreamcursor.cpp
    INSTALL_NAMESPACE "kwin/effects/plugins"
)

target_link_libraries(steamstreamcursor PRIVATE
    KWin::kwin
    KF6::CoreAddons
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

target_compile_features(steamstreamcursor PRIVATE cxx_std_20)
