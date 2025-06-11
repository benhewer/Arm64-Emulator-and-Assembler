ldr w1, PIN2_OUTPUT
ldr w2, GPIO_FUNC_SELECT
str w1, [x2]

loop:
ldr w1, GPCLR_ADDR
ldr w2, PIN2_SELECT
str w2, [x1]

ldr w3, NO_ITERS
time:
add xzr, xzr, xzr
subs w3, w3, #1
b.ne time

ldr w1, GPSET_ADDR
ldr w2, PIN2_SELECT
str w2, [x1]

ldr w3, NO_ITERS
timeother:
add xzr, xzr, xzr
subs w3, w3, #1
b.ne timeother

b loop

GPIO_FUNC_SELECT:
.int 0x3f200000
GPSET_ADDR:
.int 0x3f20001c
GPCLR_ADDR:
.int 0x3f200028
PIN2_OUTPUT:
.int 0x40
PIN2_SELECT:
.int 0x4
NO_ITERS:
.int 3000000
