#include <stdio.h>
#include "map.h"
#include "mnemonics.h"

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
