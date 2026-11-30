////////////////////////////////////////////////////////////////////////
//** ENGR-2350 Template Project 
//** NAME: Rayyan Khan
//** RIN: 662135612
//** TEMPLATE VERSION: v.99.1 (2026-10-27)
//** This is the base project for several activities and labs throughout
//** the course.  The outline provided below isn't necessarily *required*
//** by a C program; however, this format is required within ENGR-2350
//** to ease debugging/grading by the staff.
////////////////////////////////////////////////////////////////////////

// We'll always add this include statement. This basically takes the
// code contained within the "engr2350_mspm0.h" file and adds it here.
#include "engr2350_mspm0.h"

#include "encoder.h"
#include "utility.h"
#include "motor.h"

Timers_TimerConfig t0cfg; // 100 ms Timer

Encoder leftEncoder, rightEncoder;

Motor leftMotor = {
    .ccr_val = 0,
    .des_speed = 0,
    .k_I = k_I_value,
    .error_sum = 0,
    .ena_pin = GPIO_PIN15,
    .dir_pin = GPIO_PIN8,
    .timer_ccr = TIMER_CCR_CCR1,
    .encoder = &leftEncoder
};

Motor rightMotor = {
    .ccr_val = 0,
    .des_speed = 0,
    .k_I = k_I_value,
    .error_sum = 0,
    .ena_pin = GPIO_PIN16,
    .dir_pin = GPIO_PIN0,
    .timer_ccr = TIMER_CCR_CCR0,
    .encoder = &rightEncoder
};

// Add function prototypes here as needed.
void I2CGPIOInit();
void GPIOInit();
void I2CInit();

int8_t readCompassPitch();
uint16_t readRanger();

int16_t readAccelerometer();


void timerInit();
void initMotorTimer();
void initEncoderTimer();
void init100msTimer();

// Add global variables here as needed.
const uint32_t f_BUSCLK = 32000000; // 32MHz
const uint8_t COMPASS_ADDR = 0x60;
const uint8_t RANGER_ADDR = 0x70;
const uint8_t PITCH_ANGLE_REGISTER = 4;
const uint8_t REQUEST_NEW_DISTANCE = 0x51;
const uint8_t ACCELEROMETER_REGISTER = 0x10; //Z-axis, 16 bit signed int value


uint16_t sample_number = 0;

// START Control Algorithm Variables

// Velocities (in duty cycle units)
// END Control Algorithm Variables

bool flag_100ms = 0;
bool start_flag = 0;

I2C_ControllerConfig I2C_cc;

int main() {      /// Main Function ///
    
    // Add local variables here as needed.

    // We will always call the sysInit function first to set 
    // up the microcontroller for how we are going to use it.
    // Do not use printf() above this line
    sysInit();
    GPIOInit();
    I2CInit();
    timerInit();

    // Place initialization code (or run-once) code here
    
    while(1) {  
        int8_t compass_pitch = readCompassPitch();
        // printf("Compass: %d\r\n",compass_pitch /*, readRanger() */);
        int16_t accelerometer_data = readAccelerometer();
        printf("Accelerometer: %d\n", accelerometer_data);
        if(accelerometer_data > 2500){
            start_flag = 1;
            //light green
        } else if(accelerometer_data < -1200){
            start_flag = 0;
            //light red
        }
        delay_cycles(32e6);//delay one second


        delay_cycles(3.2e6); // Wait 1/10 of a second
        /*
        if(flag_100ms){
                        
            flag_100ms = 0;
            
            int8_t compass_pitch = readCompassPitch();
            printf("Compass: %d\r\n",compass_pitch /*, readRanger() */);
            int16_t accelerometer_data = readAccelerometer();
            printf("Accelerometer: %d\n", accelerometer_data);


            // CONVERT THE SPEED POTENTIOMETER MEASUREMENT TO A DESIRED DUTY CYCLE
            
            float desired_speed = compass_pitch;

            // printf("Desired %.2f\r\n", desired_speed);

            float delta_v = 0;

            leftMotor.des_speed = desired_speed + delta_v;
            rightMotor.des_speed = desired_speed - delta_v;

            commandMotorWithControl(&leftMotor);
            commandMotorWithControl(&rightMotor);
        }
    }   

}      


