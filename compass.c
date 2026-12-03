#include "engr2350_mspm0.h"

#include "compass.h"
#include "constants.h"


void initCompassGPIO() {
    // Configure PA15 and PA16 for the SCL and SDA functions respectively, corresponding to I2C module 1
    GPIO_initPeripheralFunction(GPIOA, GPIO_PIN15, GPIO_PA15_PF_I2C1_SCL);
    GPIO_initPeripheralFunction(GPIOA, GPIO_PIN16, GPIO_PA16_PF_I2C1_SDA);

    // Configure PA15 and PA16 to be open-drain
    GPIO_setOpenDrain(GPIOA, GPIO_PIN15 | GPIO_PIN16);
}

int8_t readCompassPitch() {
    uint8_t arry[1]; // at least as long as the longest write used
    
    I2C_readData(I2C1, COMPASS_ADDR, PITCH_ANGLE_REGISTER, arry, 1);
    
    int8_t data = arry[0];

    return data;
}


int16_t readAccelerometer(){
    uint8_t buffer[2];

    //read Y-axis accelerometer data from registers 0x0E and 0x0F
    I2C_readData(I2C1, COMPASS_ADDR, ACCELEROMETER_Z_REGISTER, buffer, 2);
    int16_t data = (buffer[0] << 8) + buffer[1];

    //when up moved fast accelerometer: 3944, 4099, 2928
    //Down: [-2000, -1200]
    return data;
}