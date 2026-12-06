cmake_minimum_required(VERSION 3.16)
project(splash_config_applet VERSION 0.1.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ECM 6.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(ECMQmlModule)

find_package(Qt6 REQUIRED COMPONENTS Quick Qml Core)
find_package(KF6 REQUIRED COMPONENTS Package I18n)
find_package(Plasma REQUIRED)

add_subdirectory(src)

plasma_install_package(package org.kevinpaul.customsplash)