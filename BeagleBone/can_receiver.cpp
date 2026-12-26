#include "sensor_decoder.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <atomic>
#include <cstring>
#include <ctime>
#include <cstdio>
#include <csignal>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
SensorData sensor{};

// int open_can_socket()
int open_can_socket(const char* interface_name)
{
    int sock = socket(PF_CAN, SOCK_RAW, CAN_RAW);

    if (sock < 0) {
        perror("socket");
        return -1;
    }
    
    struct timeval timeout {};
    timeout.tv_sec = 3;
    timeout.tv_usec = 0;

    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
                &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt SO_RCVTIMEO");
        close(sock);
        return -1;
    }
 
    struct ifreq ifr {};
std::strncpy(ifr.ifr_name, interface_name, IFNAMSIZ - 1);
//    std::strncpy(ifr.ifr_name, "can0", IFNAMSIZ - 1);

    if (ioctl(sock, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl");
        close(sock);
        return -1;
    }

    struct sockaddr_can addr {};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(sock, reinterpret_cast<struct sockaddr*>(&addr),
             sizeof(addr)) < 0) {
        perror("bind");
        close(sock);
        return -1;
    }

    struct can_filter filter {};
    filter.can_id = 0x123;
    filter.can_mask = CAN_SFF_MASK;

    if (setsockopt(sock, SOL_CAN_RAW, CAN_RAW_FILTER,
                   &filter, sizeof(filter)) < 0) {
        perror("setsockopt CAN_RAW_FILTER");
        close(sock);
        return -1;
    }

    return sock;
}
int connect_to_ubuntu()
{
    int tcp_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (tcp_sock < 0) {
        perror("TCP socket");
        return -1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);

    if (inet_pton(AF_INET, "192.168.50.3",
                  &server_addr.sin_addr) != 1) {
        std::cerr << "Invalid Ubuntu IP address\n";
        close(tcp_sock);
        return -1;
    }

    if (connect(tcp_sock,
                reinterpret_cast<sockaddr*>(&server_addr),
                sizeof(server_addr)) < 0) {
        perror("TCP connect to Ubuntu");
        close(tcp_sock);
        return -1;
    }

    std::cout << "Connected to Ubuntu TCP receiver at "
              << "192.168.50.3:5000\n";

    return tcp_sock;
}
void log_sensor_data(std::ofstream& csv_file,
                     const SensorData& sensor)
{
    std::time_t now = std::time(nullptr);
    std::tm* local_time = std::localtime(&now);

    if (local_time == nullptr) {
        std::cerr << "Error: Could not obtain local time.\n";
        return;
    }

    std::cout << "[" 
              << std::put_time(local_time, "%Y-%m-%d %H:%M:%S")
              << "] "
              << std::fixed << std::setprecision(2)
              << "Temperature: " << sensor.temperature_c
              << " C | Pressure: " << sensor.pressure_hpa
              << " hPa | Humidity: " << sensor.humidity_rh
              << " %RH\n";

    csv_file << std::put_time(local_time, "%Y-%m-%d %H:%M:%S")
             << ","
             << std::fixed << std::setprecision(2)
             << sensor.temperature_c << ","
             << sensor.pressure_hpa << ","
             << sensor.humidity_rh << "\n";

    csv_file.flush();

    if (!csv_file) {
        std::cerr << "Error: Failed to write sensor_log.csv\n";
    }
}
