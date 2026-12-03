# Builds a tiny program against an installed anypay, proving find_package(anypay) works.
cmake_minimum_required(VERSION 3.20)
project(anypay_consumer LANGUAGES CXX)
find_package(anypay 0.0 CONFIG REQUIRED)
add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE anypay::anypay)
