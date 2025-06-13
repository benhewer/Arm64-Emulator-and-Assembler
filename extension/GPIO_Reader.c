#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "../include/defs.h"
#include "GPIO_Reader.h"

enum fsel_type {
    INPUT,
    OUTPUT,
};

static void set_IO(int pin_number, enum fsel_type func ) {
    u64 gpio_fsel_addr = PIN_FSEL_ADDR(pin_number);

    switch (func) {
        case INPUT:            
            break;
        case OUTPUT:
            break;
    }
}

