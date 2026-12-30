#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSSaveLoadFormInfo.h"

class BGSUnloadedFormBuffer;
class BGSUnloadedFormBuffer {
public:
    void Initialize(::BGSSaveFormBuffer * apSaveGameBuffer);
    void Initialize(char *, unsigned int, ::ENUM_FORM_ID, unsigned char);
};

// src: PC_PDB_2019 0x140d0acf0
void BGSUnloadedFormBuffer::Initialize(::BGSSaveFormBuffer * apSaveGameBuffer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    uint8_t BVar1;
    struct { char *v; } w_v2;
    uint32_t EVar3;

    w_v2.v = *(char **)(a1 + 8);
    BVar1 = a1[0x20];
    EVar3 = ((uint32_t)(((::BGSSaveLoadFormInfo *)((uint8_t *)(a1 + 0x1f)))->GetFormType()));
    ((::BGSUnloadedFormBuffer *)(self))->Initialize(w_v2.v, *(uint32_t *)(a1 + 0x14), (::ENUM_FORM_ID)(EVar3), (uint8_t)BVar1);
    return;
}
