#include "f4_common.h"

class hkbBehaviorGraph;
class hkbNode;
class hkbBehaviorGraph {
public:
    bool isActive(::hkbNode const * nodeTemplate) const;
    ::hkbNode * getNodeClone(::hkbNode *) const;
};

inline bool bit_4(uint32_t f) { return (f >> 4) & 1; }

// src: PC_PDB_2019 0x141720e20
bool hkbBehaviorGraph::isActive(::hkbNode const * nodeTemplate) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)nodeTemplate;
    uint8_t *v1;

    v1 = ((uint8_t *)(((::hkbBehaviorGraph *)(self))->getNodeClone((::hkbNode *)(a1))));
    if (((v1 != (uint8_t *)0x0) && (*(int64_t *)(v1 + 0x48) != 0)) && (bit_4((uint32_t)(int)*(char *)(*(int64_t *)(v1 + 0x48) + 0x3c)))) {
        return true;
    }
    return false;
}
