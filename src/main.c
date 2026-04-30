/************* t.c file of C2.5 **************/
int v[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};  // data array
int sum;

#include <stdint.h>
#include <string.h>  // contains strlen(), strcmp(), etc.

#include "uart.h"  // UART driver code file

int cs122a_main() {
  int i;
  int divisor;
  int baudrate;
  int lcr;
  UART* up;

  uart_init();  // initialize UARTs
  up = &uart[0];  // use UART0 for output

  for (i = 0; i < 4; i++) {
    divisor = *(volatile uint32_t*)(uart[i].base + UARTIBRD);
    lcr = *(volatile uint32_t*)(uart[i].base + UARTLCR);

    baudrate = 7380000 / (16 * divisor);

    uprintf(up, "UART[%d] Baudrate: %d\n", i, baudrate);
    uprintf(up, "UART[%d] Line Control Register: 0x%x\n", i, lcr);
  }

  while (1);

  return 0;
}