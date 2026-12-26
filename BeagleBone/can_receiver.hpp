
#ifndef can_receiver
#define can receiver

#include <fstream>
#include <atomic>
#include "sensor_decoder.hpp"

void handle_signal(int signal);
int open_can_socket(const char* interface_name = "can0");
// int open_can_socket();

int connect_to_ubuntu();

void log_sensor_data(std::ofstream& csv_file,
                     const SensorData& sensor);

#endif 	
