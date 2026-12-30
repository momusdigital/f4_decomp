// Functions of Scaleform/gfx/GFx_CharacterDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "shared/Matrix3x4.h"

// @f4 0x14239d820  Scaleform/gfx/GFx_CharacterDef.cpp:43
struct Frame {
    void** pTagPtrList;
    uint32_t TagCount;
    uint32_t pad0c;
};

extern "C" void Scaleform_GFx_TimelineDef_Frame_DestroyTags(Frame* self)
{
    uint32_t i = 0;
    if (self->TagCount > 0) {
        do {
            void* obj = self->pTagPtrList[i];
            void** vtbl = *static_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0])(obj, nullptr);
            ++i;
        } while (i < self->TagCount);
    }
    self->pTagPtrList = nullptr;
    self->TagCount = 0;
}

// @f4 0x14239d890  Scaleform/gfx/GFx_CharacterDef.cpp:34
// Does nothing (an empty override or callback).
void Scaleform_GFx_CharacterDef_Display()
{
}

// @f4 0x142b31a40  Scaleform/kernel/sf_hash.h:518
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
