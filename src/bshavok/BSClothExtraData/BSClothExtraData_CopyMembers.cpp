#include "f4_common.h"
#include "types/NiCloningProcess.h"
#include "NiExtraData.h"

class BSClothExtraData;
class BSClothExtraData {
public:
    void CopyMembers(::BSClothExtraData * apDest, ::NiCloningProcess & arCloning);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSTSetBase_CopyTo_hkRefPtr(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_hkRefPtr(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141da6390
void BSClothExtraData::CopyMembers(::BSClothExtraData * apDest, ::NiCloningProcess & arCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apDest;
    uint8_t * a2 = (uint8_t *)&arCloning;
    MemoryContextScope ctx0(0x32);
    ((::NiExtraData *)(self))->CopyMembers((::NiExtraData *)(a1), *(::NiCloningProcess *)(a2));
    BSTArray_CopyTo_hkRefPtr ((uint8_t *)(self + 0x18), (uint8_t *)(a1 + 0x18));
    BSTSetBase_CopyTo_hkRefPtr ((uint8_t *)(self + 0x30), (uint8_t *)(a1 + 0x30));
    return;
}
