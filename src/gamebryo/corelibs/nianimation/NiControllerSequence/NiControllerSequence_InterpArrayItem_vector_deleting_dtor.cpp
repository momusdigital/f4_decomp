#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPointer.h"

// src: PC_PDB_2019 0x141c197d0
// NiControllerSequence::InterpArrayItem's vector deleting destructor: walk the
// item array backwards, release each item's two smart pointers, then release
// the block through the memory manager.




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

class InterpArrayItem
{
public:
    NiPointer<NiRefObject> m_spInterpolator;    // +0x00
    NiPointer<NiRefObject> m_spInterpCtlr;      // +0x08
    void* m_pkBlendInterp;                      // +0x10
    unsigned char m_ucBlendIdx;                 // +0x18
    unsigned char m_ucPriority;                 // +0x19
};

} // namespace NiControllerSequence

template <class T> void ReleaseItems(T* apItems) { delete[] apItems; }
template void ReleaseItems<NiControllerSequence::InterpArrayItem>(NiControllerSequence::InterpArrayItem*);
