#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <assert.h>
#include "../include/defs.h"
#include "GPIO_Reader.h"

volatile u32 *gpio;

enum fsel_type {
    INPUT,
    OUTPUT,
};

static void set_IO(int pin_number, enum fsel_type func ) {
    // pre: pin_number is 0-40 inclusive
    assert(pin_number >= 0 && pin_number <= 40);
    // get the fsel register
    int fsel_reg = gpio[PIN_FSEL_REG(pin_number)];
    // get the position of the fsel in the register
    int fsel_pos = PIN_FSEL_SHIFT(pin_number);
    // clear the original value and set 
    fsel_reg &= FSEL_CLEAR(fsel_pos);
    fsel_reg |= FSEL_SET(func, fsel_pos);
}

static int gpio_read_level(int pin_number) {
    assert(pin_number >= 0 && pin_number <= 40);
    // check if the pin number falls in GPLEV1
    int is_gplev1 = pin_number >= 32 ? 1 : 0;
    // select the bit corresponding to pin_number
    return ((gpio[GPLEV_OFFSET + is_gplev1] & (1 << (pin_number % 32))) == 0 ? 0 : 1);
}

int main( void ) {
    // open the gpio memory in read-write mode
    int gpio_mem = open("/dev/gpiomem", O_RDWR);

    gpio = (u32*)mmap(
        NULL,
        BLOCK_SIZE,
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        gpio_mem,
        0
    );

    if (gpio == MAP_FAILED) {
        puts("map failure");
        return -1;
    }

    set_IO(SMOKE_PIN_NO, OUTPUT);

    close(gpio_mem);
    return 0;
}

