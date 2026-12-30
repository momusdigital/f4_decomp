// Functions of game/misc/BGSAcousticSpaceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/ArrayEqualFunctor.h"
#include "enums/BSContainer.h"

// @f4 0x140d11f70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAcousticSpaceListener_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSAcousticSpaceListener_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_3917b636_operator_call

// @f4 0x140d11fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAcousticSpaceListener_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAcousticSpaceListener_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_4b841932_operator_call

// @f4 0x140d12010  game/misc/BGSAcousticSpaceListener.cpp:252
namespace ns_BGSAcousticSpaceListener_Update {

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
};

struct ObjectRefHandle
{
    uint32_t handle;

    ObjectRefHandle() {}
    ObjectRefHandle(uint32_t value) : handle(value) {}
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    bool operator!=(const ObjectRefHandle& other) const
    {
        return handle != other.handle;
    }
};

struct ASpaceRefData
{
    ObjectRefHandle handle;
    uint32_t extra;
};

struct SpaceRefStack
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        ASpaceRefData* heapData;
        char inlineStorage[64];
    };
    uint32_t size;

    ASpaceRefData* Data()
    {
        return (capacity & 0x80000000u)
            ? reinterpret_cast<ASpaceRefData*>(inlineStorage)
            : heapData;
    }
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

struct RemoveLambda
{
};

extern SpaceRefStack SpaceStack;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern BSSpinLock SpaceDataLock;

bool ResolveHandle(const unsigned int* handle, SmartPtr& out);
void BSTArray_ConditionalRemove_ASpaceRefData(SpaceRefStack* stack, RemoveLambda& pred, unsigned int flag);

namespace TESAudio
{
    void EnterAcousticSpaceBound(TESObjectREFR& ref);
}

namespace BGSAcousticSpaceListener
{
    // src: PC_PDB_2019 0x140d12010
    void Update()
    {
        SpaceDataLock.Lock();

        const ObjectRefHandle* oldTop;
        ObjectRefHandle topCopy;
        ObjectRefHandle emptyCopy;
        if (SpaceStack.size)
        {
            topCopy = SpaceStack.Data()[SpaceStack.size - 1].handle;
            oldTop = &topCopy;
        }
        else
        {
            emptyCopy = BSUntypedPointerHandle_21_5_hNull;
            oldTop = &emptyCopy;
        }

        RemoveLambda pred;
        BSTArray_ConditionalRemove_ASpaceRefData(&SpaceStack, pred, 0);

        ObjectRefHandle hnewTopRef(SpaceStack.size
            ? ObjectRefHandle(SpaceStack.Data()[SpaceStack.size - 1].handle)
            : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull));

        if (*oldTop != hnewTopRef && hnewTopRef != BSUntypedPointerHandle_21_5_hNull)
        {
            SmartPtr spref = { 0 };
            ResolveHandle(&hnewTopRef.handle, spref);
            TESObjectREFR* ref = spref.ptr;
            if (ref)
            {
                TESAudio::EnterAcousticSpaceBound(*ref);
                ref->handleRef.DecRefCount();
            }
        }

        SpaceDataLock.Unlock();
    }
}
}   // namespace ns_BGSAcousticSpaceListener_Update

// @f4 0x140d12150  game/misc/BGSAcousticSpaceListener.cpp:288
namespace ns_BGSAcousticSpaceListener_EnableDelayedRemoval {
void BSSpinLock_Lock(void* lock, const char* id);

extern unsigned char bDelayRemovalOperations;
extern int SpaceDataLock;
extern long SpaceDataLock_uiLockCount;

void BGSAcousticSpaceListener_EnableDelayedRemoval(bool abValue)
{
    BSSpinLock_Lock(&SpaceDataLock, 0);
    bDelayRemovalOperations = abValue;
    int count = SpaceDataLock_uiLockCount;
    int remaining = count - 1;
    if (remaining == 0)
    {
        SpaceDataLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceDataLock_uiLockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&SpaceDataLock_uiLockCount);
    }
}
}   // namespace ns_BGSAcousticSpaceListener_EnableDelayedRemoval

