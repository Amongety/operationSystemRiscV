#include "../../../include/kernelSpace/drivers/pinmux/pinmux.h"

static const struct PinmuxPinout settingsPinmux[5][32];

static int pinmuxSet(uint64_t addr, uint64_t function) {
    if(function >= 8) return -1;

    volatile uint64_t *reg = (volatile uint64_t*)addr;
    uint64_t value = *reg;
    
    if(value & 0x7 == function) return 0;
    
    value &= (~((uint64_t)0x7));
    value |= function;
    *reg = value;
    
    return 0;
}

static uint64_t pinmuxGet(uint64_t addr) {
    return *(volatile uint64_t*)addr & 0x7U;
}

static int pinmuxDisable(uint64_t addr, uint64_t function, uint64_t replacement) {
    if(pinmuxGet(addr) == function) return pinmuxSet(addr, replacement);

    return 0;
}

int pinmuxInitFixBootloader() {
    /* I2C1 */
    // B17 B18
    if(pinmuxDisable(0x0300114C, 5, 3) != 0 || pinmuxDisable(0x03001150, 5, 3)) return -1;
    /* I2C2 */
    // E12 E13 E1 E2
    if(pinmuxDisable(0x030010B8, 0, 3) != 0 || pinmuxDisable(0x030010BC, 0, 3) != 0 || pinmuxDisable(0x030010A8, 6, 0) != 0 || pinmuxDisable(0x030010AC, 6, 0) != 0) return -1;
    /* I2C4 */
    // B1 B2
    if(pinmuxDisable(0x030010F0, 2, 3) != 0 || pinmuxDisable(0x030010F4, 2, 3) != 0) return -1;
    
    return 0;
}

const struct PinmuxPinout* getPinmuxPinout(uint64_t addr, uint32_t pinGpio) {
    switch(addr) {
        case 0x03020000:
            return &settingsPinmux[0][pinGpio];
        case 0x03021000:
            return &settingsPinmux[1][pinGpio];
        case 0x03022000:
            return &settingsPinmux[2][pinGpio];
        case 0x03023000:
            return &settingsPinmux[3][pinGpio];
        case 0x05021000:
            return &settingsPinmux[4][pinGpio];
        default: 
            return NULL;
    }
    return NULL;
}

int uartPinmuxInit(uint64_t addr) {
    switch(addr) {
        case 0x04140000:
            // A16 A17
            if(pinmuxSet(0x03001040, 0) != 0 || pinmuxSet(0x03001044, 0) != 0) return -1;
            break;

        case 0x04150000:
            // A19 A18
            if(pinmuxSet(0x03001064, 6) != 0 || pinmuxSet(0x03001068, 6) != 0) return -1;
            break;
        
        case 0x04160000:
            // B15 B16
            if(pinmuxSet(0x03001144, 6) != 0 || pinmuxSet(0x03001148, 6) != 0) return -1;
            break;
        
        case 0x04170000:
            // B1 B2
            if(pinmuxSet(0x030010F0, 7) != 0 || pinmuxSet(0x030010F4, 7) != 0) return -1;
            break;

        default:
            return -1;
    }

    return 0;
}

int sdmmcPinmuxInit(uint64_t addr) {
    switch(addr) {
        case 0x04310000:
            if(pinmuxSet(0x0300101C, 0) != 0 || pinmuxSet(0x03001020, 0) != 0 || pinmuxSet(0x03001024, 0) != 0 || pinmuxSet(0x03001028, 0) != 0 || pinmuxSet(0x0300102C, 0) != 0 || pinmuxSet(0x03001030, 0) != 0 || pinmuxSet(0x03001034, 0) != 0) return -1;
            break;

        case 0x04320000:
            if(pinmuxSet(0x03001194, 1) != 0 || pinmuxSet(0x03001198, 1) != 0 || pinmuxSet(0x0300119C, 1) != 0 || pinmuxSet(0x030011A0, 1) != 0 || pinmuxSet(0x030011A4, 7) != 0 || pinmuxSet(0x030011A8, 7) != 0) return -1;
            break;
        
        default:
            return -1;
    }
}

int gpioPinmuxInit(uint64_t addr, uint8_t function) {
    if(pinmuxSet(addr, function) == -1) return -1;

    return 0;
}

int i2cPinmuxInit(uint64_t addr) {
    switch(addr) {
        case 0x04000000:
            break;

        case 0x04010000:
            // B11 B12
            if(pinmuxSet(0x03001134, 6) != 0 || pinmuxSet(0x03001138, 6) != 0) return -1;
            break;

        case 0x04020000:
            // B13 B14
            if(pinmuxSet(0x0300113C, 6) != 0 || pinmuxSet(0x03001140, 6) != 0) return -1;
            break;
        
        case 0x04030000:
            break;

        case 0x04040000:
            // B20 B21
            if(pinmuxSet(0x03001158, 7) != 0 || pinmuxSet(0x0300115C, 7) != 0) return -1;
            break;

        default:
            return -1;
    }

    return 0;
}

int pwmPinmuxInit(uint64_t addr, uint8_t function) {
    if(pinmuxSet(addr, function) == -1) return -1;

    return 0;
}

