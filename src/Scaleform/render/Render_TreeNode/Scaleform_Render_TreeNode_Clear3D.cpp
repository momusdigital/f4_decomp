#include "f4_common.h"

namespace Scaleform {
namespace Render {
class TreeNode;
namespace ContextImpl {
class Entry;
class EntryData;
}
}
}
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Entry {
    friend class ::Scaleform::Render::TreeNode;
protected:
    ::Scaleform::Render::ContextImpl::EntryData * getWritableData(unsigned int);
};
}
class TreeNode {
public:
    void Clear3D();
};
}
}

extern uint32_t Scaleform_Render_Matrix3x4_float_Identity;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_0_1;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_0_2;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_0_3;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_1_1;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_1_2;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_1_3;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_2_0;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_2_1;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_2_2;
extern uint32_t Scaleform_Render_Matrix3x4_float_Identity_M_2_3;

// src: PC_PDB_2019 0x1421cd370
void Scaleform::Render::TreeNode::Clear3D()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint32_t v2;

    v2 = 1;
    if (((uint8_t)((uint16_t)*(uint16_t *)(*(int64_t *)(*(int64_t *)(((uint64_t)self & 0xfffffffffffff000) + 0x20) + 0x28 + ((int64_t)(self + (-0x38 - ((uint64_t)self & 0xfffffffffffff000))) / 0x38 & 0xffffffffU) * 8) + 10) >> 9) & 1) != 0) {
        v2 = 0x2001;
    }
    v1 = ((uint8_t *)(((::Scaleform::Render::ContextImpl::Entry *)(self))->getWritableData(v2)));
    *(uint32_t *)(v1 + 0x10) = Scaleform_Render_Matrix3x4_float_Identity;
    *(uint32_t *)(v1 + 0x14) = Scaleform_Render_Matrix3x4_float_Identity_M_0_1;
    *(uint32_t *)(v1 + 0x18) = Scaleform_Render_Matrix3x4_float_Identity_M_0_2;
    *(uint32_t *)(v1 + 0x1c) = Scaleform_Render_Matrix3x4_float_Identity_M_0_3;
    *(uint32_t *)(v1 + 0x20) = Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
    *(uint32_t *)(v1 + 0x24) = Scaleform_Render_Matrix3x4_float_Identity_M_1_1;
    *(uint32_t *)(v1 + 0x28) = Scaleform_Render_Matrix3x4_float_Identity_M_1_2;
    *(uint32_t *)(v1 + 0x2c) = Scaleform_Render_Matrix3x4_float_Identity_M_1_3;
    *(uint32_t *)(v1 + 0x30) = Scaleform_Render_Matrix3x4_float_Identity_M_2_0;
    *(uint32_t *)(v1 + 0x34) = Scaleform_Render_Matrix3x4_float_Identity_M_2_1;
    *(uint32_t *)(v1 + 0x38) = Scaleform_Render_Matrix3x4_float_Identity_M_2_2;
    *(uint32_t *)(v1 + 0x3c) = Scaleform_Render_Matrix3x4_float_Identity_M_2_3;
    *(uint16_t *)(v1 + 10) = *(uint16_t *)(v1 + 10) & 0xfdff;
    return;
}
