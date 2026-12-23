# sparq works in three build systems. Each one compiles the same sources (cmake/SparqSources.cmake):
#   ESP-IDF  includes this file as a component and takes the branch right below.
#   Zephyr   never reads this file; it uses zephyr/CMakeLists.txt.
#   Host     (PC builds, unit tests, vcpkg) uses everything after the ESP-IDF branch.
if(ESP_PLATFORM)
    include(${CMAKE_CURRENT_LIST_DIR}/cmake/SparqSources.cmake)
    idf_component_register(
        SRCS
            ${SPARQ_PORTABLE_SOURCES}
            ${SPARQ_OSAL_FREERTOS_SOURCES}
            ${SPARQ_PAL_ESP_IDF_SOURCES}
        INCLUDE_DIRS
            "${SPARQ_GENERATED_INCLUDE_DIR}"
            "${SPARQ_ROOT}/OperatingSystemAbstractionLayer/Backend/FreeRtos"
        REQUIRES
            esp_driver_gpio
            esp_timer
            freertos
            log
    )
    return()
endif()

cmake_minimum_required(VERSION 3.25)

# BLD-10: the version lives in vcpkg.json only.
file(READ ${CMAKE_CURRENT_LIST_DIR}/vcpkg.json SPARQ_MANIFEST)
string(JSON SPARQ_VERSION GET "${SPARQ_MANIFEST}" version-semver)

project(sparq VERSION ${SPARQ_VERSION} LANGUAGES CXX)

option(BUILD_TESTS "Build the unit tests" OFF)
option(SPARQ_INSTALL "Install sparq" ${PROJECT_IS_TOP_LEVEL})

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(cmake/SparqSources.cmake)
find_package(Threads REQUIRED)

add_library(sparq STATIC)
add_library(sparq::sparq ALIAS sparq)
target_compile_features(sparq PUBLIC cxx_std_23)
target_sources(sparq
    PRIVATE
        ${SPARQ_PORTABLE_SOURCES}
        ${SPARQ_OSAL_HOST_SOURCES}
        ${SPARQ_ALL_HEADERS}
)
# The operating-system backend header is found through its own include directory (never with #if).
target_include_directories(sparq
    PUBLIC
        $<BUILD_INTERFACE:${SPARQ_GENERATED_INCLUDE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/OperatingSystemAbstractionLayer/Backend/Host>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/sparq/OperatingSystemAbstractionLayer/Backend>
)
target_link_libraries(sparq PUBLIC Threads::Threads)
if(MSVC)
    target_compile_options(sparq PRIVATE /W4 /permissive-)
else()
    target_compile_options(sparq PRIVATE -Wall -Wextra -pedantic -Wdouble-promotion)
endif()

if(BUILD_TESTS AND PROJECT_IS_TOP_LEVEL)
    enable_testing()
    add_subdirectory(Testing)
endif()

if(SPARQ_INSTALL)
    install(TARGETS sparq EXPORT sparqTargets)

    foreach(HEADER IN LISTS SPARQ_PUBLIC_HEADERS)
        get_filename_component(HEADER_DIR "${HEADER}" DIRECTORY)
        install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/${HEADER}"
            DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/sparq/${HEADER_DIR}"
        )
    endforeach()
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/OperatingSystemAbstractionLayer/Backend/Host/sparqLogBackend.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/OperatingSystemAbstractionLayer/Backend/Host/sparqOsalBackend.hpp"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/sparq/OperatingSystemAbstractionLayer/Backend"
    )

    install(EXPORT sparqTargets NAMESPACE sparq:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/sparq)
    configure_package_config_file(
        cmake/sparq-config.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/sparq-config.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/sparq
    )
    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/sparq-config-version.cmake
        COMPATIBILITY SameMinorVersion
    )
    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/sparq-config.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/sparq-config-version.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/sparq
    )
endif()

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SPARQ_PUBLIC_HEADERS} ${SPARQ_PORTABLE_SOURCES} ${SPARQ_OSAL_HOST_SOURCES})
