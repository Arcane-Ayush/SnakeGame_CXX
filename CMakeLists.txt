cmake_minimum_required(VERSION 3.15)

project(Snake_Cli VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#SRC_FILES just the name.. of the collection. 
file(GLOB SRC_FILES src/*.cpp)

add_executable(snake_cli ${SRC_FILES})

#install rules
#Actually there <prefix>/bin here. so it installs to the prefix specified
# install(TARGETS snake_cli DESTINATION bin)
install(TARGETS snake_cli DESTINATION ${CMAKE_SOURCE_DIR})