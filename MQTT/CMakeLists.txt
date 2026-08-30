find_package(eclipse-paho-mqtt-c REQUIRED)

add_library(MQTT)

target_include_directories(MQTT
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/
)

target_sources(MQTT
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/MQTT.c
)

target_link_libraries(MQTT
        PUBLIC
        eclipse-paho-mqtt-c::paho-mqtt3c
)