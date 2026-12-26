cmake_minimum_required(VERSION 3.16)
project(BME280_CAN_Monitor LANGUAGES CXX)
find_package(GTest REQUIRED)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(sensor_decoder
    sensor_decoder.cpp
)
add_library(can_receiver
    can_receiver.cpp
)

add_library(oled_display
      oled_display.cpp
)
add_executable(unit_tests
    test_sensor_decoder_gtest.cpp
)
add_executable(test_can_integration
   test_can_integration.cpp
)
add_executable(bme280_can_receiver
    bme280_can_receiver.cpp
)
target_link_libraries(bme280_can_receiver
    PRIVATE
           sensor_decoder
           can_receiver
           oled_display
)
target_link_libraries(unit_tests
    PRIVATE
      sensor_decoder
      GTest::gtest_main
)
target_link_libraries(test_can_integration
    PRIVATE
 sensor_decoder
 can_receiver
 GTest::gtest_main
)
target_compile_options(bme280_can_receiver PRIVATE
    -Wall
    -Wextra
)
target_compile_options(oled_display PRIVATE
    -Wall
    -Wextra
)
target_compile_options(unit_tests PRIVATE
    -Wall
    -Wextra
)
target_compile_options(sensor_decoder PRIVATE
    -Wall
   -Wextra
)
target_compile_options(test_can_integration PRIVATE
    -Wall
   -Wextra
)
target_compile_options(can_receiver PRIVATE
    -Wall
   -Wextra
)
enable_testing()
add_test(NAME SensorDecoderUnitTest
     COMMAND unit_tests
)
add_test(NAME canintegrationtest
COMMAND test_can_integration)
