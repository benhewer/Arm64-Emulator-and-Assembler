#include "../instruction_groups.h"

typedef struct {
    u8 sh     : 1;
    u16 imm12 : 12;
    u16 rn    : 5;
} Arithmetic_Op;

typedef struct {
    u8 bw     : 2;
    u16 imm16 : 16;
} Wide_Move_Op;

void exe_dp_imm_instr(DP_Imm instr, Program_State *prg) {
    // TODO: if rn is 11111 it is zero reg
    switch (instr.opi) {
        // arithmetic operation
        0b010:
            Arithmetic_Op arithmetic_op = get_arithmetic_op(instr.operand);
            exe_arithmetic_instr(instr, arithmetic_op, prg);
            break;
        // wide move
        0b101:
            Wide_Move_Op wide_move_op = get_wide_move_op(instr.operand)
            exe_wide_move_instr(instr, wide_move_op, prg);
            break;
        default:
            // invalid instruction
            // TODO: throw error
            break;
    }

    Arithmetic_Op get_arithmetic_op(i32 operand) {
        Arithmetic_Op arithmetic_op;
        // operand is 18 bits long
        // sh is bit 17
        arithmetic_op.sh = operand >> 17;
        // imm12 is bits 16-5
        arithmetic_op.imm12 = (operand << 1) >> 6;
        // rn is bits 4-0
        arithmetic_op.rn = operand & 0b11111;
        return arithmetic_op;
    }

    Wide_Move_Op get_wide_move_op(i32 operand) {
        Wide_Move_Op wide_move_op;
        // operand is 18 bits long
        // hw is bits 17-16
        wide_move_op.hw = operand >> 16;
        // imm16 is bits 15-0
        wide_move_op.imm16 = operand & 0xFFFF;
        return wide_move_op;
    }

    void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg) {
        Register* rdest = prg->registers[instr.rd];
        Register rsrc = prg->registers[instr.rn];
    
        u36 operand = op.imm12;
        if (op.sh == 1) {
            operand <<= 12;
        }
        int bit_width = instr.sf == 0 ? 32 : 64
    
        switch (instr.opc) {
            // add
            case 0b00:
                add(rd, rn, operand, bit_width, set_flags=false);
                break;
            // adds (add and set flags)
            case 0b01:
                add(rd, rn, operand, bit_width, set_flags=true)
                break;
            // sub
            case 0b10:
                add(rd, rn, -operand, bit_width, set_flags=false)
                break;
            // subs (sub and set flags)
            case 0b11:
                add(rd, rn, -operand, bit_width, set_flags=true)
                break;
        }
    
        void add(Register* rdest, Register* rsrc, int operand, int bit_width, bool set_flags, Program_State* prg) {
            int res_sign;
            bool carry_cond;
            bool signed_OF_UF;

            if (bit_width == 32) {
                rdest->w = rsrc.w + operand;
                res_sign = sign(rdest->w);
                // if adding, and output < input1
                carry = (operand > 0 && rdest->w < rsrc.w) 
                // or if subbing, and output > input1
                        || (operand < 0 && rdest->w > rsrc.w);
                signed_OF_UF = (rsrc->w > 0 && operand > 0 && rdest->w < 0)
                            || (rsrc->w < 0 && operand < 0 && rdest->w > 0)
            } else if (bit_width == 64) {
                rdest->x = rsrc.x + operand;
                res_sign = sign(rdest->x);
                // if adding, and output < input1
                carry = (operand >= 0 && rdest->x < rsrc.x) 
                // or if subbing, and output > input1
                        || (operand < 0 && rdest->x > rsrc.x);
                signed_OF_UF = (rsrc->x > 0 && operand > 0 && rdest->x < 0)
                        || (rsrc->x < 0 && operand < 0 && rdest->x > 0)
            } else {
                // TODO: throw error
            }

            if (set_flags) {
                PSTATE_Reg* pstate = prg->pstate;

                pstate.neg_cond = res_sign;
                pstate.zero_cond = rdest.x == 0;
                pstate.carry_cond = carry_cond;
                pstate.overflow_cond = signed_OF_UF;
            }
        }
    }
    
    void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg) {
        Register* rdest = prg->registers[instr.rd];
        i64 operand = op.imm16 << (op.hw * 16)
        u64 mask = ~(0xFFFF << (hw * 16))
        int bit_width = instr->sf == 0 ? 32 : 64
    
        switch (instr.opc) {
            case 0b00:
                mov(rdest, ~operand, bit_width);
                break;
            case 0b10:
                mov(rdest, operand, bit_width);
                break;
            case 0b11:
                mov(rdest, (rdest.x & mask) | operand, bit_width);
                break;
            default:
                // invalid instruction
                // TODO: throw error
                break;
        }
    
        void mov(Register* rdest, i64 operand, int bit_width) {
            rdest.x = operand;
            if (bit_width == 32) {
                // set upper 32 bits to 0
                rdest.x &= 0x0000FFFF;
            }
        }
    }
}