// @f4 0x140d121b0  game/misc/BGSAcousticSpaceListener.cpp:218
namespace ns_BGSAcousticSpaceListener_ContactEvent {
// src: PC_PDB_2019 0x140d121b0

class hknpBSWorld {};
struct hknpBodyId {
    uint32_t m_id;
};

namespace TESHavokUtilities {
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& a_world, hknpBodyId a_bodyId);
}

struct GlobalMgr {
    uint8_t m_unk00[0x148];
    uint32_t m_val148;
};

extern GlobalMgr* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BSSpinLock SpaceDataLock;

extern "C" void __fastcall HandleBoundEnter_TESObjectREFR(TESObjectREFR* a_ref);
extern "C" void __fastcall HandleBoundExit(TESObjectREFR* a_ref);

struct Event {
    uint8_t m_unk00[0x08];
    hknpBodyId m_bodies[2];
    uint8_t m_unk10;
    uint8_t m_state;
};

class Host {
public:
    void Handle(const Event* a_event);

    hknpBSWorld* m_world;
    uint8_t m_unk08[0x20 - 0x08];
    uint32_t m_idx;
};

void Host::Handle(const Event* arEvent) {
    uint8_t state = arEvent->m_state;
    if (state == 0) {
        uint32_t idx = m_idx;
        if (arEvent->m_bodies[1 - idx].m_id == BSTSingletonSDMBase_pinstanceS_PlayerCamera->m_val148) {
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*m_world, arEvent->m_bodies[idx]);
            if (ref) {
                SpaceDataLock.Lock();
                HandleBoundEnter_TESObjectREFR(ref);
                SpaceDataLock.Unlock();
            }
        }
    } else if (state == 1) {
        uint32_t idx = m_idx;
        if (arEvent->m_bodies[1 - idx].m_id == BSTSingletonSDMBase_pinstanceS_PlayerCamera->m_val148) {
            TESObjectREFR* ref = TESHavokUtilities::FindBodyIdRef(*m_world, arEvent->m_bodies[idx]);
            if (ref) {
                SpaceDataLock.Lock();
                HandleBoundExit(ref);
                SpaceDataLock.Unlock();
            }
        }
    }
}
}   // namespace ns_BGSAcousticSpaceListener_ContactEvent

// @f4 0x140d122a0  game/misc/BGSAcousticSpaceListener.cpp:241
namespace ns_BGSAcousticSpaceListener_Evict {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};


// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		char cStorage[N + sizeof(uint64_t)];
	} ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](unsigned int i) { return QData()[i]; }
	void Clear()
	{
		if (QData())
			size = 0;
	}
	void RemoveAt(unsigned int auiIndex)
	{
		if (size == 1)
			Clear();
		else
		{
			unsigned int uiCount = size - auiIndex - 1;
			T* pData = QData();
			MoveItems(pData, auiIndex, auiIndex + 1, uiCount, sizeof(T));
			--size;
		}
	}

};

namespace
{
	struct ASpaceRefData
	{
		BSPointerHandle<TESObjectREFR> hRef;
		char cState;
	};
}

// BSTSmallArray<`anonymous namespace'::ASpaceRefData,64> SpaceStack
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefDataArray;
extern ASpaceRefDataArray SpaceStack;

namespace BGSAcousticSpaceListener
{
	// src: PC_PDB_2019 0x140d122a0
	void Evict(TESObjectREFR& arRef)
	{
		BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
		unsigned int uiIndex = (unsigned int)-1;
		const unsigned int uiSize = SpaceStack.size;
		for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
		{
			if (SpaceStack[i].hRef == href)
				uiIndex = i;
		}
		if (uiIndex != (unsigned int)-1)
			SpaceStack.RemoveAt(uiIndex);
	}
}
}   // namespace ns_BGSAcousticSpaceListener_Evict

