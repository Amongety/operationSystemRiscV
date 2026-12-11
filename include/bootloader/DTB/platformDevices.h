#ifndef __PLATFORM_DEVICES_H__
#define __PLATFORM_DEVICES_H__

#define UART_MAX 5
#define GPIO_MAX 5
#define I2C_MAX 5
#define PWM_MAX 4

struct Uart {
	uint64_t addr;
	uint64_t size;
};

struct SdCard {
	uint64_t addr;
	uint64_t size;
};

struct Gpio {
	uint64_t addr;
	uint64_t size;
};

struct I2C {
	uint64_t addr;
	uint64_t size;
};

struct PinMux {
	uint64_t addr;
	uint64_t size;
};

struct PWM {
	uint64_t addr;
	uint64_t size;
};

struct DtbPlatform {
	struct Uart uart[UART_MAX];
	struct SdCard sd;
	struct Gpio gpio[GPIO_MAX];
	struct I2C i2c[I2C_MAX];
	struct PinMux pinmux;
	struct PWM pwm[PWM_MAX];
};

#endif
