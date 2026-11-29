#include "../../../include/kernelSpace/drivers/pinmux/pinmux.h"

static const uint64_t gpioPinmux[5][32][2];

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

int uartPinmuxInit(uint64_t addr) {
    switch(addr) {
        case 0x04140000:
            pinmuxSet(0x03001040, 0); // A16 TX
            pinmuxSet(0x03001044, 0); // A17 RX
            break;

        case 0x04150000:
            pinmuxSet(0x03001064, 6); // A19 TX
            pinmuxSet(0x03001068, 6); // A18 RX
            break;
        
        case 0x04160000:
            pinmuxSet(0x03001144, 6); // B15 TX
            pinmuxSet(0x03001148, 6); // B16 RX
            break;
        
        case 0x04170000:
            pinmuxSet(0x030010F0, 7); // B1 TX
            pinmuxSet(0x030010F4, 7); // B2 RX
            break;

        default:
            return -1;
    }

    return 0;
}

int sdmmcPinmuxInit(uint64_t addr) {
    switch(addr) {
        case 0x04310000:
            pinmuxSet(0x0300101C, 0); // CLK
            pinmuxSet(0x03001020, 0); // CMD
            pinmuxSet(0x03001024, 0); // D0
            pinmuxSet(0x03001028, 0); // D1
            pinmuxSet(0x0300102C, 0); // D2
            pinmuxSet(0x03001030, 0); // D3
            pinmuxSet(0x03001034, 0); // CD
            break;

        case 0x04320000:
            pinmuxSet(0x03001194, 1); // CLK
            pinmuxSet(0x03001198, 1); // CMD
            pinmuxSet(0x0300119C, 1); // D0
            pinmuxSet(0x030011A0, 1); // D1
            pinmuxSet(0x030011A4, 7); // D2
            pinmuxSet(0x030011A8, 7); // D3
            break;
        
        default:
            return false;
    }
}

