#include "f4_common.h"

class BSNavmesh;
class BSNavmesh {
public:
    bool RemoveObstacle(unsigned int, bool);
    void ClearAllObstacles(bool abUpdateState);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1424b5960
void BSNavmesh::ClearAllObstacles(bool abUpdateState)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v2;

    MemoryContextScope ctx0(0x48);
    v2 = *(uint32_t *)(self + 0x110);
    while (v2 = v2 - 1, v2 != 0xffffffff) {
        ((::BSNavmesh *)(self))->RemoveObstacle(v2, abUpdateState);
    }
    return;
}
