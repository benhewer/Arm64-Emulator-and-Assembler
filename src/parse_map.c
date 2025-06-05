#include <stdio.h>
#include "parse_map.h"
#include "map.h"
#include "mnemonics.h"
#include "parse.h"
#include "parse/branch.h"
#include "parse/dp_reg.h"
#include "parse/dp_imm.h"
#include "parse/load_lit.h"

typedef u32 (*ParseFunc)(Node*, Strmap*, int);

ParseFunc *build_parse_map() {
    u32 (**parse_map)(Node*, Strmap*, int) = (ParseFunc *) malloc(sizeof(ParseFunc) * NO_OPCODES);

    parse_map[ADD] = &parse_dp;
    parse_map[ADDS] = &parse_dp;
    parse_map[SUB] = &parse_dp;
    parse_map[SUBS] = &parse_dp;
    parse_map[MOVN] = &parse_dp_imm;
    parse_map[MOVZ] = &parse_dp_imm;
    parse_map[MOVK] = &parse_dp_imm;

    parse_map[AND] = &parse_dp_reg;
    parse_map[BIC] = &parse_dp_reg;
    parse_map[ORR] = &parse_dp_reg;
    parse_map[ORN] = &parse_dp_reg;
    parse_map[EOR] = &parse_dp_reg;
    parse_map[EON] = &parse_dp_reg;
    parse_map[ANDS] = &parse_dp_reg;
    parse_map[BICS] = &parse_dp_reg;

    parse_map[MADD] = &parse_dp_reg;
    parse_map[MSUB] = &parse_dp_reg;

    parse_map[LSL] = &parse_dp_reg;
    parse_map[LSR] = &parse_dp_reg;
    parse_map[ASR] = &parse_dp_reg;
    parse_map[ROR] = &parse_dp_reg;

    // TODO parse_sdt_ll to differentiate between ldr and str
    parse_map[LDR] = &parse_sdt_ll;
    parse_map[STR] = &parse_sdt_ll;

    parse_map[B] = &parse_branch;
    parse_map[BR] = &parse_branch;
    parse_map[BEQ] = &parse_branch;
    parse_map[BNE] = &parse_branch;
    parse_map[BGE] = &parse_branch;
    parse_map[BLT] = &parse_branch;
    parse_map[BGT] = &parse_branch;
    parse_map[BLE] = &parse_branch;
    parse_map[BAL] = &parse_branch;

    // aliases
    parse_map[CMP] = parse_map[SUBS];
    parse_map[CMN] = parse_map[ADDS];
    parse_map[NEG] = parse_map[SUB];
    parse_map[NEGS] = parse_map[SUBS];
    parse_map[TST] = parse_map[ANDS];
    parse_map[MVN] = parse_map[ORN];
    parse_map[MOV] = parse_map[ORR];
    parse_map[MUL] = parse_map[MADD];
    parse_map[MNEG] = parse_map[MSUB];

    return parse_map;
}