// @f4 0x140d12390  game/misc/BGSAcousticSpaceListener.cpp:152
namespace ns_BGSAcousticSpaceListener_KillSDM {
extern "C" void BSSpinLock_Lock(void* lock, int flag);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" volatile long SpaceDataLock;
extern "C" volatile long SpaceDataLock_uiLockCount;
extern "C" uint32_t SpaceStack;
extern "C" void* SpaceStack_ExtendedBuffer_Core_Buffer_InternalA_0;
extern "C" uint32_t SpaceStack_iSize;

extern "C" void BGSAcousticSpaceListener_KillSDM()
{
    BSSpinLock_Lock(const_cast<long*>(&SpaceDataLock), 0);
    if ((SpaceStack & 0x80000000U) != 0 || SpaceStack_ExtendedBuffer_Core_Buffer_InternalA_0 != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&SpaceStack);
        SpaceStack_iSize = 0;
    }
    long eax = SpaceDataLock_uiLockCount;
    long ecx = eax - 1;
    if (ecx == 0) {
        SpaceDataLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&SpaceDataLock_uiLockCount, 0, eax);
    } else {
        _InterlockedDecrement(&SpaceDataLock_uiLockCount);
    }
}
}   // namespace ns_BGSAcousticSpaceListener_KillSDM

// @f4 0x140d12950  game/misc/BGSAcousticSpaceListener.cpp:91
namespace ns_HandleBoundEnter {
// src: PC_PDB_2019 0x140d12950

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESAudio
{
	void EnterAcousticSpaceBound(TESObjectREFR& arRef);
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		char cStorage[N + sizeof(uint64_t)];
	} ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
	T& operator[](unsigned int i) { return QData()[i]; }

};

namespace
{
	struct ASpaceRefData
	{
		BSPointerHandle<TESObjectREFR> hRef;
		char cState;
	};
}

// BSTSmallArray<`anonymous namespace'::ASpaceRefData,64> SpaceStack
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefDataArray;
extern ASpaceRefDataArray SpaceStack;

// BSTArray<`anonymous namespace'::ASpaceRefData,BSTSmallArrayHeapAllocator<64> >::Add<BSPointerHandle<TESObjectREFR> >
unsigned int BSTArray_Add_ASpaceRefData(ASpaceRefDataArray* apArray, BSPointerHandle<TESObjectREFR> aP0);

namespace
{
	// src: PC_PDB_2019 0x140d12950
	void HandleBoundEnter(TESObjectREFR& arRef)
	{
		BSPointerHandle<TESObjectREFR> href = arRef.GetHandle();
		unsigned int uiIndex = (unsigned int)-1;
		const unsigned int uiSize = SpaceStack.size;
		for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
		{
			if (SpaceStack[i].hRef == href)
				uiIndex = i;
		}
		if (uiIndex != (unsigned int)-1)
		{
			SpaceStack[uiIndex].cState = -1;
		}
		else
		{
			BSTArray_Add_ASpaceRefData(&SpaceStack, href);
			TESAudio::EnterAcousticSpaceBound(arRef);
		}
	}
}

void (*HandleBoundEnter_TESObjectREFR_ref)(TESObjectREFR&) = &HandleBoundEnter;
}   // namespace ns_HandleBoundEnter

