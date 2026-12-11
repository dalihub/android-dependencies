# Copyright (C) 2019 Samsung
cmake_minimum_required(VERSION 3.10)
project(libfontconfig VERSION 2.14.2 LANGUAGES C)
include(GNUInstallDirs)

option(FONTCONFIG_SHARED "Build libfontconfig.so" OFF)
option(FONTCONFIG_STATIC "Build libfontconfig.a" ON)
set(READ_ONLY_DIR "fonts" CACHE STRING "Default runtime font configuration directory")
set(FONTCONFIG_INSTALL_PATH "${CMAKE_INSTALL_PREFIX}/files/fonts" CACHE PATH "Staging directory for APK font assets")
if(NOT FONTCONFIG_STATIC AND NOT FONTCONFIG_SHARED)
  message(FATAL_ERROR "Enable FONTCONFIG_STATIC or FONTCONFIG_SHARED")
endif()

# The bundled FreeType .pc uses its shared library version. FindFreetype
# reads the upstream project version directly from freetype.h instead.
find_package(Freetype 2.8.1 MODULE REQUIRED)
find_package(EXPAT MODULE REQUIRED)
find_package(Threads REQUIRED)
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/android/sources.list" fontconfig_sources)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS android/sources.list)

if(FONTCONFIG_SHARED)
  add_library(fontconfig SHARED ${fontconfig_sources})
  list(APPEND fontconfig_targets fontconfig)
endif()
if(FONTCONFIG_STATIC)
  add_library(fontconfig_static STATIC ${fontconfig_sources})
  list(APPEND fontconfig_targets fontconfig_static)
endif()

foreach(target IN LISTS fontconfig_targets)
  set_target_properties(${target} PROPERTIES OUTPUT_NAME fontconfig POSITION_INDEPENDENT_CODE ON)
  target_compile_features(${target} PRIVATE c_std_11)
  target_compile_definitions(${target} PRIVATE HAVE_CONFIG_H _GNU_SOURCE FONTCONFIG_PATH="${READ_ONLY_DIR}")
  target_include_directories(${target} PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE android android/generated)
  target_link_libraries(${target} PUBLIC Freetype::Freetype PRIVATE EXPAT::EXPAT Threads::Threads m)
endforeach()

if(NOT SKIP_INSTALL_LIBRARIES AND NOT SKIP_INSTALL_ALL)
  install(TARGETS ${fontconfig_targets} EXPORT fontconfig-targets
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}" ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
  if(NOT SKIP_INSTALL_EXPORT)
    install(EXPORT fontconfig-targets DESTINATION lib/libfontconfig)
    install(FILES android/libfontconfig.cmake DESTINATION lib/libfontconfig)
  endif()
endif()
if(NOT SKIP_INSTALL_HEADERS AND NOT SKIP_INSTALL_ALL)
  install(FILES fontconfig/fontconfig.h fontconfig/fcfreetype.h fontconfig/fcprivate.h
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/fontconfig")
endif()
if(NOT SKIP_INSTALL_FILES AND NOT SKIP_INSTALL_ALL)
  configure_file(android/fontconfig.pc.in fontconfig.pc @ONLY)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fontconfig.pc" DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig")
  install(FILES fonts.conf fonts.dtd local.conf DESTINATION "${FONTCONFIG_INSTALL_PATH}")
endif()
