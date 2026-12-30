#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141c196a0
// NiControllerSequence::IDTag's vector deleting destructor: walk the tag array backwards,
// destroy every tag's five strings, then hand the block back to the memory manager.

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

namespace NiControllerSequence {

class IDTag
{
public:
    BSFixedString m_kAVObjectName;      // +0x00
    BSFixedString m_kPropertyType;      // +0x08
    BSFixedString m_kCtlrType;          // +0x10
    BSFixedString m_kCtlrID;            // +0x18
    BSFixedString m_kInterpolatorID;    // +0x20
};

} // namespace NiControllerSequence

template <class T> void ReleaseTags(T* apTags) { delete[] apTags; }
template void ReleaseTags<NiControllerSequence::IDTag>(NiControllerSequence::IDTag*);
