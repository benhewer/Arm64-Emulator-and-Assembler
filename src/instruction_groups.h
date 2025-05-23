#include "data_types.h"

struct dp_imm {
    u8 sf       : 1;
    u8 opc      : 2;
    u8 opi      : 3;
    i32 operand : 18;
    u8 rd       : 5;
}

struct dp_reg {
    u8 sf       : 1;
    u8 opc      : 2;
    u8 M        : 1;
    u8 opr      : 4;
    u8 rm       : 5;
    i8 operand  : 6;
    u8 rn       : 5;
    u8 rd       : 5;
}

struct single_dt {
    u8 sf       : 1;
    u8 U        : 1;
    u8 L        : 1;
    i16 offset  : 12;
    u8 xn       : 5;
    u8 rt       : 5;
}

struct load_lit {
    u8 sf       : 1;
    i32 simm19  : 19;
    u8 rt       : 5;
}

struct branch {
    i32 operand : 26;
}