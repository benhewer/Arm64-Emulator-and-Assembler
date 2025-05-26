#include "data_types.h"

typedef struct __attribute__((packed)){
    u8 rd       : 5;
    i32 operand : 18;
    u8 opi      : 3;
    u8 unused   : 3; 
    u8 opc      : 2;
    u8 sf       : 1;
} DP_Imm;

typedef struct __attribute__((packed)){
    u8 rd       : 5;
    u8 rn       : 5;
    i8 operand  : 6;
    u8 rm       : 5;
    u8 opr      : 4;
    u8 unused   : 3;
    u8 M        : 1;
    u8 opc      : 2;
    u8 sf       : 1;
} DP_Reg;

typedef struct __attribute__((packed)){
    u8 rt       : 5;
    u8 xn       : 5;
    i16 offset  : 12;
    u8 L        : 1;
    u8 unused   : 1;
    u8 U        : 1;
    u8 unused_  : 5;
    u8 sf       : 1;
    u8 unused2  : 1;
} Single_DT;

typedef struct __attribute__((packed)){
    u8 rt       : 5;
    i32 simm19  : 19;
    u8 unused   : 6;
    u8 sf       : 1;
    u8 un       : 1;
} Load_Lit;

typedef struct __attribute__((packed)){
    u8 unused   : 6;
    i32 operand : 26;
} Branch;