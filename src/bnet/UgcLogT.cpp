// Functions of bnet/UgcLogT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14262d080
extern char str_UGC;

class BGSProcedureRangeExecState
{
public:
    const void* bnet_UgcLogT_GetName() const;
};

const void* BGSProcedureRangeExecState::bnet_UgcLogT_GetName() const
{
    return &str_UGC;
}
