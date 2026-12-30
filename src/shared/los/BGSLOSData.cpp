// Functions of shared/los/BGSLOSData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>
#include "fields/BGSLOSData.h"
#include "types/BGSLOSData.h"
#include "types/BGSLOSUtilities.h"
#include "types/BitReader.h"

// @f4 0x1407fd5c0  shared/los/BGSLOSData.cpp:107
namespace ns_BGSLOSData_dtor {
// The live-object counter every reference-counted engine object updates.
// src: reasoned name
extern long NiRefObject_ms_uiObjects;

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// Returns the block to the engine heap.  src: reasoned name
static inline void FreeBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// The engine's base class for reference-counted objects: the vtable at 0 and
// the count at 8.  src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    long refCount;  // 0x08

    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
    virtual void DeleteThis();
};

// The LOD/scene data object: two heap blocks over the reference base.
// src: RTTI (??_7BGSLOSData@@6B@)
struct BGSLOSData : NiRefObject {
    void* m_pBlock10;  // 0x10
    void* m_pBlock18;  // 0x18

    ~BGSLOSData() throw();
};

// Releases both owned blocks and the reference base.
// src: RTTI (the class key names this destructor; its scalar deleting
// destructor calls it)
BGSLOSData::~BGSLOSData()
{
    FreeBlock(m_pBlock10);
    FreeBlock(m_pBlock18);
}
}   // namespace ns_BGSLOSData_dtor

// @f4 0x1407fd660  shared/los/BGSLOSData.cpp:117
bool IsBitSet(const unsigned char* data, unsigned int bit);

static unsigned int CountZeros(unsigned int word)
{
    unsigned int zeros = 0;
    for (unsigned int probe = 1; !(word & probe); probe <<= 1)
        ++zeros;
    return zeros;
}


// src: PC_PDB_2019 0x1407fd660
bool BGSLOSData::CheckLOS(unsigned int auiOffset, unsigned short ausIndex) const
{
    unsigned int pos = 1;
    const unsigned char* header = pLOSData + auiOffset;
    unsigned int uifactors[2];
    uifactors[0] = *header & 0xF;
    uifactors[1] = *header >> 4;
    const unsigned char* bits = header + 1;

    bool state = IsBitSet(bits, 0);
    unsigned int total = 0;
    do
    {
        unsigned int factor = uifactors[!state];
        unsigned int word = *(const unsigned int*)(bits + (pos >> 3)) >> (pos & 7);
        unsigned int zeros = CountZeros(word);
        unsigned int width = zeros + factor;
        pos += width + 1 + zeros;
        state = !state;
        unsigned int mask = (1u << width) - 1;
        total += (((word >> (zeros + 1)) & mask) | (1u << width)) - (1u << factor) + 1;
    } while (total <= ausIndex);
    return state;
}

// @f4 0x1407fd750  shared/los/BGSLOSData.cpp:150


// src: PC_PDB_2019 0x1407fd750
void BGSLOSData::GetFullLOSData(unsigned int auiOffset, unsigned char* apFullLOSData,
    unsigned int auiStartBit, unsigned int auiCount) const
{
    unsigned char* header = pLOSData + auiOffset;
    unsigned int uifactors[2];
    uifactors[0] = *header & 0xF;
    uifactors[1] = *header >> 4;
    unsigned char* compressedData = header + 1;

    unsigned int inputBit = 0;
    unsigned int firstBit = inputBit++;
    bool blocked = BGSLOSUtilities::TestBit(compressedData, firstBit);
    unsigned int outputBit = 0;
    while (outputBit < auiCount)
    {
        unsigned int factor = uifactors[!blocked];
        unsigned int bitOffset = inputBit & 7;
        unsigned int bits = *reinterpret_cast<const unsigned int*>(
            compressedData + (static_cast<size_t>(inputBit) >> 3)) >> bitOffset;

        unsigned int prefixLength = 0;
        unsigned int prefixMask = 1;
        while ((bits & prefixMask) == 0)
        {
            prefixMask <<= 1;
            ++prefixLength;
        }

        unsigned int payloadLength = prefixLength + factor;
        unsigned int runBase = 1u << payloadLength;
        bits >>= prefixLength + 1;
        inputBit += payloadLength + prefixLength + 1;
        unsigned int runLength = ((bits & (runBase - 1)) | runBase) - (1u << factor) + 1;
        if (!blocked)
        {
            unsigned int endBit = outputBit + runLength;
            for (unsigned int bit = outputBit; bit < endBit; ++bit)
            {
                BGSLOSUtilities::SetBit(apFullLOSData, bit + auiStartBit, true);
            }
        }
        blocked = !blocked;
        outputBit += runLength;
    }
}

