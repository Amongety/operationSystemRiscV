#include "../../include/kernelSpace/drivers/uart/uart.h"

int init_uart(struct Uart *uartInfo, enum UARTmode mode) {
	volatile struct UartReg *UARTinit = (struct UartReg*)uartInfo->addr;

	if(uartPinmuxInit(uartInfo->addr) == -1) return -1;
	
	switch(mode) {
		case queryMode: {
			UARTinit->LCR |= 0x80;
		    	
			uint32_t system_clock = 25000000;
			uint32_t baudrate = 115200;
   			uint16_t divisor = (system_clock + 8 * baudrate) / (16 * baudrate);
			
			UARTinit->RBR_THR_DLL = divisor & 0xFF;
			UARTinit->IER_DLH = (divisor >> 8) & 0xFF;
			UARTinit->LCR &= (~0x80);
			UARTinit->LCR = 0x3;
			UARTinit->FCR_IIR = 0x7;
			
			break;
		}

		case interruptMode: {
			UARTinit->LCR |= 0x80;
			uint16_t divisor = 592;
			UARTinit->RBR_THR_DLL = divisor & 0xFF;
			UARTinit->IER_DLH = divisor >> 8;
			UARTinit->LCR &= (~0x80);
			UARTinit->LCR = 0x3;
			UARTinit->FCR_IIR = 0xc0;
			UARTinit->IER_DLH |= 0x3;
			break;
		}
		
		case DMAMode: {
			UARTinit->LCR |= 0x80;
			uint16_t divisor = 592;
			UARTinit->RBR_THR_DLL = divisor & 0xFF;
			UARTinit->IER_DLH = divisor >> 8;
			UARTinit->LCR &= (~0x80);
			UARTinit->FCR_IIR = 0xC0;
			break;
		}
	};

	return 0;
}

void writeUart(struct Uart *uartInfo, uint8_t symbol) {
	volatile struct UartReg *uart = (struct UartReg*)uartInfo->addr;

	while((((uart->LCR >> 7) & 0x1) != 0) && (!((uart->USR >> 1) & 0x1))) {}

	uart->RBR_THR_DLL = symbol;
	
	while(!((uart->USR >> 2) & 0x1)) {}
}

uint8_t readUart(struct Uart *uartInfo) {
	volatile struct UartReg *uart = (struct UartReg*)uartInfo->addr;
	
	while(!((uart->USR >> 3) & 0x1)) {}

	return uart->RBR_THR_DLL;
}
