// Functions of shared/nvflex/PinnedArrayAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <atomic>
#include "shared/ManagedObject.h"

// @f4 0x14026ad40  shared/nvflex/PinnedArrayAllocator.cpp:25
namespace ns_NVFlex_PinnedArrayAllocator_Allocate {
// The game's allocator (import thunk).  src: shared symbol map
extern "C" void* flexAlloc(int aSize);

// The owner.  src: reasoned name
struct PinnedArrayAllocator
{
    void* m_p0;  // 0x00
    int m_i8;    // 0x08
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
};

// Allocates the element buffer and records its stride.
// src: reasoned name
bool PinnedArrayAllocator::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize)
{
    m_p0 = flexAlloc(auiMinNewSize * auiElemSize);
    if (m_p0 != NULL)
    {
        m_i8 = auiMinNewSize;
        return true;
    }
    return false;
}
}   // namespace ns_NVFlex_PinnedArrayAllocator_Allocate

// @f4 0x14026ad90  shared/nvflex/PinnedArrayAllocator.cpp:44
namespace ns_NVFlex_PinnedArrayAllocator_Reallocate {
extern "C" void* flexAlloc(unsigned int size);
extern "C" void flexFree(void* ptr);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

namespace NVFlex
{

class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int aNewSize, unsigned int aElemSize)
    {
        bool success = false;
        pBuffer = flexAlloc(aNewSize * aElemSize);
        if (pBuffer != 0)
        {
            uiAllocSize = aNewSize;
            success = true;
        }
        return success;
    }

    bool Reallocate(
        unsigned int aMinNewSizeInItems,
        unsigned int aFrontCopyCount,
        unsigned int aShiftCount,
        unsigned int aBackCopyCount,
        unsigned int aElemSize);

    void* pBuffer;
    unsigned int uiAllocSize;
};

}

// src: PC_PDB_2019 0x14026ad90
bool NVFlex::PinnedArrayAllocator::Reallocate(
    unsigned int aMinNewSizeInItems,
    unsigned int aFrontCopyCount,
    unsigned int aShiftCount,
    unsigned int aBackCopyCount,
    unsigned int aElemSize)
{
    unsigned int newSize = aMinNewSizeInItems;
    unsigned int doubled = uiAllocSize * 2;
    if (doubled > aMinNewSizeInItems)
    {
        newSize = doubled;
    }

    bool success;
    if (pBuffer == 0)
    {
        success = Allocate(newSize, aElemSize);
    }
    else
    {
        void* newBuffer = flexAlloc(newSize * aElemSize);
        success = (newBuffer != 0);
        if (success)
        {
            if (aFrontCopyCount != 0)
            {
                unsigned int frontBytes = aFrontCopyCount * aElemSize;
                memmove_s(newBuffer, frontBytes, pBuffer, frontBytes);
            }
            if (aBackCopyCount != 0)
            {
                unsigned int backBytes = aBackCopyCount * aElemSize;
                unsigned int dstOffset = (aFrontCopyCount + aShiftCount) * aElemSize;
                unsigned int srcOffset = aFrontCopyCount * aElemSize;
                memmove_s(
                    static_cast<uint8_t*>(newBuffer) + dstOffset,
                    backBytes,
                    static_cast<uint8_t*>(pBuffer) + srcOffset,
                    backBytes);
            }
            flexFree(pBuffer);
            pBuffer = newBuffer;
            uiAllocSize = newSize;
        }
    }
    return success;
}
}   // namespace ns_NVFlex_PinnedArrayAllocator_Reallocate

// @f4 0x14026ae90  shared/nvflex/PinnedArrayAllocator.cpp:105
uint64_t flexFree_2(uint64_t);

uint32_t NVFlex_PinnedArrayAllocator_Deallocate(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value1 == 0)) {
        flexFree_2(value1);
        *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    return 0;
}

// @f4 0x14026aee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PinnedArrayAllocator_lambda_95e10740_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool PinnedArrayAllocator_lambda_95e10740_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_PinnedArrayAllocator_lambda_95e10740_operator_call

// @f4 0x14026af60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PinnedArrayAllocator_lambda_4cd9fae4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool PinnedArrayAllocator_lambda_4cd9fae4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_PinnedArrayAllocator_lambda_4cd9fae4_operator_call

// @f4 0x14026aff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PinnedArrayAllocator_lambda_d1671a3f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PinnedArrayAllocator_lambda_d1671a3f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PinnedArrayAllocator_lambda_d1671a3f_operator_call

// @f4 0x14026b040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PinnedArrayAllocator_lambda_d1671a3f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PinnedArrayAllocator_lambda_d1671a3f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PinnedArrayAllocator_lambda_d1671a3f_helper_func_cdecl

// @f4 0x14026b0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PinnedArrayAllocator_lambda_3ee16899_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool PinnedArrayAllocator_lambda_3ee16899_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PinnedArrayAllocator_lambda_3ee16899_operator_call

// @f4 0x14026b0e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PinnedArrayAllocator_lambda_3ee16899_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PinnedArrayAllocator_lambda_3ee16899_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PinnedArrayAllocator_lambda_3ee16899_helper_func_cdecl

// @f4 0x1429bdcd0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PinnedArrayAllocator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PinnedArrayAllocator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PinnedArrayAllocator);
}

// @f4 0x1429bdce0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PinnedArrayAllocator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PinnedArrayAllocator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PinnedArrayAllocator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PinnedArrayAllocator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PinnedArrayAllocator

// @f4 0x1429bdcf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PinnedArrayAllocator[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PinnedArrayAllocator()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PinnedArrayAllocator, 0);
}

// @f4 0x142b61070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PinnedArrayAllocator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PinnedArrayAllocator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PinnedArrayAllocator

// @f4 0x142b61080
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PinnedArrayAllocator()
{
}
