cmake_minimum_required(VERSION 3.22.1)
project(RADEGS)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(MQTT)
add_subdirectory(OpenCV)
#add_subdirectory(Gstreamer)

add_executable(RADEGS main.cpp)

target_link_libraries(RADEGS
        PRIVATE
        MQTT
        OPENCV
        #GSTREAMER
        )
