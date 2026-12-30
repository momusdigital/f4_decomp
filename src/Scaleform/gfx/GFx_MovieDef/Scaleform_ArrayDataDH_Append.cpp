#include "f4_common.h"

namespace Scaleform {
class MemoryHeap;
class String;
class StringDH;
}
void Scaleform_ArrayDataDH_Append_MovieDataDef(uint8_t *self,uint8_t *a1,uint64_t a2);
namespace Scaleform {
class StringDH {
    friend void ::Scaleform_ArrayDataDH_Append_MovieDataDef(uint8_t *self,uint8_t *a1,uint64_t a2);
private:
    void CopyConstructHelper(::Scaleform::String const &, ::Scaleform::MemoryHeap *);
};
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_FrameLabelInfo(uint8_t *, uint8_t *, uint64_t);

void Scaleform_ArrayDataDH_Append_MovieDataDef(uint8_t *self,uint8_t *other,uint64_t count)
{
    int64_t v1;
    uint8_t *this_00;
    uint8_t *v2;

    if (count != 0) {
        v1 = *(int64_t *)(self + 8);
        Scaleform_ArrayDataBase_ResizeNoConstruct_FrameLabelInfo(self,*(uint8_t **)(self + 0x18),count + v1);
        this_00 = (uint8_t *)(*(int64_t *)self + v1 * 0x18);
        if (count > 0) {
            v2 = other + 0x10;
            do {
                if (this_00 != (uint8_t *)0x0) {
                    ((::Scaleform::StringDH *)(this_00))->CopyConstructHelper(*(::Scaleform::String const *)((uint8_t *)(v2 + -0x10)), (::Scaleform::MemoryHeap *)(*(uint8_t **)(v2 + -8)));
                    *(uint32_t *)(this_00 + 0x10) = *(uint32_t *)v2;
                }
                v2 = v2 + 0x18;
                this_00 = this_00 + 0x18;
                count = count - 1;
            } while (count != 0);
        }
    }
    return;
}
