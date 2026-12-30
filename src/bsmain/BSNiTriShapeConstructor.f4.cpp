// Functions of bsmain/BSNiTriShapeConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "shared/NiColorA.h"
#include "types/NiNode.h"

// @f4 0x141d02f40  bsmain/BSNiTriShapeConstructor.cpp:36
namespace ns_BSNiTriShapeConstructor_dtor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state (uiinitFence)

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned);

    static void Free(void* apMemory)
    {
        GetSingleton().Deallocate(apMemory, false);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};





// src: PC_PDB_2019
class BSNiTriShapeConstructor {
public:
    ~BSNiTriShapeConstructor();

    NiPointer<NiNode> spParentNode;
    NiPoint3* pVertexArray;
    NiColorA* pColorArray;
    unsigned short* pIndicesArray;
    unsigned int uiVertexCount;
    unsigned int uiIndicesCount;
};

// src: PC_PDB_2019 0x141d02f40
BSNiTriShapeConstructor::~BSNiTriShapeConstructor()
{
    MemoryManager::Free(pVertexArray);
    MemoryManager::Free(pColorArray);
    MemoryManager::Free(pIndicesArray);
}
}   // namespace ns_BSNiTriShapeConstructor_dtor
