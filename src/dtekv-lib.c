/*
 * dtekv-lib.c
 *
 * Course-provided printing functionality from time4riscv.
 * Adapted for performance analysis by Filip Rönström and Edward Åsbrink.
 * See COPYING for license information.
 */

#include "dtekv-lib.h"
#include <stddef.h>

#define JTAG_UART ((volatile unsigned int*) 0x04000040)
#define JTAG_CTRL ((volatile unsigned int*) 0x04000044)

void printc(char s)
{
    while (((*JTAG_CTRL)&0xffff0000) == 0);
    *JTAG_UART = s;
}

void print(char *s)
{  
  while (*s != '\0') {    
      printc(*s);
      s++;
  }
}

void print_dec(unsigned int x)
{
  unsigned divident = 1000000000;
  char first = 0;
  do {
    int dv = x / divident;
    if (dv != 0) first = 1;
    if (first != 0)
      printc(48+dv);
    x -= dv*divident;
    divident /= 10;
  } while (divident != 0);
    if (first == 0)
	printc(48);
}

/* Print a 64-bit unsigned integer in decimal format. */
void print_dec64(uint64_t x)
{
    char digits[20];
    int count = 0;

    do {
        digits[count++] = '0' + (x % 10);
        x /= 10;
    } while (x != 0);

    while (count > 0) {
        printc(digits[--count]);
    }
}

void print_hex32 ( unsigned int x)
{
  printc('0');
  printc('x');
  for (int i = 7; i >= 0; i--) {
    char hd = (char) ((x >> (i*4)) & 0xf);
    if (hd < 10)
      hd += '0';
    else
      hd += ('A' - 10);
    printc(hd);
  }   
}

/* Memory initialization for bare-metal execution. */
void *memset(void *ptr, int value, size_t count)
{
    volatile unsigned char *p = ptr;

    while (count > 0) {
        *p++ = (unsigned char)value;
        count--;
    }

    return ptr;
}