// @f4 0x1407fd8a0  shared/los/BGSLOSData.cpp:188
namespace ns_BGSLOSData_SetLOSData {
struct BGSLOSData;

struct BGSLOSData
{
	char pad00[0x10];
	unsigned __int64 pLOSData;
	char pad18[0x8];
	unsigned int uiLOSDataSize;
	unsigned short usIndexCount;
    void SetLOSData(unsigned __int64 auiArg1, unsigned int auiArg2, unsigned short auiArg3);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BGSLOSData::SetLOSData(unsigned __int64 apLOSData, unsigned int auiLOSDataSize, unsigned short ausIndexCount)
{
	unsigned __int64 u102 = pLOSData;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u102, false);
	pLOSData = apLOSData;
	uiLOSDataSize = (unsigned int)auiLOSDataSize;
	usIndexCount = (unsigned short)((unsigned short)ausIndexCount);
}
}   // namespace ns_BGSLOSData_SetLOSData

// @f4 0x1407fd930  shared/los/BGSLOSData.cpp:200
namespace ns_BGSLOSData_SetQuadGridOffsetArray {
class BGSLOSData;
// MemoryManager::Instance globals (src: reasoned)
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void __fastcall MemoryManager_UpdateInitState(char *a1, unsigned int *a2); // MemoryManager::UpdateInitState
void __fastcall MemoryManager_Deallocate(unsigned char *a1, void *a2, int a3); // MemoryManager::Deallocate

// BGSLOSData::SetQuadGridOffsetArray  // src: PDB 1.10.155
// Sets the quad grid offset array, deallocating the previous one.
void __fastcall BGSLOSData_SetQuadGridOffsetArray(BGSLOSData* a_this, unsigned short *apOffsetArray)
{
    unsigned short *pQuadGridOffsetArray = *(unsigned short * *)&((fields::BGSLOSData *)a_this)->pQuadGridOffsetArray;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((char *)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pQuadGridOffsetArray, 0);
    *(unsigned short * *)&((fields::BGSLOSData *)a_this)->pQuadGridOffsetArray = apOffsetArray;
}
}   // namespace ns_BGSLOSData_SetQuadGridOffsetArray

// @f4 0x1407fd9a0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSLOSData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLOSData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSLOSData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1407fda50  shared/los/BGSLOSData.cpp:24
// src: PC_PDB_2019 0x1407fda50

// Private stand-ins until include/ has the types.


unsigned int BitReader::LoadValue(unsigned int auiOffset) const
{
    return *reinterpret_cast<unsigned int*>(pInput + auiOffset);
}

unsigned int BitReader::CountTrailingZeros(unsigned int auiValue) const
{
    unsigned int uiCount = 0;
    unsigned int uiMask = 1;
    while (!(auiValue & uiMask))
    {
        uiMask += uiMask;
        ++uiCount;
    }
    return uiCount;
}

unsigned int BitReader::ReadGolombCode(unsigned int auiFactor)
{
    unsigned int uiValue = LoadValue(uiPosition >> 3) >> (uiPosition & 7);
    unsigned int uiQuotient = CountTrailingZeros(uiValue);
    unsigned int uiBits = uiQuotient + auiFactor;
    uiPosition += uiQuotient + 1 + uiBits;
    uiValue >>= uiQuotient + 1;
    return ((uiValue & ((1u << uiBits) - 1)) | (1u << uiBits)) - (1u << auiFactor);
}
