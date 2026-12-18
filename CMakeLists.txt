cmake_minimum_required(VERSION 3.16)

project(RailwayStation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(railway_station_domain
    src/domain/Station.cpp
    src/domain/Track.cpp
    src/domain/MetroLine.cpp
)

target_include_directories(railway_station_domain
    PUBLIC src
)