static const struct PinmuxPinout settingsPinmux[5][32] = {
    /* GPIOA */
    [0] = {
        [0] = {3, 0x03001000},
        [1] = {3, 0x03001004},
        [2] = {3, 0x03001008},
        [3] = {3, 0x0300100C},
        [4] = {3, 0x03001010},
        [5] = {3, 0x03001014},
        [6] = {3, 0x03001018},
        [7] = {3, 0x0300101C},
        [8] = {3, 0x03001020},
        [9] = {3, 0x03001024},
        [10] = {3, 0x03001028},
        [11] = {3, 0x0300102C},
        [12] = {3, 0x03001030},
        [13] = {3, 0x03001034},
        [14] = {3, 0x03001038},
        [15] = {3, 0x0300103C},
        [16] = {3, 0x03001040, 4, 2, &globalDTB.pwm[1]},
        [17] = {3, 0x03001044, 5, 2, &globalDTB.pwm[1]},
        [18] = {3, 0x03001068, 6, 2, &globalDTB.pwm[1]},
        [19] = {3, 0x03001064, 7, 2, &globalDTB.pwm[1]},
        [20] = {3, 0x0300106C},
        [21] = {3, 0x03001048},
        [22] = {3, 0x03001050},
        [23] = {3, 0x0300105C},
        [24] = {3, 0x03001060},
        [25] = {3, 0x03001054},
        [26] = {3, 0x0300104C},
        [27] = {3, 0x03001058},
        [28] = {3, 0x03001070},
        [29] = {3, 0x03001074},
        [30] = {3, 0x03001078},
    },
    /* GPIOB */
    [1] = {
        [0] = {3, 0x030010EC},
        [1] = {3, 0x030010F0, 12, 4, &globalDTB.pwm[3]},
        [2] = {3, 0x030010F4, 13, 4, &globalDTB.pwm[3]},
        [3] = {3, 0x030010F8},
        [4] = {3, 0x030010FC},
        [5] = {3, 0x03001100},
        [6] = {3, 0x03001108},
        [7] = {3, 0x03001118},
        [8] = {3, 0x03001114},
        [9] = {3, 0x03001120},
        [10] = {3, 0x0300111C},
        [11] = {3, 0x03001134, 1, 0, &globalDTB.pwm[0]},
        [12] = {3, 0x03001138, 2, 0, &globalDTB.pwm[0]},
        [13] = {3, 0x0300113C, 3, 0, &globalDTB.pwm[0]},
        [14] = {3, 0x03001140},
        [15] = {3, 0x03001144},
        [16] = {3, 0x03001148},
        [17] = {3, 0x0300114C},
        [18] = {3, 0x03001150},
        [19] = {3, 0x03001154, 2, 6, &globalDTB.pwm[0]},
        [20] = {3, 0x03001158, 3, 6, &globalDTB.pwm[0]},
        [21] = {3, 0x0300115C},
        [22] = {3, 0x03001160},
        [23] = {3, 0x030011CC},
        [24] = {3, 0x03001128},
        [25] = {3, 0x03001124},
        [26] = {3, 0x03001130},
        [27] = {3, 0x0300112C},
    },
    /* GPIOC */
    [2] = {
        [0] = {3, 0x03001164},
        [1] = {3, 0x03001168},
        [2] = {3, 0x0300116C},
        [3] = {3, 0x03001170},
        [4] = {3, 0x03001174},
        [5] = {3, 0x03001178},
        [6] = {3, 0x0300117C},
        [7] = {3, 0x03001180},
        [8] = {3, 0x03001184},
        [9] = {3, 0x03001188},
        [10] = {3, 0x0300118C},
        [11] = {3, 0x03001190},
        [12] = {3, 0x030011B4},
        [13] = {3, 0x030011B8},
        [14] = {3, 0x030011AC},
        [15] = {3, 0x030011B0},
        [16] = {3, 0x030011A4},
        [17] = {3, 0x030011A8},
        [18] = {3, 0x03001194},
        [19] = {3, 0x03001198},
        [20] = {3, 0x0300119C},
        [21] = {3, 0x030011A0},
        [22] = {3, 0x030011C0},
        [23] = {3, 0x030011BC},
        [24] = {3, 0x030011C8},
        [25] = {3, 0x030011C4},
    },
    /* GPIOD */
    [3] = {
        {0},
    },
    /* GPIOE */
    [4] = {
        [0] = {0, 0x030010A4, 8, 4, &globalDTB.pwm[2]},
        [1] = {0, 0x030010A8, 9, 4, &globalDTB.pwm[2]},
        [2] = {0, 0x030010AC, 10, 4, &globalDTB.pwm[2]},
        [3] = {3, 0x03001084},
        [4] = {3, 0x03001088},
        [5] = {3, 0x0300108C},
        [6] = {3, 0x03001090},
        [7] = {3, 0x03001094},
        [8] = {3, 0x03001098},
        [9] = {3, 0x0300109C},
        [10] = {3, 0x030010B0},
        [11] = {3, 0x030010B4},
        [12] = {3, 0x030010B8},
        [13] = {3, 0x030010BC},
        [14] = {3, 0x030010C0},
        [15] = {3, 0x030010C4},
        [16] = {3, 0x030010C8},
        [17] = {3, 0x030010CC},
        [18] = {3, 0x030010D0},
        [19] = {3, 0x030010D4},
        [20] = {3, 0x030010D8},
        [21] = {3, 0x030010DC},
        [22] = {3, 0x030010E0},
        [23] = {3, 0x030010E4},
        [24] = {3, 0x030011D0},
    },
};