int gpioPinmuxInit(uint64_t addr, uint32_t pin) {
    switch(addr) {
        case 0x03020000:
            if(pinmuxSet(gpioPinmux[0][pin][0], gpioPinmux[0][pin][1]) == -1) return -1;
            break;
        
        case 0x03021000: 
            if(pinmuxSet(gpioPinmux[1][pin][0], gpioPinmux[1][pin][1]) == -1) return -1;
            break;
        
        case 0x03022000:
            if(pinmuxSet(gpioPinmux[2][pin][0], gpioPinmux[3][pin][1]) == -1) return -1;
            break;
        
        case 0x03023000:
            if(pinmuxSet(gpioPinmux[3][pin][0], gpioPinmux[3][pin][1]) == -1) return -1;
            break;
        
        case 0x05021000:
            if(pinmuxSet(gpioPinmux[4][pin][0], gpioPinmux[4][pin][1]) == -1) return -1;
            break;

        default: 
            return -1;
    }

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

int pwmPinmuxInit(uint64_t addr, uint32_t channel, uint32_t pin) {

}

static const uint64_t gpioPinmux[5][32][2] = {
    /* GPIOA */
    [0] = {
        [0] = {0x03001000, 3},
        [1] = {0x03001004, 3},
        [2] = {0x03001008, 3},
        [3] = {0x0300100C, 3},
        [4] = {0x03001010, 3},
        [5] = {0x03001014, 3},
        [6] = {0x03001018, 3},
        [7] = {0x0300101C, 3},
        [8] = {0x03001020, 3},
        [9] = {0x03001024, 3},
        [10] = {0x03001028, 3},
        [11] = {0x0300102C, 3},
        [12] = {0x03001030, 3},
        [13] = {0x03001034, 3},
        [14] = {0x03001038, 3},
        [15] = {0x0300103C, 3},
        [16] = {0x03001040, 3},
        [17] = {0x03001044, 3},
        [18] = {0x03001068, 3},
        [19] = {0x03001064, 3},
        [20] = {0x0300106C, 3},
        [21] = {0x03001048, 3},
        [22] = {0x03001050, 3},
        [23] = {0x0300105C, 3},
        [24] = {0x03001060, 3},
        [25] = {0x03001054, 3},
        [26] = {0x0300104C, 3},
        [27] = {0x03001058, 3},
        [28] = {0x03001070, 3},
        [29] = {0x03001074, 3},
        [30] = {0x03001078, 3},
    },
    /* GPIOB */
    [1] = {
        [0] = {0x030010EC, 3},
        [1] = {0x030010F0, 3},
        [2] = {0x030010F4, 3},
        [3] = {0x030010F8, 3},
        [4] = {0x030010FC, 3},
        [5] = {0x03001100, 3},
        [6] = {0x03001108, 3},
        [7] = {0x03001118, 3},
        [8] = {0x03001114, 3},
        [9] = {0x03001120, 3},
        [10] = {0x0300111C, 3},
        [11] = {0x03001134, 3},
        [12] = {0x03001138, 3},
        [13] = {0x0300113C, 3},
        [14] = {0x03001140, 3},
        [15] = {0x03001144, 3},
        [16] = {0x03001148, 3},
        [17] = {0x0300114C, 3},
        [18] = {0x03001150, 3},
        [19] = {0x03001154, 3},
        [20] = {0x03001158, 3},
        [21] = {0x0300115C, 3},
        [22] = {0x03001160, 3},
        [23] = {0x030011CC, 3},
        [24] = {0x03001128, 3},
        [25] = {0x03001124, 3},
        [26] = {0x03001130, 3},
        [27] = {0x0300112C, 3},
    },
    /* GPIOC */
    [2] = {
        [0] = {0x03001164, 3},
        [1] = {0x03001168, 3},
        [2] = {0x0300116C, 3},
        [3] = {0x03001170, 3},
        [4] = {0x03001174, 3},
        [5] = {0x03001178, 3},
        [6] = {0x0300117C, 3},
        [7] = {0x03001180, 3},
        [8] = {0x03001184, 3},
        [9] = {0x03001188, 3},
        [10] = {0x0300118C, 3},
        [11] = {0x03001190, 3},
        [12] = {0x030011B4, 3},
        [13] = {0x030011B8, 3},
        [14] = {0x030011AC, 3},
        [15] = {0x030011B0, 3},
        [16] = {0x030011A4, 3},
        [17] = {0x030011A8, 3},
        [18] = {0x03001194, 3},
        [19] = {0x03001198, 3},
        [20] = {0x0300119C, 3},
        [21] = {0x030011A0, 3},
        [22] = {0x030011C0, 3},
        [23] = {0x030011BC, 3},
        [24] = {0x030011C8, 3},
        [25] = {0x030011C4, 3},
    },
    /* GPIOD */
    [3] = {
        {0, 0},
    },
    /* GPIOE */
    [4] = {
        [0] = {0x030010A4, 0},
        [1] = {0x030010A8, 0},
        [2] = {0x030010AC, 0},
        [3] = {0x03001084, 3},
        [4] = {0x03001088, 3},
        [5] = {0x0300108C, 3},
        [6] = {0x03001090, 3},
        [7] = {0x03001094, 3},
        [8] = {0x03001098, 3},
        [9] = {0x0300109C, 3},
        [10] = {0x030010B0, 3},
        [11] = {0x030010B4, 3},
        [12] = {0x030010B8, 3},
        [13] = {0x030010BC, 3},
        [14] = {0x030010C0, 3},
        [15] = {0x030010C4, 3},
        [16] = {0x030010C8, 3},
        [17] = {0x030010CC, 3},
        [18] = {0x030010D0, 3},
        [19] = {0x030010D4, 3},
        [20] = {0x030010D8, 3},
        [21] = {0x030010DC, 3},
        [22] = {0x030010E0, 3},
        [23] = {0x030010E4, 3},
        [24] = {0x030011D0, 3},
    },
};