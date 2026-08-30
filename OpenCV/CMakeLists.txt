find_package(OpenCV REQUIRED)

add_library(OPENCV)

target_include_directories(OPENCV PUBLIC
${CMAKE_CURRENT_SOURCE_DIR}/include)

target_sources(OPENCV PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/OpenCV.cpp)

target_link_libraries(OPENCV
        PUBLIC
        OpenCV
)