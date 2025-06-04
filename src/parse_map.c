#include <stdio.h>
#include "parse_map.h"
#include "map.h"
#include "mnemonics.h"
#include "parse.h"
#include "parse/branch.h"
#include "parse/dp_reg.h"
#include "parse/load_lit.h"

typedef u32 (*ParseFunc)(Node*, Strmap*, int);

ParseFunc *build_parse_map() {
    u32 (**parse_map)(Node*, Strmap*, int) = (ParseFunc *) malloc(sizeof(ParseFunc) * NO_OPCODES);

    parse_map[ADD] = &parse_dp;
    parse_map[AND] = &parse_dp_reg;
    parse_map[B] = &parse_branch;

    return parse_map;
}
