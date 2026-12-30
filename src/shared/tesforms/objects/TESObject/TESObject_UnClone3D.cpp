#include "f4_common.h"

class TESObject;
class TESObjectREFR;
namespace BSModelDB {
class HandleListHead;
}
namespace BSModelDB {
class HandleListHead {
public:
    void Clear();
};
}
class TESObject {
public:
    virtual void UnClone3D(::TESObjectREFR * apRequester);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1403235d0
void TESObject::UnClone3D(::TESObjectREFR * apRequester)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apRequester;
    MemoryContextScope ctx0(100);
    if ((a1 != (uint8_t *)0x0) && (*(uint8_t **)(a1 + 0xf0) != (uint8_t *)0x0)) {
        ((::BSModelDB::HandleListHead *)(*(uint8_t **)(a1 + 0xf0)))->Clear();
    }
    return;
}
