#include <gtest/gtest.h>
#include "sensor_decoder.hpp"
#include <linux/can.h>

TEST(sensordecodertest, validcanisaccepted){
struct can_frame frame{};
frame.can_id = 0x123;
frame.can_dlc = 8;

frame.data[0] = 0x09;
frame.data[1] = 0XC4;
frame.data[2] = 0x00;
    frame.data[3] = 0x01;
    frame.data[4] = 0x77;
    frame.data[5] = 0x00;
    frame.data[6] = 0x13;
    frame.data[7] = 0x88;
SensorData sensor;

int valid = decode_sensor_frame(frame, sensor);

EXPECT_TRUE(valid);
EXPECT_DOUBLE_EQ(sensor.temperature_c, 25.0);
EXPECT_DOUBLE_EQ(sensor.pressure_hpa, 960.0);
EXPECT_DOUBLE_EQ(sensor.humidity_rh, 50.0);
EXPECT_GE(sensor.temperature_c, -40.0);
EXPECT_LE(sensor.temperature_c, 85.0);  
}
TEST(sensordecoderidtest, invalidcanidisrejected){
struct can_frame frame{};
frame.can_id = 0x124;
SensorData sensor;

int invalid = decode_sensor_frame(frame, sensor);

EXPECT_FALSE(invalid);
}
TEST(sensordecoderdlctest, invalidcandlcisrejected){
struct can_frame frame{};
frame.can_dlc = 7;
SensorData sensor;

int invalid = decode_sensor_frame(frame, sensor);

EXPECT_FALSE(invalid);
}
TEST(sensordecoderEFFtest, invalidcanEFFisrejected){
struct can_frame frame{};
frame.can_id = 0x123 | CAN_EFF_FLAG;
SensorData sensor;

int invalid = decode_sensor_frame(frame, sensor);

EXPECT_FALSE(invalid);
}
TEST(sensordecoderRTRtest, invalidcanRTRisrejected){
struct can_frame frame{};
frame.can_id = 0x123 | CAN_RTR_FLAG;
SensorData sensor;

int invalid = decode_sensor_frame(frame, sensor);

EXPECT_FALSE(invalid);
}
TEST(sensordecoderERRtest, invalidcanERRisrejected){
struct can_frame frame{};
frame.can_id = 0x123 | CAN_ERR_FLAG;
SensorData sensor;

int invalid = decode_sensor_frame(frame, sensor);

EXPECT_FALSE(invalid);
}
TEST(sensormintemptest, validminitempcheck){
struct can_frame frame{};
frame.can_id = 0x123;
frame.can_dlc = 8;

frame.data[0] = 0xF0;
frame.data[1] = 0x60;

SensorData sensor;
int valid = decode_sensor_frame(frame, sensor);
EXPECT_TRUE(valid);
EXPECT_DOUBLE_EQ(sensor.temperature_c, -40.0);
}
TEST(sensormaxtemptest, validmaxitempcheck){
struct can_frame frame{};
frame.can_id = 0x123;
frame.can_dlc = 8;

frame.data[0] = 0x21;
frame.data[1] = 0x34;

SensorData sensor;
int valid = decode_sensor_frame(frame, sensor);
EXPECT_TRUE(valid);
EXPECT_DOUBLE_EQ(sensor.temperature_c, 85.0);
}

