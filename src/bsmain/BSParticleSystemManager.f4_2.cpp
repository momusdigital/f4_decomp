// Functions of bsmain/BSParticleSystemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"

// @f4 0x141cd5a70  bsmain/BSParticleSystemManager.cpp:34
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A scene graph node with children.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiNode {
public:
    NiNode(uint32_t childCount);
    virtual ~NiNode();

    uint8_t unknown08[0x138];
};

// Keeps the particle systems drawn together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSParticleSystemManager : public NiNode {
public:
    BSParticleSystemManager();

    ~BSParticleSystemManager();
    BSTArray systems;
};

// src: modding community (Buffout 4 PDB)
BSParticleSystemManager::BSParticleSystemManager() : NiNode(0)
{
}