// Add function declarations here as needed
void I2CGPIOInit() {
    // Configure PA15 and PA16 for the SCL and SDA functions respectively, corresponding to I2C module 1
    GPIO_initPeripheralFunction(GPIOA, GPIO_PIN15, GPIO_PA15_PF_I2C1_SCL);
    GPIO_initPeripheralFunction(GPIOA, GPIO_PIN16, GPIO_PA16_PF_I2C1_SDA);

    // Configure PA15 and PA16 to be open-drain
    GPIO_setOpenDrain(GPIOA, GPIO_PIN15 | GPIO_PIN16);
}

void I2CInit() {
    // Initialize I2C1 to operate as a controller
    I2C_cc.addrMode = I2C_ADDR_MODE_7BIT;
    I2C_cc.bitRate = 100000; // 100 kb/s
    I2C_cc.busclkRate = f_BUSCLK;

    I2C_initController(I2C1,  &I2C_cc);
}

int8_t readCompassPitch() {
    uint8_t arry[1]; // at least as long as the longest write used
    
    // Read from registers 2 and 3
    I2C_readData(I2C1, COMPASS_ADDR, PITCH_ANGLE_REGISTER, arry, 1);
    
    int8_t data = arry[0];

    return data;
}

int16_t readAccelerometer(){
    uint8_t buffer[2];

    //read Y-axis accelerometer data from registers 0x0E and 0x0F
    I2C_readData(I2C1, COMPASS_ADDR, ACCELEROMETER_REGISTER, buffer, 2);
    int16_t data = (buffer[0] << 8) + buffer[1];

    //when up moved fast accelerometer: 3944, 4099, 2928
    //Down: [-2000, -1200]
    return data;
}


void GPIOInit(){
    I2CGPIOInit();

    initMotorGPIO(&leftMotor);
    initMotorGPIO(&rightMotor);
    
    // Enable the PWM outputs for TIMG8_C0/C1 
    GPIO_initPeripheralFunction(GPIOB,GPIO_PIN6|GPIO_PIN7,GPIO_PB7_PF_TIMG8_C1); // function 5 for both, cooresponds to GPIO_PA6_PF_TIMG8_C0 and GPIO_PA7_PF_TIMG8_C1, respectively

    // Enable the Encoder inputs to TIMG6_C0/C1
    GPIO_initPeripheralFunction(GPIOB,GPIO_PIN10|GPIO_PIN11,5); // function 5 for both, cooresponds to GPIO_PB10_PF_TIMG6_C0 and GPIO_PB11_PF_TIM6_C1, respectively

}


void init100msTimer() {
    printf("Initializing 100ms Timer\r\n");
    // 100ms timer
    t0cfg.mode = TIMER_MODE_PERIODIC_UP; // UP or DOWN
    t0cfg.clksrc = TIMER_CLOCK_LFCLK;
    t0cfg.clkdivratio = TIMER_CLOCK_DIVIDE_1;
    t0cfg.clkprescale = 0;
    t0cfg.period = 3276;

    Timers_initTimer(TIMG0,&t0cfg); 
    Timers_enableInterrupt(TIMG0,TIMER_INTSRC_ZERO);
    NVIC_EnableIRQ(TIMG0_INT_IRQn);
    Timers_startTimer(TIMG0);
}

void timerInit() {
    printf("Initializing Timers\r\n");
    initMotorTimer();
    initEncoderTimer();
    init100msTimer();
}

        //--
void TIMG6_IRQHandler(){

    uint32_t ints = Timers_getPendingInterrupts(TIMG6);

    if(ints & TIMER_INTSRC_ZERO){ // Interrupt for timer reset

        Timers_clearInterrupt(TIMG6,TIMER_INTSRC_ZERO);
        resetEncoderCount(&leftEncoder);
        resetEncoderCount(&rightEncoder);
    }

    if(ints & TIMER_INTSRC_CCR0_UP){ // Tracking Left Wheel

        Timers_clearInterrupt(TIMG6,TIMER_INTSRC_CCR0_UP);
        uint16_t ccr_val = Timers_getCCRValue(TIMG6,TIMER_CCR_CCR0);

        updateEncoder(&leftEncoder, ccr_val);

    }

    //++ copied version of above -- Tracking Right Wheel

    if(ints & TIMER_INTSRC_CCR1_UP){
        Timers_clearInterrupt(TIMG6,TIMER_INTSRC_CCR1_UP);
        uint16_t ccr_val = Timers_getCCRValue(TIMG6,TIMER_CCR_CCR1);

        updateEncoder(&rightEncoder, ccr_val);
    }
}


// 100 ms Timer ISR

void TIMG0_IRQHandler(){
    Timers_getActiveInterrupt(TIMG0);
    flag_100ms = 1;
}


