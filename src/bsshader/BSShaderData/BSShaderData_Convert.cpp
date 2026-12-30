#include "f4_common.h"

class BSShaderData;
class NiAVObject;
class BSShaderData {
public:
    void Convert(::NiAVObject * apTarget, unsigned int auiProperties);
    void AddShaderProperty(::NiAVObject *, bool);
    void AddAlphaProperty(::NiAVObject *);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427bd950
void BSShaderData::Convert(::NiAVObject * apTarget, unsigned int auiProperties)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apTarget;
    MemoryContextScope ctx0(0x1c);
    if ((auiProperties & 1) != 0) {
        ((::BSShaderData *)(self))->AddShaderProperty((::NiAVObject *)(a1), false);
    }
    if ((auiProperties & 4) != 0) {
        ((::BSShaderData *)(self))->AddAlphaProperty((::NiAVObject *)(a1));
    }
    return;
}
