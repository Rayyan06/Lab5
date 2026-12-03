#include "engr2350_mspm0.h"
#include "rgb_led.h"

const uint8_t colors[3] = { RED, GREEN, BLUE };

void initRGBLEDGPIO() {
    GPIO_initDigitalOutput(GPIOB, RED | BLUE | GREEN);
}

void setRGBLED(uint8_t color_num) {
    clearRGBLED();
    GPIO_setPins(GPIOB, colors[color_num]);
}

void clearRGBLED() {
    GPIO_clearPins(GPIOB, RED | GREEN | BLUE);
}