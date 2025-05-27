#include <stdio.h>
#include "../instruction_groups.h"
#include "../defs.h"
#include "../utilities.h"


void decode_branch(Program_State* prg, Branch branch)
{

    u32 operand = branch.operand;
    switch(branch.flag){

    // unconditional
    case 0b00:
        i64 offset = (i64)(operand * 4);
        prg->program_counter += offset;

    break;

    // register
    case 0b11:
        u8 xn = extract_bits(operand, 5, 9);
        Register *n = &prg->registers[xn];

        if(xn != 0b11111) {
            prg->program_counter = read_reg(n, 1);
        }
        break;

    // conditional
    case 0b01:
        u32 simm19 = extract_bits(operand,5,23);
        u8 cond = extract_bits(operand,0,3);

        i64 offset = (i64) simm19 * 4;
        cond_branch(cond, offset, prg);
        break;

    default:
        //error
        break;
            
    }
}

void cond_branch(u8 cond, i64 offset, Program_State* prg){
    
    u8 z = prg->pstate.zero_cond; 
    u8 n = prg->pstate.neg_cond;
    u8 v = prg->pstate.overflow_cond;
    int pc =  prg->program_counter;

    switch(offset)
    {
        //EQ
        case 0b0000:
        if(z== 1){
            pc += offset;
        }
        break;

        //NE
        case 0b0001:
        if(z == 0){
            pc += offset;
        }
        break;

        //GE
        case 0b1010:
        if(n == v)
        {  pc += offset;}
        break;

        //LT
        case 0b1011:
        if(n != v)
        {  pc += offset;}
        break;

        //GT
        case 0b1100:
        if(z==0 & n == v)
        {  pc += offset;}
        break;

        //LE
        case 0b1101:
        if(!(z==0 & n == v))
        {
            pc += offset;
        }
        break;

        //AL
        case 0b1110:
        pc += offset;
        break;

        default:
        //error
        break;

    }
    
}