// @f4 0x140d12a20  game/misc/BGSAcousticSpaceListener.cpp:111
namespace ns_HandleBoundExit {
// addr: 0x140d12a20
// src: public symbol (anonymous namespace)::HandleBoundExit, PC_PDB_2019 0x140d12a20

struct TESObjectREFR;
struct ObjectRefHandle { uint32_t value; };

extern void TESObjectREFR_GetHandle(TESObjectREFR* arRef, ObjectRefHandle* out);
extern void TESAudio_ExitAcousticSpaceBound(TESObjectREFR& arRef);

struct LocalBoundEntry {
    uint32_t handle;  // +0x00
    uint8_t state;    // +0x04
};

// BSTSmallArray<BoundEntry, 8>
struct BoundArray {
    uint32_t capacity;  // +0x00, top bit set when the inline buffer is in use
    uint32_t pad04;
    union {
        LocalBoundEntry* heap;
        LocalBoundEntry local[8];
    };                  // +0x08
    BSTArrayBase base;  // +0x48
};

extern BoundArray SpaceStack;
extern bool bDelayRemovalOperations;

void HandleBoundExit(TESObjectREFR& arRef)
{
    ObjectRefHandle href;
    TESObjectREFR_GetHandle(&arRef, &href);

    uint32_t iIndex = (uint32_t)-1;
    uint32_t uiSize = SpaceStack.base.size;
    for (int32_t i = 0; (uint32_t)i < uiSize && iIndex == (uint32_t)-1; ++i) {
        if (((SpaceStack.capacity & 0x80000000u) ? &SpaceStack.local[0] : SpaceStack.heap)[i].handle == href.value)
            iIndex = i;
    }
    uint32_t uiIndex = iIndex;
    if (uiIndex == (uint32_t)-1)
        return;

    if (bDelayRemovalOperations) {
        ((SpaceStack.capacity & 0x80000000u) ? &SpaceStack.local[0] : SpaceStack.heap)[uiIndex].state = 10;
        return;
    }

    if (SpaceStack.base.size == 1) {
        if (((SpaceStack.capacity & 0x80000000u) ? &SpaceStack.local[0] : SpaceStack.heap))
            SpaceStack.base.size = 0;
    } else {
        uint32_t uiMove = SpaceStack.base.size - uiIndex - 1;
        SpaceStack.base.MoveItems(((SpaceStack.capacity & 0x80000000u) ? &SpaceStack.local[0] : SpaceStack.heap), uiIndex, uiIndex + 1, uiMove, sizeof(LocalBoundEntry));
        --SpaceStack.base.size;
    }
    TESAudio_ExitAcousticSpaceBound(arRef);
}
}   // namespace ns_HandleBoundExit

// @f4 0x140d12b70  game/misc/BGSAcousticSpaceListener.cpp:260
namespace ns_BGSAcousticSpaceListener_lambda_0d4d38ae_operator_call {
struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct LocalTESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    LocalTESObjectREFR* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
void TESAudio_ExitAcousticSpaceBound(LocalTESObjectREFR* refr);

struct Entry
{
    uint32_t handle;                  // 0x00
    uint8_t remaining;                // 0x04

