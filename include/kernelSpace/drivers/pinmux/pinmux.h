#ifndef __PINMUX_H__
#define __PINMUX_H__

#include "../mmio.h"

struct PinmuxGpio {
    uint8_t function;
    uint64_t addr;
};

struct PinmuxPWM {
    uint8_t pwmNumber;
    uint8_t function;
    struct PWM *pwmInfo;
};

struct PinmuxPinout {
    struct PinmuxGpio gpio;
    struct PinmuxPWM pwm;
};

static int pinmuxSet(uint64_t addr, uint64_t func);
static uint64_t pinmuxGet(uint64_t addr);
static int pinmuxDisable(uint64_t addr, uint64_t func, uint64_t rep);
int pinmuxInitFixBootloader();
const struct PinmuxPinout* getPinmuxPinout(uint64_t addr, uint32_t pinGpio);
int uartPinmuxInit(uint64_t addr);
int sdmmcPinmuxInit(uint64_t addr);
int gpioPinmuxInit(uint64_t addr, uint8_t function);
int i2cPinmuxInit(uint64_t addr);
int pwmPinmuxInit(uint64_t addr, uint8_t function);

#endif