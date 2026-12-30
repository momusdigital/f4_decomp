#include "f4_common.h"

extern "C" {
void Scaleform_GFx_MovieImpl_StopDrag(void* pMovieImpl, unsigned int flags);
void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(void* pObject);
}

struct ASRoot {
    char pad0[0x10];
    void* pMovieImpl;
};

struct InteractiveObjectVTable {
    char pad0[0x338];
    int (*CheckAdvanceStatus)(void* pObject, bool advance);
};

struct InteractiveObject {
    InteractiveObjectVTable* vtable;
    char pad8[0x18];
    ASRoot* pASRoot;
    char pad28[0x90];
    unsigned int Flags;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class Sprite {
public:
    void stopDrag(Scaleform::GFx::AS3::Value const& result);

    char pad0[0x60];
    ::InteractiveObject* pObject;
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142263b10
void Scaleform::GFx::AS3::Instances::fl_display::Sprite::stopDrag(Scaleform::GFx::AS3::Value const& result)
{
    Scaleform_GFx_MovieImpl_StopDrag(this->pObject->pASRoot->pMovieImpl, 0);

    ::InteractiveObject* pObject = this->pObject;
    unsigned int flags = pObject->Flags;
    int status = pObject->vtable->CheckAdvanceStatus(pObject,
        ((unsigned char)(flags >> 0x15) & 1) != 0 && ((unsigned char)(flags >> 0x16) & 1) == 0);
    switch (status)
    {
    case -1:
        pObject->Flags |= 0x400000u;
        break;
    case 1:
        Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(pObject);
        break;
    }
}
