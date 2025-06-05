#include <stdio.h>
#include "map.h"
#include "defs.h"
#include "mnemonics.h"
#include "map.h"
#include "linked_list.h"

typedef u32 (*ParseFunc)(Node*, Strmap*, int);
ParseFunc *build_parse_map();
