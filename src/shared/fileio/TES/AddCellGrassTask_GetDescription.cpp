#include "f4_common.h"
#include "types/TESObjectCELL.h"

class AddCellGrassTask;
int BSsprintf(char *, unsigned __int64, char const *, ...);
class AddCellGrassTask {
public:
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
};

// src: PC_PDB_2019 0x1400f45c0
bool AddCellGrassTask::GetDescription(char * apDescription, unsigned int aiSize) const
{
    uint8_t *self = (uint8_t *)this;
    int v1;
    uint32_t v2;

    if (self[0x70] != (uint8_t)0x0) {
        ::BSsprintf(apDescription, aiSize, (char const *)("AddCellGrass (CANCELED) [%i, %i]"), (uint64_t)*(uint32_t *)(self + 0x68), *(uint32_t *)(self + 0x6c));
        return false;
    }
    v1 = ((::TESObjectCELL *)(*(uint8_t **)(self + 0x60)))->GetDataY();
    v2 = ((::TESObjectCELL *)(*(uint8_t **)(self + 0x60)))->GetDataX();
    ::BSsprintf(apDescription, aiSize, (char const *)("AddCellGrass (%i, %i) [%i, %i]"), (uint64_t)v2, v1, *(uint32_t *)(self + 0x68), *(uint32_t *)(self + 0x6c));
    return false;
}
