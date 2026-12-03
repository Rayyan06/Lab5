////////////////////////////////////////////////////////////////////////
//** ENGR-2350 Template Project 
//** NAME: Rayyan Khan
//** RIN: 662135612
//** TEMPLATE VERSION: v.99.1 (2026-10-27)
////////////////////////////////////////////////////////////////////////
#include "engr2350_mspm0.h"

#include "encoder.h"
#include "utility.h"
#include "motor.h"
#include "rgb_led.h"
#include "compass.h"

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

void timerInit();
void initMotorTimer();
void initEncoderTimer();
void init100msTimer();

// Add global variables here as needed.
const uint8_t RANGER_ADDR = 0x70;
const uint8_t REQUEST_NEW_DISTANCE = 0x51;

enum DRIVING_STATES {
    DISABLED,
    ENABLED
};

const int16_t GRAVITY = 939;
const int16_t DELTA_MOTION_THRESHOLD = 1000;

bool checkEnable();
bool checkDisable();

enum DRIVING_STATES DRIVING_STATE = DISABLED;

uint16_t sample_number = 0;

bool flag_100ms = 0;
bool start_flag = 0;

I2C_ControllerConfig I2C_cc;


int main() {      
    sysInit();
    GPIOInit();
    I2CInit();
    timerInit();
    
    setRGBLED(RED_COLOR);

    while(1) {  
        switch(DRIVING_STATE) {
            case DISABLED:
                delay_cycles(32e4);
                if (readAccelerometer() > (GRAVITY + DELTA_MOTION_THRESHOLD)) {
                    delay_cycles(32e6); // wait 1 second
                    GPIO_clearPins(GPIOB, GPIO_PIN26); // clear RED
                    GPIO_setPins(GPIOB, GPIO_PIN27); // Set Green
                    DRIVING_STATE = ENABLED;
                }
                break;        
            
            case ENABLED:
    
                if (readAccelerometer() < (GRAVITY - DELTA_MOTION_THRESHOLD)) {
                    delay_cycles(32e4);
                    // setRGBLED(RED_COLOR);
                    if (readAccelerometer() < (GRAVITY - DELTA_MOTION_THRESHOLD)) {
                        delay_cycles(32e6);
                        GPIO_clearPins(GPIOB, GPIO_PIN27); // clear GREEN
                        GPIO_setPins(GPIOB, GPIO_PIN26); // Set RED
                        DRIVING_STATE = DISABLED;
                    }
                }
                    
                
         
                if(flag_100ms){
                    flag_100ms = 0;
                    
                    int8_t compass_pitch = readCompassPitch();
                    
                    printf("Compass pitch: %d\r\n", compass_pitch);

                    float desired_speed = compass_pitch;

                    float delta_v = 0;

                    leftMotor.des_speed = desired_speed + delta_v;
                    rightMotor.des_speed = desired_speed - delta_v;

                    commandMotorWithControl(&leftMotor);
                    commandMotorWithControl(&rightMotor);
                }

                // delay_cycles(32e4); // cooldown

                break;
            default:
                printf("ERROR!\r\n");
                exit(1);
        }
    }
}      


void I2CInit() {
    // Initialize I2C1 to operate as a controller
    I2C_cc.addrMode = I2C_ADDR_MODE_7BIT;
    I2C_cc.bitRate = 100000; // 100 kb/s
    I2C_cc.busclkRate = f_BUSCLK;

    I2C_initController(I2C1,  &I2C_cc);
}


void GPIOInit(){
    initCompassGPIO();

    initMotorGPIO(&leftMotor);
    initMotorGPIO(&rightMotor);
    
    // Enable the PWM outputs for TIMG8_C0/C1 
    GPIO_initPeripheralFunction(GPIOB,GPIO_PIN6|GPIO_PIN7,GPIO_PB7_PF_TIMG8_C1); // function 5 for both, cooresponds to GPIO_PA6_PF_TIMG8_C0 and GPIO_PA7_PF_TIMG8_C1, respectively

    // Enable the Encoder inputs to TIMG6_C0/C1
    GPIO_initPeripheralFunction(GPIOB,GPIO_PIN10|GPIO_PIN11,5); // function 5 for both, cooresponds to GPIO_PB10_PF_TIMG6_C0 and GPIO_PB11_PF_TIM6_C1, respectively

    GPIO_initDigitalOutput(GPIOB, GPIO_PIN26 | GPIO_PIN27);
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


