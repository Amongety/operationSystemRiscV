#include "../include/kernelSpace/config.h"
#include "../include/kernelSpace/arch/riscV/kernel_init.h"

struct testPWM {
	struct Gpio gpio;
	uint32_t pin;
};

void main(struct DtbPlatform DTB) 
{
	globalDTB = DTB;
	
	uint64_t* root_page_table = (uint64_t*)alloc_pages(1);

	init_virtual_memory(root_page_table);

	if(pinmuxInitFixBootloader() == -1) PANIC("Error init PINMUX fix bootloader");
	
	init_uart(&globalDTB.uart[0], queryMode);
	if(!init_sdmmc(&globalDTB.sd)) PANIC("Error init SD-CARD");
	
	fsInitMinix3();

	console_printf(&globalDTB.uart[0], "Text %x %x\r\n", _text_start, _text_end);
	console_printf(&globalDTB.uart[0], "Rodata %x %x\r\n", _rodata_start, _rodata_end);
	console_printf(&globalDTB.uart[0], "Data %x %x\r\n", _data_start, _data_end);
	console_printf(&globalDTB.uart[0], "Bss %x %x\r\n", _bss_start, _bss_end);
	console_printf(&globalDTB.uart[0], "Stack %x %x\r\n", _stack - 128 * 1024, _stack);
	console_printf(&globalDTB.uart[0], "FreeRam %x %x\r\n", _free_ram_start, _free_ram_end);

	console_printf(&globalDTB.uart[0], "Hello debug SBI!\r\n");

	for(int i = 0; i < UART_MAX; ++i) console_printf(&globalDTB.uart[0], "UART%d. Addr: %x. Size: %x\r\n", i, globalDTB.uart[i].addr, globalDTB.uart[i].size);
	console_printf(&globalDTB.uart[0], "SD CARD. Addr: %x. Size: %x\r\n", globalDTB.sd.addr, globalDTB.sd.size);
	for(int i = 0; i < GPIO_MAX; ++i) console_printf(&globalDTB.uart[0], "GPIO%d. Addr: %x. Size: %x\r\n", i, globalDTB.gpio[i].addr, globalDTB.gpio[i].size);
	for(int i = 0; i < I2C_MAX; ++i) console_printf(&globalDTB.uart[0], "I2C%d. Addr: %x. Size: %x\r\n", i, globalDTB.i2c[i].addr, globalDTB.i2c[i].size);
	console_printf(&globalDTB.uart[0], "PINMUX. Addr: %x. Size: %x\r\n", globalDTB.pinmux.addr, globalDTB.pinmux.size);
	for(int i = 0; i < PWM_MAX; ++i) console_printf(&globalDTB.uart[0], "PWM%d. Addr: %x. Size: %x\r\n", i, globalDTB.pwm[i].addr, globalDTB.pwm[i].size);

	struct testPWM pwmgpio[] = {{globalDTB.gpio[1], 11},  {globalDTB.gpio[1], 12}, {globalDTB.gpio[1], 19}, {globalDTB.gpio[1], 13}, {globalDTB.gpio[1], 20}, {globalDTB.gpio[0], 16}, {globalDTB.gpio[0], 17}, {globalDTB.gpio[0], 18}, {globalDTB.gpio[0], 19}, {globalDTB.gpio[4], 0}, {globalDTB.gpio[4], 1}, {globalDTB.gpio[4], 2}, {globalDTB.gpio[1], 1}, {globalDTB.gpio[1], 2}}; 
	for(int i = 0; i < 14; ++i) {
		console_printf(&globalDTB.uart[0], "%d\r\n", i);
		if(i == 5 || i == 6) continue;
		if(init_pwm(&pwmgpio[i].gpio, pwmgpio[i].pin, CONTINUOUS) == -1) {
			console_printf(&globalDTB.uart[0], "Error init PWM\r\n");
			return;
		}
		setPwm(&pwmgpio[i].gpio, pwmgpio[i].pin, 100000 - 1);
		console_printf(&globalDTB.uart[0], "0 = %d\r\n", getPwm(&pwmgpio[i].gpio, pwmgpio[i].pin));
		for(int i = 0; i < 10000000; ++i) {};
		setPwm(&pwmgpio[i].gpio, pwmgpio[i].pin, 92668);
		console_printf(&globalDTB.uart[0], "7.33 = %d\r\n", getPwm(&pwmgpio[i].gpio, pwmgpio[i].pin));
		for(int i = 0; i < 10000000; ++i) {};
		setPwm(&pwmgpio[i].gpio, pwmgpio[i].pin, 74975);
		console_printf(&globalDTB.uart[0], "25.02 = %d\r\n", getPwm(&pwmgpio[i].gpio, pwmgpio[i].pin));
		for(int i = 0; i < 10000000; ++i) {};
		setPwm(&pwmgpio[i].gpio, pwmgpio[i].pin, 49951);
		console_printf(&globalDTB.uart[0], "50.05 = %d\r\n", getPwm(&pwmgpio[i].gpio, pwmgpio[i].pin));
		for(int i = 0; i < 10000000; ++i) {};
		setPwm(&pwmgpio[i].gpio, pwmgpio[i].pin, 25024);
		console_printf(&globalDTB.uart[0], "74.98 = %d\r\n", getPwm(&pwmgpio[i].gpio, pwmgpio[i].pin));
		for(int i = 0; i < 10000000; ++i) {};
		setPwm(&pwmgpio[i].gpio, pwmgpio[i].pin, 2248);
		console_printf(&globalDTB.uart[0], "97.75 = %d\r\n", getPwm(&pwmgpio[i].gpio, pwmgpio[i].pin));
		for(int i = 0; i < 10000000; ++i) {};
	}

	// create_process("/user.elf");
	// create_process("/user.elf");
	// sbi_set_timer(1);

	/*long fd = mkdirMinix3("/trt", 0755);
	long fd2 = openMinix3("/trt/testFile", 0755);
	console_printf(&globalDTB.uart[0], "Directory = %d\r\n", fd);
	console_printf(&globalDTB.uart[0], "File = %d\r\n", fd2);

	uint8_t bufTest[1035];

	console_printf(&globalDTB.uart[0], "Count write = %d\r\n", writeInodeMinix3(fd2, (uint8_t*)"XYZZY123", 8, 0));
	console_printf(&globalDTB.uart[0], "Count read = %d\r\n", readInodeMinix3(fd2, bufTest, 8, 0));

	for(int i = 0; i < 8; ++i) {
		if(bufTest[i] == '\n') console_printf(&globalDTB.uart[0], "\r");
		console_printf(&globalDTB.uart[0], "%c", bufTest[i]);
	}
	console_printf(&globalDTB.uart[0], "\r\n");

	unlinkMinix3("/trt/testFile");
	rmdirMinix3("/trt");*/

	console_printf(&globalDTB.uart[0], "\r\nDONE INIT KERNEL\r\n");

	while(1) {
		asm("wfi");
	}
}

/*
PERSONS REPRESENTED
Escalus, Prince of Verona.
Paris, a young Nobleman, kinsman to the Prince.
Montague,}Heads of two Houses at variance with each other.
Capulet, }
An Old Man, Uncle to Capulet.
Romeo, Son to Montague.
Mercutio, Kinsman to the Prince, and Friend to Romeo.
Benvolio, Nephew to Montague, and Friend to Romeo.
Tybalt, Nephew to Lady Capulet.
Friar Lawrence, a Franciscan.
Friar John, of the same Order.
Balthasar, Servant to Romeo.
Sampson, Servant to Capulet.
Gregory, Servant to Capulet.
Peter, Servant to Juliet's Nurse.
Abraham, Servant to Montague.
An Apothecary.
Three Musicians.
Chorus.
Page to Paris; another Page.
An Officer.
Lady Montague, Wife to Montague.
Lady Capulet, Wife to Capulet.
Juliet, Daughter to Capulet.
Nurse to Juliet.
Citizens of Verona; several Men and Women, relations to both
houses; Maskers, Guards, Watchmen, and Attendants.
SCENE. — During the greater part of the Play in Verona; once, in the Fifth Act, at Mantua.
THE PROLOGUE

*/