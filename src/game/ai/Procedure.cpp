// Functions of game/ai/Procedure in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "types/Procedure.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

// @f4 0x140f02c80  game/ai/Procedure.cpp:577
extern const int8_t ProcedureCount[]; // a per-kind table (52 entries)

// Reasoned: the table entry for a kind, or -1 out of range.
int32_t Procedure::GetProcedureCount(int32_t aetype)
{
    if ((uint32_t)aetype <= PACKAGE_PROCEDURE_CLEAR_POWER_ARMOR_EXIT)
        return ProcedureCount[aetype];
    return -1;
}
