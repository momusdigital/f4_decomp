// Functions of bnet/EventLogType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>

// @f4 0x142607960
extern const char str_empty[];
extern const char str_dev[];

const char* bnet_EventLogType_EnvironmentEnumToString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return str_dev;
    case 1:
        return "live";
    default:
        return str_empty;
    }
}
