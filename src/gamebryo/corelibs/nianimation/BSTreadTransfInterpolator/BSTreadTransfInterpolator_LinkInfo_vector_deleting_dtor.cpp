#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c4a570
// BSTreadTransfInterpolator::LinkInfo's vector deleting destructor: walk the
// link array backwards, destroy each link's name string, then release the block.

class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pcStr;              // +0x00
};


// A derived helper reaches the protected static function without changing MemoryManager itself.
class MemoryManagerAccess : public MemoryManager
{
public:
    static void UpdateInit(char* apBuffer, unsigned int* apInitFence)
    {
        UpdateInitState(apBuffer, apInitFence);
    }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// The engine's delete settles the memory manager before it releases a block.
inline void operator delete(void* apBlock) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManagerAccess::UpdateInit(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(apBlock, false);
}

namespace BSTreadTransfInterpolator {

struct LinkInfo
{
    uint64_t Start[4];          // NiQuatTransform, +0x00 (32 bytes)
    uint64_t End[4];            // NiQuatTransform, +0x20 (32 bytes)
    BSFixedString Name;         // +0x40
};

} // namespace BSTreadTransfInterpolator

template <class T> void ReleaseLinks(T* apLinks) { delete[] apLinks; }
template void ReleaseLinks<BSTreadTransfInterpolator::LinkInfo>(BSTreadTransfInterpolator::LinkInfo*);