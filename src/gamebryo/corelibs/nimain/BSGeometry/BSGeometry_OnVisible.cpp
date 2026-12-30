#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BSGeometry;
class NiCullingProcess;
class BSGeometry {
public:
    virtual void OnVisible(::NiCullingProcess & kCuller);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141bb11e0
void BSGeometry::OnVisible(::NiCullingProcess & kCuller)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kCuller;
    MemoryContextScope ctx0(0x3f);
    if (*(int64_t *)(self + 0x138) != 0) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0xd8)))(a1,self);
    }
    return;
}
