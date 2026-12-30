// Functions of bsmain/BSPortal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BSLight.h"
#include "types/BSPortal.h"

// @f4 0x141ccb110  bsmain/BSPortal.cpp:59
namespace ns_BSPortalSharedNode_ctor {
// src: PC_PDB_2019 0x141ccb110

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

// The shared header provides the two array base layouts. Their constructors
// are exposed as address-named calls, so construct each subobject in order.
template<class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase base;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class NiNode {
public:
    explicit NiNode(unsigned int initialSize);
    virtual ~NiNode();

protected:
    unsigned char beforeFlags[0x100];
    uint64_t m_uFlags;
    unsigned char afterFlags[0x30];
};

class BSPortalSharedNode : public NiNode {
public:
    explicit BSPortalSharedNode(BSPortal* apPortal);
    virtual ~BSPortalSharedNode();

private:
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights;
    BSPortal* pPortal;
};

BSPortalSharedNode::BSPortalSharedNode(BSPortal* apPortal) : NiNode(0)
{
    m_uFlags |= 0x2800;
    pPortal = apPortal;
}
}   // namespace ns_BSPortalSharedNode_ctor
