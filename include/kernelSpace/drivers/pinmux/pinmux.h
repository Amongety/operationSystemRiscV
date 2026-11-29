#ifndef __PINMUX_H__
#define __PINMUX_H__

#include "../mmio.h"

static int pinmuxSet(uint64_t addr, uint64_t func);
static uint64_t pinmuxGet(uint64_t addr);
static int pinmuxDisable(uint64_t addr, uint64_t func, uint64_t rep);
int pinmuxInitFixBootloader();
int uartPinmuxInit(uint64_t addr);
int sdmmcPinmuxInit(uint64_t addr);
int gpioPinmuxInit(uint64_t addr, uint32_t pin);
int i2cPinmuxInit(uint64_t addr);
int pwmPinmuxInit(uint64_t addr, uint32_t channel, uint32_t pin);

#endif