    bool Countdown()
    {
        bool result = false;
        if (remaining != 0xff)
        {
            --remaining;
            result = remaining == 0;
        }
        return result;
    }
};

// lambda in BGSAcousticSpaceListener.cpp (PC_PDB_2019 0x140d12b70: params arData, arRemove)
int BGSAcousticSpaceListener_lambda_0d4d38ae_operator_call(void* self, Entry* entry, bool* arRemove)
{
    if (entry->Countdown())
    {
        *arRemove = true;
        uint32_t handle = entry->handle;
        SmartPtr spref;
        spref.ptr = 0;
        ResolveHandle(&handle, spref);
        LocalTESObjectREFR* refr = spref.ptr;
        if (refr)
        {
            TESAudio_ExitAcousticSpaceBound(refr);
            NiRefObject* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_0d4d38ae_operator_call

// @f4 0x140d12c40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAcousticSpaceListener_lambda_88574ffe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSAcousticSpaceListener_lambda_88574ffe_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_88574ffe_operator_call

// @f4 0x140d12cc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAcousticSpaceListener_lambda_8b71f82e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSAcousticSpaceListener_lambda_8b71f82e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_8b71f82e_operator_call

// @f4 0x140d12d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAcousticSpaceListener_lambda_b8c850b6_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSAcousticSpaceListener_lambda_b8c850b6_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_b8c850b6_operator_call

// @f4 0x140d12de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAcousticSpaceListener_lambda_b8c850b6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAcousticSpaceListener_lambda_b8c850b6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAcousticSpaceListener_lambda_b8c850b6_helper_func_cdecl

// @f4 0x140d12e60  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAcousticSpaceListener_lambda_8a0574a3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140d12e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAcousticSpaceListener_lambda_8a0574a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSAcousticSpaceListener_lambda_8a0574a3_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSAcousticSpaceListener_lambda_8a0574a3_helper_func_cdecl

// @f4 0x140d12eb0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ASpaceRefData {
// addr: 0x140d12eb0
// src: RTTI

template <uint32_t N>
class BSTSmallArrayHeapAllocator;

struct Handle { uint32_t v; };

struct ASpaceRefData {
    Handle handle;
    uint8_t flag;
};

struct Arr {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad;
    union {
        void* heap;
        char buf[64];
    };
    BSTArrayBase base;
};

uint32_t BSTArray_Add_ASpaceRefData(Arr* self, const Handle* aP0)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > functor(
        reinterpret_cast<BSTSmallArrayHeapAllocator<64>*>(self));
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, 8);
    if (index != 0xffffffff) {
        Handle h = *aP0;
        ASpaceRefData* items = self->local ? (ASpaceRefData*)self->buf : (ASpaceRefData*)self->heap;
        ASpaceRefData* e = items + index;
        if (e) {
            e->handle = h;
            e->flag = 0xff;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ASpaceRefData

// @f4 0x140d12f40  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_ASpaceRefData {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct TESObjectREFR {
  char form[0x20];
  BSHandleRefObject handleRef;
  void TESAudio_ExitAcousticSpaceBound();
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned &handle, TESObjectREFR *&reference);

struct TimedHandle {
  unsigned handle;
  unsigned char remaining;
  bool tick() {
    if (remaining == 0xff)
      return false;
    return --remaining == 0;
  }
};

struct HandleList;
struct HandleIterator {
  TimedHandle *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    TimedHandle *heap;
    TimedHandle stored[8];
  };
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : (list.local ? list.stored : list.heap) + index;
}

enum VisitAction { Stop, Continue };

struct ExpirationVisitor {
  VisitAction operator()(TimedHandle &entry, bool &remove) const {
    remove = entry.tick();
    if (!remove)
      return Continue;
    unsigned handle = entry.handle;
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, resolved);
    TESObjectREFR *reference = resolved;
    if (reference) {
      reference->TESAudio_ExitAcousticSpaceBound();
      reference->handleRef.release();
    }
    return Continue;
  }
};

// src: small-array visitor and reference-handle expiration callback
void BSTArray_ConditionalRemove_ASpaceRefData(HandleList &list, const ExpirationVisitor &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(
            curr.entry - (list.local ? list.stored : list.heap));
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.local ? list.stored : list.heap, index,
                             source, moved, sizeof(TimedHandle));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(
            curr.entry - (list.local ? list.stored : list.heap));
        if (list.count.size == 1) {
          if (list.local ? list.stored : list.heap)
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.local ? list.stored : list.heap, index,
                               index + 1, remaining, sizeof(TimedHandle));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_ASpaceRefData

// @f4 0x140d131d0  bscore/bstarrayalg.h:197
namespace ns_Find_ASpaceRefData_TESObjectREFR_64 {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace {
class ASpaceRefData {
public:
    RefHandle reference;
    unsigned data;
    bool operator==(const RefHandle& other) const { return reference.value == other.value; }
};
}

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator> class BSTArray;
template<class T, unsigned N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const {
        const void* items = this->capacityAndFlags & 0x80000000u ? this->local : this->heap;
        return static_cast<const T*>(items)[i];
    }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x140d131d0
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> >&,
                       const RefHandle&, unsigned, const ArrayEqualFunctor<ASpaceRefData, RefHandle>&);
}   // namespace ns_Find_ASpaceRefData_TESObjectREFR_64

// @f4 0x140d13230  bscore/bstarrayalg.h:220
struct IdArrayOwner {
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    uint8_t unk10[0x38];
    uint32_t count;
};

uint32_t Find_ASpaceRefData(IdArrayOwner* owner, const uint32_t* id)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = owner->count;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        uint64_t* items = (owner->flags & 0x80000000u)
            ? reinterpret_cast<uint64_t*>(&owner->unk08)
            : reinterpret_cast<uint64_t*>(owner->unk08);
        if (static_cast<uint32_t>(items[index]) == *id)
            found = index;
    }
    return found;
}

