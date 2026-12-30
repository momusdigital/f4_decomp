// Functions of Havok/animation/animation/animation/util/hkaAnimationPreviewColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9e460  Havok/animation/animation/animation/util/hkaAnimationPreviewColor.cpp:17
namespace ns_hkaAnimationPreviewColorContainer_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkaAnimationPreviewColorContainer : public hkReferencedObject {
public:
    virtual ~hkaAnimationPreviewColorContainer();
    hkArray<unsigned, hkContainerHeapAllocator> m_previewColor;   // 10
};

// src: PC_PDB_2019 0x141f9e460
hkaAnimationPreviewColorContainer::~hkaAnimationPreviewColorContainer() {
}
}   // namespace ns_hkaAnimationPreviewColorContainer_dtor
