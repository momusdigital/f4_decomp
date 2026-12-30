// Functions of Havok/animation/animation/animation/util/hkaAnimationPreviewColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9e4d0  Havok/animation/animation/animation/util/hkaAnimationPreviewColor.cpp:21
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkaAnimationPreviewColorContainer {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t m_previewColor_m_size;
    uint32_t m_previewColor_m_capacityAndFlags;
    void newPreviewColor(unsigned int value);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hkaAnimationPreviewColorContainer::newPreviewColor(unsigned int color)
{
    IntArray* array = (IntArray*)&unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = color;
    array->unk08++;
}
