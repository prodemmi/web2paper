cmake_minimum_required(VERSION 3.16)

project(Web2Paper VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/lib
)

set(SOURCES
    src/main.cc
    src/server.cc
    src/web2paper.cc
)

add_executable(web2paper ${SOURCES})

set(WKHTMLTOX_LIB ${PROJECT_SOURCE_DIR}/lib/libwkhtmltox.so)

find_package(Qt5 REQUIRED COMPONENTS Widgets)
include_directories(${Qt5Widgets_INCLUDE_DIRS})

find_library(UUID_LIB uuid)
find_package(Threads REQUIRED)

target_link_libraries(web2paper
    ${WKHTMLTOX_LIB}
    ${UUID_LIB}
    Qt5::Widgets
    Threads::Threads
)

set_target_properties(web2paper PROPERTIES
    BUILD_WITH_INSTALL_RPATH TRUE
    INSTALL_RPATH "$ORIGIN/lib"
)