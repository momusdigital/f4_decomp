#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace Render {
enum BlendMode {};
namespace D3D1x {
class HAL;
}
}
}
namespace Scaleform {
namespace Render {
namespace D3D1x {
class HAL {
public:
    virtual void applyBlendModeImpl(::Scaleform::Render::BlendMode mode, bool sourceAc, bool forceAc);
};
}
}
}

extern uint8_t Scaleform_Render_HAL_DepthStencilModeTable_0_ColorWriteEnable;

// src: PC_PDB_2019 0x1421528a0
void Scaleform::Render::D3D1x::HAL::applyBlendModeImpl(::Scaleform::Render::BlendMode mode, bool sourceAc, bool forceAc)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)mode;
    int64_t *v1;
    int v2;

    v1 = *(int64_t **)(self + 0x38690);
    if (v1 != (int64_t *)0x0) {
        if (*(int *)(&Scaleform_Render_HAL_DepthStencilModeTable_0_ColorWriteEnable + (int64_t)*(int *)(self + 0x228) * 0x24) == 0) {
            v2 = 0x28;
            a1 = 0;
        }
        else {
            v2 = 0;
            if (sourceAc) {
                v2 = 0x14;
            }
        }

        (**(vfunc_t **)(*v1 + 0x118)) (v1,*(uint64_t *)(self + (uint64_t)(v2 + a1) * 8 + 0x389c8),0, 0xffffffff);
        return;
    }
    return;
}
