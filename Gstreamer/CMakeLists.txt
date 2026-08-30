find_package(PkgConfig REQUIRED)
pkg_check_modules(GSTREAMER REQUIRED gstreamer-1.0)

add_library(GSTREAMER)

target_sources(GSTREAMER
PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/GSTREAMER.c
)

target_include_directories(GSTREAMER
PUBLIC
       ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${GSTREAMER_INCLUDE_DIRS}
)

target_link_libraries(GSTREAMER
PUBLIC
        ${GSTREAMER_LIBRARIES})

target_include_directories(GSTREAMER
PUBLIC
        ${GSTREAMER_LIBRARY_DIRS})