#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
class Lock;
namespace Render {
class DICommandQueue;
}
}
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Compare(uint8_t *self,uint8_t *a1);
namespace Scaleform {
namespace Render {
class DICommandQueue {
    friend bool ::Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Compare(uint8_t *self,uint8_t *a1);
protected:
    void * allocCommandFromPage(unsigned int, ::Scaleform::Lock *);
};
}
}

extern uint8_t Scaleform_Render_DICommand_Compare_vftable;
uint8_t Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(uint8_t *, uint8_t *);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Compare(uint8_t *self,uint8_t *src)
{
    struct { uint8_t *v; } w_this_00;

    w_this_00.v = ((uint8_t *)(((::Scaleform::Render::DICommandQueue *)(self))->allocCommandFromPage(0x38, (::Scaleform::Lock *)((uint8_t *)(self + 0x70)))));
    if (w_this_00.v != (uint8_t *)0x0) {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(w_this_00.v,src);
        *(uint8_t ***)w_this_00.v = (uint8_t **)(&Scaleform_Render_DICommand_Compare_vftable);
        if (*(int64_t **)(src + 0x30) != (int64_t *)0x0) {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(src + 0x30) + 8)))(*(int64_t **)(src + 0x30));
        }
        *(uint64_t *)(w_this_00.v + 0x30) = *(uint64_t *)(src + 0x30);
        return true;
    }
    return false;
}
