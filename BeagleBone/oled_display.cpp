#include "oled_display.hpp"
#include <iostream>
int main() {
    OLED oled;
    std::cout << "Opening OLED..." << std::endl;
    if (!oled.openDevice()) {
        return 1;
    }
    if (!oled.initialize()) {
        std::cerr << "OLED initialization failed." << std::endl;
        oled.closeDevice();
        return 1;
    }

    if (!oled.clearDisplay()) {
        std::cerr << "Could not clear display." << std::endl;
        oled.closeDevice();
        return 1;
    }

    std::cout << "Displaying SENSOR..." << std::endl;

    if (!oled.drawText("SENSOR", 0, 0) ||
    !oled.drawText("MONITOR", 0, 1) ||
    !oled.drawText("BBB LINUX", 0, 2) ||
    !oled.drawText("CAN READY", 0, 3)) {
    std::cerr << "Could not display text." << std::endl;
    oled.closeDevice();
    return 1;
}

    std::cout << "Text test completed." << std::endl;

    oled.closeDevice();
    return 0;
}

  


