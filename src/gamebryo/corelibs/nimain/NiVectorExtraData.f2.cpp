// Functions of gamebryo/corelibs/nimain/NiVectorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141bd8060  gamebryo/corelibs/nimain/NiVectorExtraData.cpp:109
struct TargetStruct
{
    uint8_t unk00[0x18];
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
};

extern "C" bool NiVectorExtraData_IsEqual(const TargetStruct* self, const TargetStruct* pObject)
{
    if (pObject != nullptr &&
        self->field_18 == pObject->field_18 &&
        self->field_1c == pObject->field_1c &&
        self->field_20 == pObject->field_20 &&
        self->field_24 == pObject->field_24)
    {
        return true;
    }
    return false;
}
