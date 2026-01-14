cmake_minimum_required(VERSION 3.10)
project(microservice)
set(CMAKE_CXX_STANDARD 20)

add_executable(service microservice.cpp)
target_link_libraries(service pthread boost_system)
