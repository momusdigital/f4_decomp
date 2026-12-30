// Functions of bscore/BSTSmallIndexScatterTable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16950  bscore/BSTSmallIndexScatterTable.cpp:79
// Rounds value up to the next power of two (a power of two is returned unchanged).  src: reasoned name
unsigned int RoundUpToPowerOfTwo(unsigned int value)
{
    --value;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    return value + 1;
}

// @f4 0x141b16980  bscore/BSTSmallIndexScatterTable.cpp:25
// Reasoned: fills a run of 32-bit values with -1.
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(uint32_t* values, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        values[i] = 0xFFFFFFFF;
}

// @f4 0x141b169b0  bscore/BSTSmallIndexScatterTable.cpp:51
namespace ns_BSTSmallIndexScatterTableUtil_ResizeTable {
// src: PC_PDB_2019 0x141b169b0
// BSTSmallIndexScatterTableUtil::ResizeTable: grow the index table to the next power of two (at least 2), or clear
// the existing one when it is already big enough. Returns the table's size.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state (uiinitFence)
extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[];  // the shared empty table every new scatter table starts with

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

struct BSTSmallIndexScatterTableUtil
{
    static unsigned int* NewTable(unsigned int auiSize);
    static unsigned int ResizeTable(unsigned int*& arpTableA, unsigned int auiOldSize, unsigned int auiNewSize);
};

// Smallest power of two that is >= auiValue.
inline unsigned int NextPowerOfTwo(unsigned int auiValue)
{
    unsigned int uiValue = auiValue - 1;
    uiValue |= uiValue >> 1;
    uiValue |= uiValue >> 2;
    uiValue |= uiValue >> 4;
    uiValue |= uiValue >> 8;
    uiValue |= uiValue >> 16;
    return uiValue + 1;
}

unsigned int BSTSmallIndexScatterTableUtil::ResizeTable(unsigned int*& arpTableA, unsigned int auiOldSize,
    unsigned int auiNewSize)
{
    unsigned int uiSize = auiNewSize > 2 ? NextPowerOfTwo(auiNewSize) : 2;
    if (auiOldSize < uiSize) {
        unsigned int* pOldTable = arpTableA;
        arpTableA = NewTable(uiSize);
        if (pOldTable != BSTSmallIndexScatterTableUtil_uiInvalidTableA)
            MemoryManager::Free(pOldTable);
    } else if (arpTableA == BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        arpTableA = NewTable(uiSize);
    } else {
        unsigned int* pTable = arpTableA;
        for (unsigned int i = 0; i < auiOldSize; ++i)
            pTable[i] = 0xFFFFFFFF;
        uiSize = auiOldSize;
    }
    return uiSize;
}
}   // namespace ns_BSTSmallIndexScatterTableUtil_ResizeTable

// @f4 0x141b16ab0  bscore/BSTSmallIndexScatterTable.cpp:38
namespace ns_BSTSmallIndexScatterTableUtil_NewTable {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

uint32_t* BSTSmallIndexScatterTableUtil_NewTable(uint32_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint32_t* data = (uint32_t*)MemoryManager_Instance_cbuffer.Allocate((uint64_t)auiSize * sizeof(uint32_t), 0, false);
    for (uint32_t i = 0; i < auiSize; ++i)
        data[i] = 0xffffffff;
    return data;
}
}   // namespace ns_BSTSmallIndexScatterTableUtil_NewTable

// @f4 0x141b16b20  bscore/BSTSmallIndexScatterTable.cpp:44
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" char BSTSmallIndexScatterTableUtil_uiInvalidTableA;

extern "C" void BSTSmallIndexScatterTableUtil_DeleteTable(void* self)
{
    if (self == &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
}
