cmake_minimum_required(VERSION 3.20)

project(anypay
  VERSION 0.0.0
  DESCRIPTION "C++ client for the Anypay API and its com.anypayx CloudEvents"
  HOMEPAGE_URL "https://github.com/anypay/anypay-cpp"
  LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(ANYPAY_IS_TOP_LEVEL OFF)
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(ANYPAY_IS_TOP_LEVEL ON)
endif()

option(ANYPAY_BUILD_TESTS "Build the anypay tests" ${ANYPAY_IS_TOP_LEVEL})
option(ANYPAY_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(ANYPAY_INSTALL "Generate install rules" ${ANYPAY_IS_TOP_LEVEL})

configure_file(include/anypay/version.hpp.in
  ${PROJECT_BINARY_DIR}/include/anypay/version.hpp @ONLY)

add_library(anypay
  src/client.cpp
  src/events.cpp)
add_library(anypay::anypay ALIAS anypay)

target_compile_features(anypay PUBLIC cxx_std_17)
set_target_properties(anypay PROPERTIES
  CXX_EXTENSIONS OFF
  VERSION ${PROJECT_VERSION}
  SOVERSION ${PROJECT_VERSION_MAJOR}
  EXPORT_NAME anypay)
target_include_directories(anypay PUBLIC
  $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

function(anypay_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
    if(ANYPAY_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
    if(ANYPAY_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()
anypay_set_warnings(anypay)

if(ANYPAY_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if(ANYPAY_INSTALL)
  install(TARGETS anypay EXPORT anypayTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
  install(DIRECTORY include/anypay DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.hpp")
  install(FILES ${PROJECT_BINARY_DIR}/include/anypay/version.hpp
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/anypay)
  install(EXPORT anypayTargets
    NAMESPACE anypay::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/anypay)
  configure_package_config_file(cmake/anypayConfig.cmake.in
    ${PROJECT_BINARY_DIR}/anypayConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/anypay)
  write_basic_package_version_file(${PROJECT_BINARY_DIR}/anypayConfigVersion.cmake
    COMPATIBILITY SameMinorVersion)
  install(FILES
    ${PROJECT_BINARY_DIR}/anypayConfig.cmake
    ${PROJECT_BINARY_DIR}/anypayConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/anypay)
endif()