// @f4 0x140d13290  bscore/BSTArray.inl:43
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_ctor

// @f4 0x140d13300  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ASpaceRefData_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ASpaceRefData_8_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ASpaceRefData_8_ctor

// @f4 0x140d13340  bscore/BSTArray.inl:155
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_dtor {
// BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_dtor

// @f4 0x140d133a0
namespace ns_BSTSmallArray_ASpaceRefData_8_dtor {
// BSTSmallArray_ASpaceRefData_8_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_ASpaceRefData_8_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTSmallArray_ASpaceRefData_8_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_ASpaceRefData_8_dtor

// @f4 0x140d13480  bscore/BSTArray.inl:731
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_AddUninitialized

// @f4 0x140d134f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Clear {
// BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray {
    void BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Clear

// @f4 0x140d13560  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_DestructItems()
{
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_DestructItems

// @f4 0x140d13570  bscore/BSTArray.inl:865
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetIndex {
// An array that keeps small contents inline (high bit of the header set) and larger ones on the heap.
struct SmallArray {
    uint32_t header;
    uint32_t unk04;
    union {
        void* inlineItems[1];
        void** heapItems;
    };

    void** Begin() { return (header & 0x80000000) ? inlineItems : heapItems; }
};

// BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetIndex: returns the index of an iterator in the array.  src: reasoned name (placeholder kept)
ptrdiff_t BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetIndex(SmallArray* self, void** const* aWhere)
{
    return *aWhere - self->Begin();
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetIndex

// @f4 0x140d135a0  bscore/BSTArray.inl:546
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetLast {
struct Entry;

// An array with inline storage, used when the top flag bit is set.  src: reasoned name
struct List {
    uint32_t flags;
    uint32_t unknown004;
    union {
        Entry** heap;
        Entry* local[8];
    };
    uint32_t count;

    Entry** BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetLast();
};

// Address of the last entry.
Entry** List::BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetLast()
{
    Entry** data = (flags & 0x80000000) ? local : heap;
    return &data[count - 1];
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_GetLast

// @f4 0x140d135c0  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x48)->MoveItems(items, dest, source, count, 0x8);
}

// @f4 0x140d13620  bscore/BSTArray.inl:1040
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x48);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}

// @f4 0x140d136a0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_RemoveAt {
struct ASpaceRefData
{
    uint64_t value;
};

struct Iter
{
    ASpaceRefData* ptr;
    ~Iter() {
}Iter& operator=(const Iter& rhs_) { ptr = (&rhs_.ptr)[0]; return *this; }
    Iter(const Iter& rhs_) : ptr((&rhs_.ptr)[0]) {  }
    Iter() {}
};

void BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Remove(void* array, uint32_t count, uint32_t flag);

struct Array
{
    uint32_t flags; // +0x0
    void* data; // +0x8
    uint8_t pad10[0x38]; // +0x10
    uint32_t count; // +0x48

    Iter RemoveAt(Iter aWhere);
    static __forceinline ASpaceRefData* GetEnd(Iter aWhere);
};

ASpaceRefData* Array::GetEnd(Iter aWhere)
{
    return (&aWhere.ptr)[0];
}

template<class T> inline T QLoad(const T& v) { return v; }

Iter Array::RemoveAt(Iter aWhere)
{
    ASpaceRefData* __restrict end = GetEnd(aWhere);
    auto t1 = (uint8_t*)this;
    ASpaceRefData* data;
    ASpaceRefData* inlineData = (ASpaceRefData*)(t1 + 8);
    if (flags & 0x80000000u)
        data = inlineData;
    else
        data = (ASpaceRefData*)this->data;

    uint32_t n = (uint32_t)(((uint8_t*)end - ((uint8_t*)data)) >> 3);
    BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_Remove(this, n, 1);

    Iter result;
    if (count == 0)
        (&result.ptr)[0] = 0;
    else
    {
        ASpaceRefData* tail;
        if (flags & 0x80000000u)
            tail = inlineData;
        else
            tail = (ASpaceRefData*)this->data;
        result.ptr = tail + n;
    }
    return result;
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_RemoveAt

// @f4 0x140d13720  bscore/BSTArray.inl:1121
namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_RemoveFast_BSTArrayIterator {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace {
class ASpaceRefData {
public:
    RefHandle reference;
    unsigned data;
    bool operator==(const RefHandle& other) const { return reference.value == other.value; }
};
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64> > ASpaceRefArray;
typedef BSTArrayIterator<ASpaceRefData> ASpaceRefIterator;

template<>
// src: PC_PDB_2019 0x140d13720
ASpaceRefIterator ASpaceRefArray::RemoveFast(ASpaceRefIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ASpaceRefData));
    --size;
    return ASpaceRefIterator(*this, index);
}
}   // namespace ns_BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_RemoveFast_BSTArrayIterator

// @f4 0x140d137e0  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x48);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}

// @f4 0x140d13840  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {

template <uint32_t N, uint32_t M>
struct BSUntypedPointerHandle
{
    uint32_t iBits;
};

template <class T, class Untyped>
struct BSPointerHandle
{
    BSPointerHandle() throw() : iBits(0) {}
    uint32_t iBits;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 0x140d13840
template <>
bool BSTArray<RefHandle, BSScrapArrayAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = Allocate(aiNewSize, sizeof(RefHandle));
            else
                ok = Reallocate(aiNewSize, size, 0, 0, sizeof(RefHandle));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x142a9e270  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAcousticSpaceListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAcousticSpaceListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAcousticSpaceListener);
}

// @f4 0x142a9e2a0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAcousticSpaceListener()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9e2b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener

// @f4 0x142a9e2c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener

// @f4 0x142a9e2d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener

// @f4 0x142a9e2e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener

// @f4 0x142a9e2f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener

// @f4 0x142a9e300  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAcousticSpaceListener {
extern float DEG_1_BGSAcousticSpaceListener;
extern float real_41700000;
extern float DEG_15_BGSAcousticSpaceListener;

void init_DEG_15_BGSAcousticSpaceListener()
{
	DEG_15_BGSAcousticSpaceListener = real_41700000 * DEG_1_BGSAcousticSpaceListener;
}
}   // namespace ns_init_DEG_15_BGSAcousticSpaceListener

// @f4 0x142a9e320  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSAcousticSpaceListener;
extern float DEG_1_BGSAcousticSpaceListener;

void init_DEG_1_BGSAcousticSpaceListener()
{
    DEG_1_BGSAcousticSpaceListener = DEG_TO_RAD_BGSAcousticSpaceListener;
}

// @f4 0x142a9e340  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAcousticSpaceListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAcousticSpaceListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAcousticSpaceListener, 0);
}

// @f4 0x142a9e350  game/misc/BGSAcousticSpaceListener.cpp:78
namespace ns_init_SpaceDataLock {
extern int SpaceDataLock_uiLockCount;

void init_SpaceDataLock()
{
    SpaceDataLock_uiLockCount = 0;
}
}   // namespace ns_init_SpaceDataLock

// @f4 0x142a9e360  game/misc/BGSAcousticSpaceListener.cpp:79
namespace ns_init_SpaceStack {
extern unsigned char SpaceStack_iSize[];
void BSTArrayBase_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_SpaceStack();

void init_SpaceStack()
{
    BSTArrayBase_ctor(SpaceStack_iSize);
    atexit_atonexit(atexit_SpaceStack);
}
}   // namespace ns_init_SpaceStack

// @f4 0x142a9e380  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAcousticSpaceListener {
extern float fHk2BSScaleSC_BGSAcousticSpaceListener;
extern float fBS2HkScaleSC_BGSAcousticSpaceListener;

float init_bhkConvert_fBS2HkScaleSC_BGSAcousticSpaceListener()
{
    fBS2HkScaleSC_BGSAcousticSpaceListener = 1.0f / fHk2BSScaleSC_BGSAcousticSpaceListener;
    return 1.0f / fHk2BSScaleSC_BGSAcousticSpaceListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSAcousticSpaceListener

// @f4 0x142a9e3a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAcousticSpaceListener {
extern float DEG_15_BGSAcousticSpaceListener;
extern float fMaxAngleToConsiderForwardC_BGSAcousticSpaceListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAcousticSpaceListener()
{
    fMaxAngleToConsiderForwardC_BGSAcousticSpaceListener = DEG_15_BGSAcousticSpaceListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAcousticSpaceListener

// @f4 0x142a9e3c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSAcousticSpaceListener {
extern float DEG_1_BGSAcousticSpaceListener;
extern float fSmallAngleS_BGSAcousticSpaceListener;

void init_Movement_Constants_fSmallAngleS_BGSAcousticSpaceListener()
{
    fSmallAngleS_BGSAcousticSpaceListener = DEG_1_BGSAcousticSpaceListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSAcousticSpaceListener

// @f4 0x142a9e3e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAcousticSpaceListener {
extern float DEG_1_BGSAcousticSpaceListener;
extern float fSmallAngleSpeedS_BGSAcousticSpaceListener;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAcousticSpaceListener()
{
    fSmallAngleSpeedS_BGSAcousticSpaceListener = DEG_1_BGSAcousticSpaceListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAcousticSpaceListener

// @f4 0x142a9e400  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSAcousticSpaceListener;
extern float vBS2HkScaleSC_BGSAcousticSpaceListener;
extern float vBS2HkScaleSC_m128_f32_1_BGSAcousticSpaceListener;
extern float vBS2HkScaleSC_m128_f32_2_BGSAcousticSpaceListener;

void init_bhkConvert_vBS2HkScaleSC_BGSAcousticSpaceListener()
{
	vBS2HkScaleSC_BGSAcousticSpaceListener = fBS2HkScaleSC_BGSAcousticSpaceListener;
	vBS2HkScaleSC_m128_f32_1_BGSAcousticSpaceListener = fBS2HkScaleSC_BGSAcousticSpaceListener;
	vBS2HkScaleSC_m128_f32_2_BGSAcousticSpaceListener = fBS2HkScaleSC_BGSAcousticSpaceListener;
}

// @f4 0x142a9e430  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAcousticSpaceListener {
extern float fHk2BSScaleSC_BGSAcousticSpaceListener;
extern float vHk2BSScaleSC_BGSAcousticSpaceListener;
extern float vHk2BSScaleSC_m128_f32_1_BGSAcousticSpaceListener;
extern float vHk2BSScaleSC_m128_f32_2_BGSAcousticSpaceListener;

void init_bhkConvert_vHk2BSScaleSC_BGSAcousticSpaceListener()
{
	vHk2BSScaleSC_BGSAcousticSpaceListener = fHk2BSScaleSC_BGSAcousticSpaceListener;
	vHk2BSScaleSC_m128_f32_1_BGSAcousticSpaceListener = fHk2BSScaleSC_BGSAcousticSpaceListener;
	vHk2BSScaleSC_m128_f32_2_BGSAcousticSpaceListener = fHk2BSScaleSC_BGSAcousticSpaceListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAcousticSpaceListener

// @f4 0x142bd8d10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAcousticSpaceListener {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAcousticSpaceListener()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAcousticSpaceListener

// @f4 0x142bd8d70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAcousticSpaceListener

// @f4 0x142bd8d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAcousticSpaceListener

// @f4 0x142bd8d90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAcousticSpaceListener

// @f4 0x142bd8da0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAcousticSpaceListener

// @f4 0x142bd8db0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAcousticSpaceListener

// @f4 0x142bd8dc0
extern uint32_t SpaceStack;
extern uint64_t SpaceStack_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t SpaceStack_iSize;

void BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_SpaceStack()
{
    if ((SpaceStack & 0x80000000u) != 0 || SpaceStack_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_ASpaceRefData_BSTSmallArrayHeapAllocator_64_DestructItems(&SpaceStack, 0, SpaceStack_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&SpaceStack);
        SpaceStack_iSize = 0;
    }
    BSTArrayBase_dtor(&SpaceStack_iSize);
}
