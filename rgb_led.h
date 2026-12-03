#ifndef RGBLED_H
#define RGBLED_H

#define BLUE GPIO_PIN22
#define GREEN GPIO_PIN27
#define RED GPIO_PIN26

#define RED_COLOR 0
#define GREEN_COLOR 1

extern const uint8_t colors[3];

void initRGBLEDGPIO();
void setRGBLED(uint8_t color_num);
void clearRGBLED();

#endif