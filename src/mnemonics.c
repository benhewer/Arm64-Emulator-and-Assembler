#include <stdlib.h>
#include "mnemonics.h"
#include "parse.h"
#include "parse/branch.h"
#include "parse/dp_reg.h"
#include "parse/dp_imm.h"


ParseFunc *build_parse_map(void) {
    ParseFunc *parse_map = malloc(sizeof(ParseFunc) * NO_OPCODES);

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

Strmap *build_instruction_tree(void) {
    Strmap *tree = make_empty_strmap();
    
    tree = strmap_add(tree, "adds", ADDS);
    tree = strmap_add(tree, "sub", SUB);
    tree = strmap_add(tree, "add", ADD);
    tree = strmap_add(tree, "subs", SUBS);
    tree = strmap_add(tree, "cmp", CMP);
    tree = strmap_add(tree, "cmn", CMN);
    tree = strmap_add(tree, "neg", NEG);
    tree = strmap_add(tree, "negs", NEGS);
    tree = strmap_add(tree, "and", AND);
    tree = strmap_add(tree, "ands", ANDS);
    tree = strmap_add(tree, "bic", BIC);
    tree = strmap_add(tree, "bics", BICS);
    tree = strmap_add(tree, "eor", EOR);
    tree = strmap_add(tree, "orr", ORR);
    tree = strmap_add(tree, "eon", EON);
    tree = strmap_add(tree, "orn", ORN);
    tree = strmap_add(tree, "tst", TST);
    tree = strmap_add(tree, "movk", MOVK);
    tree = strmap_add(tree, "movn", MOVN);
    tree = strmap_add(tree, "movz", MOVZ);
    tree = strmap_add(tree, "mov", MOV);
    tree = strmap_add(tree, "mvn", MVN);
    tree = strmap_add(tree, "madd", MADD);
    tree = strmap_add(tree, "msub", MSUB);
    tree = strmap_add(tree, "mul", MUL);
    tree = strmap_add(tree, "mneg", MNEG);
    tree = strmap_add(tree, "b", B);
    tree = strmap_add(tree, "br", BR);
    tree = strmap_add(tree, "str", STR);
    tree = strmap_add(tree, "ldr", LDR);
    tree = strmap_add(tree, "lsr", LSR);
    tree = strmap_add(tree, "asr", ASR);
    tree = strmap_add(tree, "ror", ROR);
    tree = strmap_add(tree, "lsl", LSL);
    tree = strmap_add(tree, "b.eq", BEQ);
    tree = strmap_add(tree, "b.ne", BNE);
    tree = strmap_add(tree, "b.ge", BGE);
    tree = strmap_add(tree, "b.lt", BLT);
    tree = strmap_add(tree, "b.gt", BGT);
    tree = strmap_add(tree, "b.le", BLE);
    tree = strmap_add(tree, "b.al", BAL);
    
    return tree;
}
