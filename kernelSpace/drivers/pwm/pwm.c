#include "../../../include/kernelSpace/drivers/pwm/pwm.h"

int init_pwm(struct Gpio *gpioInfo, uint64_t pinGpio, enum PwmMode mode) {
    const struct PinmuxPinout* pinout = getPinmuxPinout(gpioInfo->addr, pinGpio);
    if(pinout == NULL) return -1;

    volatile struct PwmReg* pwm = (struct PwmReg*)pinout->pwm.pwmInfo->addr;
    
    if(pwmPinmuxInit(pinout->gpio.addr, pinout->pwm.function) != 0) return -1;

    uint8_t pwmChannel = pinout->pwm.pwmNumber % 4;
    volatile uint32_t *period = ((uint32_t*)&pwm->PERIOD0) + pwmChannel * 2;
    volatile uint32_t *hlperiod = ((uint32_t*)&pwm->HLPERIOD0) + pwmChannel * 2;
    
    *period = 100000; // 100 / 1
    *hlperiod = *period - 1;
    
    switch(mode) {
        case CONTINUOUS:
            pwm->POLARITY.PWMMODE &= (~(1 << pwmChannel));
            break;
        case FIXED:
            // pwm->POLARITY.PWMMODE |= (1 << pwmChannel);
            return -1;
            break;
        }
        
    pwm->POLARITY.POLARITY &= (~(1 << pwmChannel));

    pwm->PWM_OE.PWM_OE &= (~(1 << pwmChannel));
    pwm->PWM_OE.PWM_OE |= (1 << pwmChannel);

    pwm->PWMSTART.PWMSTART &= (~(1 << pwmChannel));

    return 0;
}

int setPwm(struct Gpio *gpioInfo, uint64_t pinGpio, uint64_t value) {
    const struct PinmuxPinout* pinout = getPinmuxPinout(gpioInfo->addr, pinGpio);
    if(pinout == NULL) return -1;
    
    volatile struct PwmReg* pwm = (struct PwmReg*)pinout->pwm.pwmInfo->addr;

    uint8_t pwmChannel = pinout->pwm.pwmNumber % 4;
 
    volatile uint32_t *period = ((uint32_t*)&pwm->PERIOD0) + pwmChannel * 2;
    volatile uint32_t *hlperiod = ((volatile uint32_t*)&pwm->HLPERIOD0) + pwmChannel * 2;

    if(value == 0) {
        pwm->PWMSTART.PWMSTART &= (~(1 << pwmChannel));
        *hlperiod = *period - 1;
        return 0;
    }

    *hlperiod = ((*period) - (value * (*period)) / 1023);

    pwm->PWMUPDATE.PWMUPDATE &= (~(1 << pwmChannel));
    pwm->PWMUPDATE.PWMUPDATE |= (1 << pwmChannel);

    pwm->PWMSTART.PWMSTART |= (1 << pwmChannel);

    return 0;
}

int getPwm(struct Gpio *gpioInfo, uint64_t pinGpio) {
    const struct PinmuxPinout* pinout = getPinmuxPinout(gpioInfo->addr, pinGpio);
    if(pinout == NULL) return -1;
    
    volatile struct PwmReg* pwm = (struct PwmReg*)pinout->pwm.pwmInfo->addr;

    uint8_t pwmChannel = pinout->pwm.pwmNumber % 4;

    volatile uint32_t *period = ((uint32_t*)&pwm->PERIOD0) + pwmChannel * 2;
    volatile uint32_t *hlperiod = ((volatile uint32_t*)&pwm->HLPERIOD0) + pwmChannel * 2;

    return ((((*period) - (*hlperiod)) * 1023 + (*period) / 2) / (*period));
}