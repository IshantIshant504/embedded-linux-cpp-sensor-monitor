#include <csignal>
#include <iostream>
#include <atomic>
#include <linux/can.h>
#include <cerrno>
#include <cstdio>
#include <unistd.h>
#include "can_receiver.hpp"
#include "sensor_decoder.hpp"

std::atomic<bool> running(true);
void handle_signal(int signal)
{
    if (signal == SIGINT || signal == SIGTERM) {
        running.store(false);
    }
}

int main()
{
std::signal(SIGINT, handle_signal);
std::signal(SIGTERM, handle_signal);
   int received_frame = 0;
  int  rejected_frame = 0;
int decoded_frame = 0;
    int passed = 0;
    int failed = 0;

    auto check = [&](const char* name, bool condition) {
        if (condition) {
            std::cout << "[PASS] " << name << '\n';
            ++passed;
        } else {
            std::cout << "[FAIL] " << name << '\n';
            ++failed;
        }
    };
int sock = open_can_socket("vcan0");
//int sock = open_can_socket();
    if(sock < 0){
   std::cerr << "The file descriptor failure. " << '\n';
    return 1;} 
     while (running.load()) {
        struct can_frame frame {};

        ssize_t n = read(sock, &frame, sizeof(frame));
        if (n < 0) {
    if (errno == EINTR)
        continue;

    if (errno == EAGAIN || errno == EWOULDBLOCK) {
        std::cerr << "Warning: No CAN frame received "
                  << "within 3 seconds.\n";
        continue;
    }

    perror("read");
   ++failed;      
    break;
}

     if (n != sizeof(frame)) {
    continue;
}
received_frame++;
SensorData sensor{};

    bool valid = decode_sensor_frame(frame, sensor);

    check("Valid frame accepted", valid);
if(valid)
{   decoded_frame++;
    check("Temperature within valid range",
           sensor.temperature_c >= -40.0 && sensor.temperature_c <= 85.0);
    check("Pressure within valid range",
         sensor.pressure_hpa >=  300.0 && sensor.pressure_hpa <= 1100.0);

    check("Humidity within valid range",
          sensor.humidity_rh >= 0.0 && sensor.humidity_rh <= 100);
      break;
}   else{
rejected_frame++;
    continue;}
}
close(sock);

std::cout << "The passed test" << passed << '\n';
std::cout << "The failed test" << failed << '\n';
std::cout << "The received frame" << received_frame << '\n';
std::cout << "The rejected frame" << rejected_frame << '\n';
std::cout << "The  successfully decoded frame" << decoded_frame << '\n';
  
bool success = received_frame > 0 &&
               decoded_frame > 0 &&
               rejected_frame == 0 &&
               failed == 0;

std::cout << (success ? "\nIntegration Test Passed\n"
           : "\nIntegration Test Failed\n");

return success ? 0 : 1;

}

