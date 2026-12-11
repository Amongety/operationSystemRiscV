#ifndef __PWM_H__
#define __PWM_H__

#include "../mmio.h"

struct POLARITY {
    volatile uint32_t POLARITY:4;
    volatile uint32_t RES0:4;
    volatile uint32_t PWMMODE:4;
    volatile uint32_t RES1:4;
    volatile uint32_t SHIFTMODE:1;
    volatile uint32_t RES2:3;
    volatile uint32_t pclk_force_en:1;
    volatile uint32_t RES3:11;
};

struct PWMSTART {
    volatile uint32_t PWMSTART:4;
    volatile uint32_t RES:28;
};

struct PWMDONE {
    volatile uint32_t PWMDONE:4;
    volatile uint32_t RES:28;
};

struct PWMUPDATE {
    volatile uint32_t PWMUPDATE:4;
    volatile uint32_t RES:28;
};

struct PCOUNT {
    volatile uint32_t PCOUNT:24;
    volatile uint32_t RES:8;
};

struct PULSECOUNT {
    volatile uint32_t PULSECOUNT:24;
    volatile uint32_t RES:8;
};

struct SHIFTCOUNT {
    volatile uint32_t SHIFTCOUNT:24;
    volatile uint32_t RES:8;
};

struct SHIFTSTART {
    volatile uint32_t SHIFTSTART:1;
    volatile uint32_t RES:31;
};

struct PWM_OE {
    volatile uint32_t PWM_OE:4;
    volatile uint32_t RES:28;
};

struct PwmReg {
    volatile uint32_t HLPERIOD0;
    volatile uint32_t PERIOD0;
    volatile uint32_t HLPERIOD1;
    volatile uint32_t PERIOD1;
    volatile uint32_t HLPERIOD2;
    volatile uint32_t PERIOD2;
    volatile uint32_t HLPERIOD3;
    volatile uint32_t PERIOD3;
    volatile uint32_t RES0[8];
    volatile struct POLARITY POLARITY;
    volatile struct PWMSTART PWMSTART;
    volatile struct PWMDONE PWMDONE;
    volatile struct PWMUPDATE PWMUPDATE;
    volatile struct PCOUNT PCOUNT0;
    volatile struct PCOUNT PCOUNT1;
    volatile struct PCOUNT PCOUNT2;
    volatile struct PCOUNT PCOUNT3;
    volatile struct PULSECOUNT PULSECOUNT0;
    volatile struct PULSECOUNT PULSECOUNT1;
    volatile struct PULSECOUNT PULSECOUNT2;
    volatile struct PULSECOUNT PULSECOUNT3;
    volatile uint32_t RES1[4];
    volatile struct SHIFTCOUNT SHIFTCOUNT0;
    volatile struct SHIFTCOUNT SHIFTCOUNT1;
    volatile struct SHIFTCOUNT SHIFTCOUNT2;
    volatile struct SHIFTCOUNT SHIFTCOUNT3;
    volatile struct SHIFTSTART SHIFTSTART;
    volatile uint32_t RES2[15];
    volatile struct PWM_OE PWM_OE;
};

enum PwmMode {
    CONTINUOUS=0,
    FIXED,
};

int init_pwm(struct Gpio *gpioInfo, uint64_t pinGpio, enum PwmMode mode);
void setPwm(struct Gpio *gpioInfo, uint64_t pinGpio, uint64_t value);
int getPwm(struct Gpio *gpioInfo, uint64_t pinGpio);

#endif