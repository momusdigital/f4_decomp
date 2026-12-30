// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/NodeQueue.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTMessageQueue.h"
#include "fields/IOManager.h"
#include "types/HolotapeDataManager.h"
#include "types/MenuTopicManager.h"
#include "types/MultiActivateManager.h"
#include "types/UISaveLoadManager.h"
#include "types/VATS.h"
#include "types/ActorMediator.h"
#include "types/BGSImpactManager.h"
#include "types/BGSStoryManager.h"
#include "types/BGSStoryTeller.h"
#include "types/BSPathEventManager.h"
#include "types/FOCollisionListener.h"
#include "types/FlatScreenModel.h"
#include "types/HUDScreenModel.h"
#include "types/RangeFollowerInfo.h"
#include "types/RangeLeaderInfo.h"
#include "types/ScrapHeap.h"
#include "types/BSPackedTask.h"
#include "Setting.h"
#include "types/TESSleepStartEvent.h"
#include "types/PositionPlayerEvent.h"
#include "types/BSCullingProcess.h"
#include "types/BSSceneGraph.h"
#include "types/FileFinder.h"
#include "types/BSAudioCallbacks.h"
#include "types/BSFadeNode.h"
#include "types/PlayerSleepWaitMovementControllerAdapter.h"
#include "enums/BSEventNotifyControl.h"
#include "types/MovementAvoidBoxResultSignal.h"

// @f4 0x140d4aed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MainStatus {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMainStatus_StageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_MainStatus

// @f4 0x140d4af10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_float_BSPointerHandle_Actor {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_float_BSPointerHandle_Actor

// @f4 0x140d4af50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTPoint2 {
struct BSTPoint2IntBSTPointDefaultOpsInt;  // BSTPoint2<int,BSTPointDefaultOps<int>>
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTPoint2<int,BSTPointDefaultOps<int>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTPoint2

// @f4 0x140d4af90  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:1110
namespace ns_BSFlattenedBoneTree_AdjustBonesWorldTranslate {
struct NiPoint3 {
    float x, y, z;
    void Add(const float* d) {
        x += d[0];
        y += d[1];
        z += d[2];
    }
};

struct FlattenedBone {
    char pad[0x70];
    NiPoint3 World_m_Translate;
    char pad2[0xa0 - 0x7c];
};

struct BSFlattenedBoneTree {
    char pad[0x140];
    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;

    void BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta);
};

void BSFlattenedBoneTree::BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* arTrans) {
    for (int i = 0; i < iBoneCount; ++i) {
        FlattenedBone* e = &pBoneA[i];
        e->World_m_Translate.Add(arTrans);
    }
}
}   // namespace ns_BSFlattenedBoneTree_AdjustBonesWorldTranslate

// @f4 0x140d4b000  bscore/win32/bscoreutils_win32.inl:397
namespace ns_BSCopyFile {
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char*, const char*, int);

// src: PC_PDB_2019 0x140d4b000
int BSCopyFile(const char* apExistingFileNameC, const char* apNewFileNameC, int abFailIfExists)
{
    return CopyFileA(apExistingFileNameC, apNewFileNameC, abFailIfExists);
}
}   // namespace ns_BSCopyFile

// @f4 0x140d4b010  bscore/win32/bscoreutils_win32.inl:916
namespace ns_BSFindWindow {
struct HWND__;
extern "C" __declspec(dllimport) HWND__* __stdcall FindWindowA(const char*, const char*);

// src: PC_PDB_2019 0x140d4b010
HWND__* BSFindWindow(const char* apClassNameC, const char* apWindowNameC)
{
    return FindWindowA(apClassNameC, apWindowNameC);
}
}   // namespace ns_BSFindWindow

// @f4 0x140d4b020  bscore/win32/bscoreutils_win32.inl:898
namespace ns_BSGetDriveType {
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);

// src: reasoned from GetDriveTypeA and PC_PDB_2019 BSGetDriveType
unsigned int BSGetDriveTypeA(const char* apRootPathNameC)
{
    return GetDriveTypeA(apRootPathNameC);
}
}   // namespace ns_BSGetDriveType

// @f4 0x140d4b030  bscore/win32/bscoreutils_win32.inl:1017
namespace ns_BSGetLogicalDriveStrings {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);

// src: PC_PDB_2019 0x140d4b030
unsigned long BSGetLogicalDriveStrings(unsigned long auiBufferLength, char* apBuffer)
{
    return GetLogicalDriveStringsA(auiBufferLength, apBuffer);
}
}   // namespace ns_BSGetLogicalDriveStrings

// @f4 0x140d4b040  bscore/win32/bscoreutils_win32.inl:140
namespace ns_BSIsDebuggerPresent {
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);

// Returns whether a debugger is attached.
bool BSIsDebuggerPresent()
{
    return IsDebuggerPresent() == 1;
}
}   // namespace ns_BSIsDebuggerPresent

// @f4 0x140d4b070  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_float_TESObjectREFR {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BSPointerHandle(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_float_TESObjectREFR

// @f4 0x140d4b0e0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSPointerHandle_Actor {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSPointerHandle_Actor

// @f4 0x140d4b150  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent {
extern "C" {
    void __fastcall BSFixedStringCS_ctor_2(void* dst, const void* src); // BSFixedStringCS copy ctor
    void __fastcall BSFixedStringCS_dtor(void* s); // BSFixedStringCS dtor
    void* __fastcall BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void* mem, void* arg); // EventSource<HUDSubtitleDisplayEvent> ctor
    void __fastcall BSTEventSource_HUDSubtitleDisplayEvent_Notify(void* src, const void* ev); // Notify

    extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
    extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
    extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent[];
}

struct BSFixedStringCS {
    const char* data;
    inline BSFixedStringCS(const BSFixedStringCS& o) { BSFixedStringCS_ctor_2(this, &o); }
    inline ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct SubtitleData {
    BSFixedStringCS s1;
    BSFixedStringCS s2;
};

struct OptionalSubtitle {
    uint8_t buf[sizeof(SubtitleData)];
    bool bSet;
    uint8_t unk[7];

    inline SubtitleData* ptr() { return reinterpret_cast<SubtitleData*>(buf); }
    inline ~OptionalSubtitle() {
        if (bSet) {
            ptr()->~SubtitleData();
        }
    }
};

struct SubtitleSource {
    uint64_t unk0;
    SubtitleData m_08;
    uint8_t m_18;
    uint8_t unk1[7];
    BSSpinLock m_20;

    inline void* GetEventSource() {
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent) {
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        }
        return BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
    }

    void BroadcastEvent();
};

// src: PC_PDB_2019 0x140d4b150
void SubtitleSource::BroadcastEvent() {
    BSAutoLock<BSSpinLock> guard(m_20);
    if (m_18) {
        OptionalSubtitle ev;
        ev.bSet = false;
        new (ev.ptr()) SubtitleData(m_08);
        ev.bSet = true;
        void* src = GetEventSource();
        BSTEventSource_HUDSubtitleDisplayEvent_Notify(static_cast<uint8_t*>(src) + 0x10, &ev);
    } else {
        OptionalSubtitle ev;
        ev.bSet = false;
        void* src = GetEventSource();
        BSTEventSource_HUDSubtitleDisplayEvent_Notify(static_cast<uint8_t*>(src) + 0x10, &ev);
    }
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent

// @f4 0x140d4b2c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ActorEquipManagerEvent {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ActorEquipManagerEvent

// @f4 0x140d4b2f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMainStatus_StageEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b320  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InputEnableLayerDestroyedEvent {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InputEnableLayerDestroyedEvent

// @f4 0x140d4b350  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOtherEventEnabledEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUserEventEnabledEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b3b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_float_BSPointerHandle_Actor {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_float_BSPointerHandle_Actor

// @f4 0x140d4b3e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MovementControllerActiveSetDescription_Description {

struct Pair
{
	BSFixedString_dtor_ first;      // 0x00
	BSFixedString_dtor_ second;     // 0x08
	char pad[0x10];
};

// Heap block or inline storage for 8 elements (bit 31 of the capacity word = inline).
struct SmallAllocator
{
	void* GetData() { return (capacity >> 31) ? (void*)&storage : storage.heap; }

	uint32_t capacity;                      // 0x00
	uint32_t pad04;
	union {
		void* heap;                         // 0x08
		char local[0x100];
	} storage;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator* self) throw();

template <class T>
struct SmallArray : public SmallAllocator, public BSTArrayBase
{
	T* data() { return (T*)GetData(); }
	void BSTArray_Clear_MovementControllerActiveSetDescription_Description(bool freeStorage);
};

template <class T>
void SmallArray<T>::BSTArray_Clear_MovementControllerActiveSetDescription_Description(bool abFreeMemory)
{
	if (data())
	{
		uint32_t count = size;
		T* items = data();
		for (uint32_t i = 0; i < count; ++i)
			items[i].~T();
		if (abFreeMemory)
			BSTSmallArrayHeapAllocatorCore_Deallocate(this);
		size = 0;
	}
}

template struct SmallArray<Pair>;
}   // namespace ns_BSTArray_Clear_MovementControllerActiveSetDescription_Description

// @f4 0x140d4b500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedStringCS_dtor(void* member);

struct Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x18];
    ~Elem() { BSFixedStringCS_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedStringCS_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b570  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_Clear {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_Manager_TransientRefDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b5a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_Explosion {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Explosion

// @f4 0x140d4b5d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTPoint2 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTPoint2(bool enable);
};

void NiCamera::BSTArray_Clear_BSTPoint2(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTPoint2

// @f4 0x140d4b600  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSInputEnableLayer {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint32_t BSInputEnableLayer_DecRef(uint64_t);

void BSTArray_Clear_BSInputEnableLayer(int64_t *self,char abFreeMemory)
{
  int64_t value1;
  int value2;
  int64_t *value3;
  uint64_t value4;

  value3 = (int64_t *)*self;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value4 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *value3;
        if ((value1 != 0) && (value2 = BSInputEnableLayer_DecRef((uint64_t)(value1)), value2 == 0)) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
          }
          MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
        }
        value3 = value3 + 1;
        value4 = value4 - 1;
      } while (value4 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_BSInputEnableLayer

// @f4 0x140d4b6b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Clear {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x8];
    ~Elem() { BSFixedString_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x100];
    };
    uint32_t size;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool abFreeMemory) {
    if (Data()) {
        uint32_t n = size;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Clear

// @f4 0x140d4b740  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear {
struct SmallArray
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_dtor_* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x48 - 0x10];
    uint32_t size;                  // 0x48

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear(bool freeMemory) throw();
};

void SmallArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear(bool abFreeMemory) throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_dtor_* first = local ? (BSFixedString_dtor_*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        BSFixedString_dtor_* it = local ? (BSFixedString_dtor_*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_dtor_();
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear

// @f4 0x140d4b7c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value1 = *self + 0x10;
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b840  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_Clear {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEnableManager_EnableLayerArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b870  bscore/bsthashmap.h:283
namespace ns_BSTHashMapBase_Clear_BSFixedString {
// src: reasoned name — releases the embedded block and frees the tracked node list.
// Stand-in for a node of the linked list owned by the block.
struct DisposeNode {
    char reserved[0x40];
    DisposeNode* next;   // +0x40
};

// Stand-in for the block embedded in the owner at offset +8.
struct DisposeBlock {
    uint32_t count;          // +0
    uint32_t reserved04;
    void* recycler;          // +8, in/out pointer consumed by the release helper
    DisposeNode* head;       // +0x10, head of the node list
};

struct DisposeOwner {
    uint32_t reserved0;
    DisposeBlock block;      // +8
};

void BSTBTreePolicy_ClearNode_Setting(void* context, void** inOut, void* state, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(void* context, void* node);

void ReleaseDisposeBlock(DisposeOwner* owner, bool flag)
{
    DisposeBlock* block = &owner->block;
    uint32_t state;
    BSTBTreePolicy_ClearNode_Setting(block, &block->recycler, &state, flag);
    if (flag) {
        DisposeNode* node = block->head;
        while (node) {
            DisposeNode* old = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(block, old);
        }
    }
    block->count = 0;
}
}   // namespace ns_BSTHashMapBase_Clear_BSFixedString

// @f4 0x140d4b8e0  bscore/bstlist.inl:970
namespace ns_BSTList_Clear_BGSImpactManager {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTList_Clear_BGSImpactManager(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace ns_BSTList_Clear_BGSImpactManager

// @f4 0x140d4b960  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_float_TESObjectREFR {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear_float_TESObjectREFR(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_float_TESObjectREFR

// @f4 0x140d4bab0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPointerHandle_Actor {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BSPointerHandle_Actor(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSPointerHandle_Actor

// @f4 0x140d4bc00  bsmain/Setting.h:584
namespace ns_SettingCollectionMap_Setting_Clear {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    uint8_t m120;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x20];
    uint32_t m68;
};

void BSTBTreePolicy_ClearNode_Setting(Object2*, void*, void*, int);
void BSFixedString_dtor(Object3*);

void SettingCollectionMap_Setting_Clear(Object* apArg1)
{
    void* allocatorUD;
    Object2* tree = (Object2*)((uint8_t*)apArg1 + 0x120);
    Object3* root = tree->m8;
    if (root != 0)
    {
        uint32_t count = root->m68;
        if (count != 0)
        {
            void** child = (void**)((uint8_t*)root + 0x40);
            Object3* key = root;
            do
            {
                BSTBTreePolicy_ClearNode_Setting(tree, child, &allocatorUD, 0);
                BSFixedString_dtor(key);
                key = (Object3*)((uint8_t*)key + 0x10);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_Setting(tree, child, &allocatorUD, 0);
        }
        root->m40 = tree->m10;
        root->m68 = 0;
        tree->m10 = root;
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
    else
    {
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
}
}   // namespace ns_SettingCollectionMap_Setting_Clear

// @f4 0x140d4bcd0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_float_BSPointerHandle {
// BSTObjectArena_ClearFront_BSTTuple_float: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BSTTuple_float(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BSTTuple_float(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_float_BSPointerHandle

// @f4 0x140d4bd60  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSPointerHandle_Actor {
struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool abFreeMemory)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSPointerHandle_Actor

// @f4 0x140d4be80  bssystem/FileFinder.h:160

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* FileFinder_pFinder;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*);

void FileFinder::Close()
{
    void* value = FileFinder_pFinder;
    if (value != 0) {
        FileFinder_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
}


// @f4 0x140d4bfb0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create {
// src: PC_PDB_2019 0x140d4bfb0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create: builds the range-formations singleton in its
// static buffer (a lock and two empty handle-keyed maps) and records it as the instance.

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    volatile int iWriterThread;
    volatile int iLockCount;
};

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    explicit BSTHashMap(const uint32_t* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    Entry* pEntries;

};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static T* Create();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM
{
    static T* pSingleton;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_RangeFollowerInfo;  // deadbeef sentinel
extern const uint32_t BSTScatterTableKernel_deadbeef_RangeLeaderInfo;  // deadbeef sentinel


class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t pad00;
    BSReadWriteLock MapsLock;
    BSTHashMap<uint32_t, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<uint32_t, RangeLeaderInfo*> LeaderInfoMap;

    BGSRangeFormationsSingleton() : FollowerInfoMap(&BSTScatterTableKernel_deadbeef_RangeFollowerInfo), LeaderInfoMap(&BSTScatterTableKernel_deadbeef_RangeLeaderInfo) {}
};

extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSRangeFormationsSingleton[sizeof(BGSRangeFormationsSingleton)];  // cBuffer
extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;  // pinstanceS

template <>
BGSRangeFormationsSingleton* BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create()
{
    BGSRangeFormationsSingleton* pSingleton = (BGSRangeFormationsSingleton*)BSTSingletonSDMOpStaticBuffer_cBuffer_BGSRangeFormationsSingleton;
    BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = pSingleton;
    new (pSingleton) BGSRangeFormationsSingleton;
    return pSingleton;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create

// @f4 0x140d4c030  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main[];
extern unsigned char cBuffer_24_Main[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Create()
{
    BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_Main);
    BSTArrayBase_ctor(cBuffer_24_Main);
    return BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Create

// @f4 0x140d4c240  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Explosion_Manager_QBuffer_cBuffer[];
union LockStorage {
    volatile uint64_t whole;
    volatile uint32_t parts[2];
};
extern LockStorage cBuffer_4_Main;
extern volatile uint32_t cBuffer_8_Main_2;
extern unsigned char cBuffer_16_Main[];
extern unsigned char cBuffer_32_Main[];
extern unsigned char cBuffer_40_Main[];
extern unsigned char cBuffer_56_Main[];
extern volatile void* BSTSingletonSDMBase_pinstanceS_Explosion;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create(void)
{
    uint8_t* buffer = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_QBuffer_cBuffer;
    cBuffer_4_Main.parts[0] = 0;
    BSTSingletonSDMBase_pinstanceS_Explosion = buffer;
    cBuffer_8_Main_2 = 0;
    (void)cBuffer_4_Main.whole;
    BSTArrayHeapAllocator_ctor(cBuffer_16_Main);
    BSTArrayBase_ctor(cBuffer_32_Main);
    BSTArrayHeapAllocator_ctor(cBuffer_40_Main);
    BSTArrayBase_ctor(cBuffer_56_Main);
    return buffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create

// @f4 0x140d4c2b0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_3[];
extern unsigned char cBuffer_24_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_Hazard;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Create()
{
    BSTSingletonSDMBase_pinstanceS_Hazard = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_Main_3);
    BSTArrayBase_ctor(cBuffer_24_Main_2);
    return BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Create

// @f4 0x140d4c400  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Create {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int cBuffer_32_Main_2;
extern unsigned char BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_4[];
extern unsigned char cBuffer_24_Main_3[];
extern unsigned char cBuffer_40_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_SubtitleManager_Create()
{
    BSTSingletonSDMBase_pinstanceS_SubtitleManager = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    BSTArrayHeapAllocator_ctor(cBuffer_8_Main_4);
    BSTArrayBase_ctor(cBuffer_24_Main_3);
    cBuffer_32_Main_2 = BSUntypedPointerHandle_21_5_hNull;
    BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(cBuffer_40_Main_2);
    return BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Create

// @f4 0x140d4c490  shared/distantterrain/BGSTerrainManager.h:76
namespace ns_BGSTerrainManager_DeallocateStaticNodes {
// A reference-counted engine object: the vtable, then the shared count.
// src: reasoned name (??_7NiRefObject@@6B@: deleting destructor, DeleteThis)
struct NiRefObject {
    virtual void Unknown0();
    virtual void Release();
    long refCount;  // 0x08
};

// The module singletons cleared at shutdown.  src: reasoned name
extern "C" NiRefObject* BGSTerrainManager_spTreeNode;
extern "C" NiRefObject* BGSTerrainManager_spLODLandRoot;
extern "C" NiRefObject* BGSTerrainManager_spLODObjectRoot;
extern "C" NiRefObject* BGSTerrainManager_spWaterNode;

// Drops the global's reference and clears the slot.  src: reasoned name
static inline void ReleaseSlot(NiRefObject*& slot)
{
    NiRefObject* object = slot;
    if (object != NULL) {
        slot = NULL;
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}

void BGSTerrainManager_DeallocateStaticNodes()
{
    ReleaseSlot(BGSTerrainManager_spTreeNode);
    ReleaseSlot(BGSTerrainManager_spLODLandRoot);
    ReleaseSlot(BGSTerrainManager_spLODObjectRoot);
    ReleaseSlot(BGSTerrainManager_spWaterNode);
}
}   // namespace ns_BGSTerrainManager_DeallocateStaticNodes

// @f4 0x140d4c530  shared/sky/Sky.h:441
namespace ns_Sky_DeleteInstance {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Sky {virtual ~Sky();};extern Sky* Sky_pInstance;
void Sky_DeleteInstance(){delete Sky_pInstance;Sky_pInstance=0;}
}   // namespace ns_Sky_DeleteInstance

// @f4 0x140d4c570  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_ActorEquipManager_Destroy {
extern "C" void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_ActorEquipManager_Destroy(void* apPtr)
{

    BSTEventSource_ActorEquipManagerEvent_Event_dtor((uint8_t*)apPtr + 8);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_ActorEquipManager_Destroy

// @f4 0x140d4c630  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Destroy {
void BSTScatterTableBase_dtor_RangeFollowerInfo(char*);
void BSTScatterTableBase_dtor_RangeLeaderInfo(char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Destroy(char* apPtr)
{
    BSTScatterTableBase_dtor_RangeLeaderInfo((apPtr + 0x48));
    BSTScatterTableBase_dtor_RangeFollowerInfo((apPtr + 0x18));
    BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Destroy

// @f4 0x140d4c660  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Destroy {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

struct SubObj {
    BSTArrayHeapAllocator alloc;     // 0x00
    uint32_t lock;                   // 0x10
};

struct BGSSceneFillerSingleton {
    char pad0[8];                    // 0x00
    SubObj SceneFillers;                      // 0x08
};

void BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Destroy(BGSSceneFillerSingleton* apPtr) {
    SubObj* s = &apPtr->SceneFillers;
    if (s->alloc.data != nullptr) {
        s->alloc.Deallocate();
        s->lock = 0;
    }
    BSTArrayBase_dtor(&s->lock);
    BSTArrayHeapAllocator_dtor(&s->alloc);
    BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_Destroy

// @f4 0x140d4c870  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_Destroy {
extern "C" void BSTEventSource_LooksMenuEvent_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_Destroy(void* apPtr)
{

    BSTEventSource_LooksMenuEvent_dtor((uint8_t*)apPtr + 8);
    BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_Destroy

// @f4 0x140d4c8b0  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Destroy {
// Resets the array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Global array pointer cleared when the array is released.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_Hazard;

// Heap array of pointers.  src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Object holding the array at +8.  src: reasoned name
struct Manager {
    char pad000[8];
    PointerArray listData;     // +8
};

// Releases the object's array and clears the global.  src: reasoned name
void BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Destroy(Manager* apPtr)
{
    PointerArray* array = &apPtr->listData;
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
    BSTSingletonSDMBase_pinstanceS_Hazard = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Hazard_Manager_Destroy

// @f4 0x140d4c900  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy {
// BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy: tears down the given object, the one BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Manager
{
    uint8_t unknown000[0x8];
    HeapArray listData;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy(Manager* apPtr)
{
    apPtr->~Manager();
    BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_NonActorMagicCaster_Manager_Destroy

// @f4 0x140d4ca50  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Destroy {
struct SubtitleEntry;

struct SubtitleArray
{
    SubtitleEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct SubtitleDisplayEventSource
{
    const void* dispatch;
};

struct SubtitleManager
{
    const void* dispatch;
    SubtitleArray subtitles;
    void* displayContext;
    SubtitleDisplayEventSource displayEvents;
};

extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(SubtitleDisplayEventSource* events);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(SubtitleArray* subtitles);

void BSTSingletonSDMOpStaticBuffer_SubtitleManager_Destroy(SubtitleManager* apPtr)
{
    BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(&apPtr->displayEvents);
    BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(&apPtr->subtitles);
    BSTSingletonSDMBase_pinstanceS_SubtitleManager = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_SubtitleManager_Destroy

// @f4 0x140d4cb00  bscore/bstlist.inl:1077
namespace ns_BSTList_DestroyList_BGSImpactManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_BGSImpactManager(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BSTList_DestroyList_BGSImpactManager

// @f4 0x140d4cbb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MovementControllerActiveSetDescription_Description_256 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cbb0
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_MovementControllerActiveSetDescription_Description_256

// @f4 0x140d4cc10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MovementControllerActiveSetDescription_Description_1024 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cc10
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_MovementControllerActiveSetDescription_Description_1024

// @f4 0x140d4cc70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems {
void BSFixedStringCS_dtor(void* str); // destroys a fixed string

// src: reasoned (a 32-byte entry named at 0x08)
struct Entry
{
    uint64_t key;     // 0x00
    uint8_t  name[8]; // 0x08
    uint64_t unk10[2];
};

// src: reasoned
struct EntryArray
{
    void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems(uint32_t start, uint32_t count);

    Entry* data; // 0x00
};

// Destroys the names of count entries from the start index.
void EntryArray::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++entry)
    {
        BSFixedStringCS_dtor(entry->name);
    }
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x140d4cce0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSInputEnableLayer {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSInputEnableLayer {
public:
    unsigned DecRef();

    static void operator delete(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <class T, class Allocator>
// src: PC_PDB_2019 0x140d4cce0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>,
                       BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_DestructItems_BSInputEnableLayer

// @f4 0x140d4cd60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = aiStartIndex;
    BSFixedString* item = &base[index];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_DestructItems

// @f4 0x140d4cdb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = aiStartIndex;
    BSFixedString* item = &base[index];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_DestructItems

// @f4 0x140d4ce00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_DestructItems {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class HelpMessageManager {
public:
    class Data {
        unsigned char prefix[8];
        BSFixedString firstString;
        BSFixedString secondString;
        BSFixedString thirdString;
        unsigned char suffix[32];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4ce00
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef HelpMessageManager::Data Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_DestructItems

// @f4 0x140d4ce70  bsaudio/bsaudiodefines.h:46

// Same code as 0x140043a30 (matched). Original name unknown.

void BSAudioCallbacks::DoNothingPostProcessFunc()
{
}


// @f4 0x140d4ce80  bssystem/BSTMessageQueue.h:85
namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPop {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 6 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_BSPackedTask_DoTryPop(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPop

// @f4 0x140d4ce90  bssystem/BSTMessageQueue.h:655
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPop {


struct BSPackedTaskNode
{
    BSPackedTaskNode* next;  // 00
    BSPackedTask value;      // 08
};


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    BSSpinLock lock;  // 08
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    ScrapHeap* scrapHeap;     // 10
    BSPackedTaskNode* head;   // 18
};

// Takes the first queued task, if any, and returns its node to the scrap heap.
// src: RTTI (vtable slot 6 of BSTCommonScrapHeapMessageQueue<BSPackedTask>); DoTryPop is a reasoned name, the
// non-locking pop that TryPop forwards to.
template <>
bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask& aMessage)
{
    BSPackedTaskNode* node = head;
    if (node) {
        aMessage = node->value;
        head = node->next;
        scrapHeap->Deallocate(node);
        return true;
    }
    return false;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPop

// @f4 0x140d4cf50  bssystem/BSTMessageQueue.h:84
namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPush {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 5 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_BSPackedTask_DoTryPush(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_DoTryPush

// @f4 0x140d4cf60  bssystem/BSTMessageQueue.h:630
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPush {
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t size, uint32_t align);
extern "C" void* memset_2(void* dst, int val, size_t size);

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Node {
    Node* next;
    uint8_t data[0x80];
};

extern "C" bool BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPush(Cls* self, const void* aMessage)
{
    Node* node = static_cast<Node*>(ScrapHeap_Allocate(self->unk10, 0x88, 8));
    if (node != nullptr) {
        node->next = nullptr;
        memset_2(node->data, 0, 0x80);
    }
    memcpy(node->data, aMessage, 0x80);
    if (self->unk18 == nullptr) {
        self->unk20 = &self->unk18;
    }
    void** tail = static_cast<void**>(self->unk20);
    *tail = node;
    node->next = nullptr;
    self->unk20 = node;
    return true;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_DoTryPush

// @f4 0x140d4d110  bsmain/BSParticleSystemManager.h:93
namespace ns_BSParticleSystemManager_FreeMasterParticleSystemManager {
class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement((long*)&m_uiRefCount) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;                  // 0x08
};

extern NiAVObject* BSParticleSystemManager_spInstance;

void NiAVObject_AttachParent(NiAVObject* object, void* arg);

void BSParticleSystemManager_FreeMasterParticleSystemManager()
{
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    NiAVObject* old = BSParticleSystemManager_spInstance;
    if (old)
    {
        BSParticleSystemManager_spInstance = 0;
        old->DecRef();
    }
}
}   // namespace ns_BSParticleSystemManager_FreeMasterParticleSystemManager

// @f4 0x140d4d170  game/misc/Main.cpp:1015
namespace ns_MainCullingCamera_GetCamera {
extern "C" void* Main_spWorldRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* MainCullingCamera_GetCamera() { return ((Obj*)Main_spWorldRoot)->m_v; }
}   // namespace ns_MainCullingCamera_GetCamera

// @f4 0x140d4d180  shared/misc/ScreenSplatter.h:137
namespace ns_ScreenSplatter_GetCamera {
class NiCamera;
extern void* ScreenSplatter_spCamera;

void* ScreenSplatter_GetCamera()
{
    return ScreenSplatter_spCamera;
}
}   // namespace ns_ScreenSplatter_GetCamera

// @f4 0x140d4d190  bspathfinding/BSPathingRequest.h:161
    struct BSPathingRequest { char m_pad[1];
    BSPathingRequest* GetCenter();
};
BSPathingRequest* BSPathingRequest::GetCenter() { return (BSPathingRequest*)(this + 0xa0); }

// @f4 0x140d4d1a0  shared/sky/Sun.h:102
namespace ns_Sun_GetCloudSunLight {
struct Sun {
    uint64_t unk00;
    uint64_t spRoot;
    uint64_t spSunBaseNode;
    uint64_t spSunGlareNode;
    uint64_t spSunBase;
    uint64_t spSunQuery;
    uint64_t spSunGlare;
    uint64_t spLight;
    uint8_t unk40;
    void* GetCloudSunLight();
};

void* Sun::GetCloudSunLight() {
    return &unk40;
}
}   // namespace ns_Sun_GetCloudSunLight

// @f4 0x140d4d1b0  bsmain/BSSceneGraph.h:78

BSCullingProcess* BSSceneGraph::GetCullingProcess() { return pCuller; }

// @f4 0x140d4d1c0  shared/tesforms/world/TESImageSpaceModifier.h:383
namespace ns_TESImageSpaceModifier_GetEnable {
extern uint8_t TESImageSpaceModifier_bEnable;

uint32_t TESImageSpaceModifier_GetEnable()
{
    return TESImageSpaceModifier_bEnable;
}
}   // namespace ns_TESImageSpaceModifier_GetEnable

// @f4 0x140d4d1d0  game/misc/Main.h:309
namespace ns_Main_GetFreezeNextFrame {
struct Main {
    uint64_t unk00;
    uint64_t sortedVisibleHighActorsA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t bFreezeTime;
    uint8_t bFreezeNextFrame;
    unsigned int GetFreezeNextFrame();
};

unsigned int Main::GetFreezeNextFrame() {
    return bFreezeNextFrame;
}
}   // namespace ns_Main_GetFreezeNextFrame

// @f4 0x140d4d1e0  shared/animation/IAnimationGraphManagerHolder.h:77
namespace ns_IAnimationGraphManagerHolder_GetGraphVariable_uint {
struct IAnimationGraphManagerHolder;

struct IAnimationGraphManagerHolder
{
    virtual void vf0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void vf16();
    virtual void vf17();
    void GetGraphVariable();
};


void IAnimationGraphManagerHolder::GetGraphVariable()
{
    vf17();
}
}   // namespace ns_IAnimationGraphManagerHolder_GetGraphVariable_uint

// @f4 0x140d4d1f0  bsmain/IOManager.h:319
namespace ns_IOManager_GetPaused {
// movzx eax, byte ptr [rcx + 0x1438]. // src: reasoned name

unsigned char IOManager_GetPaused(void* self, void* a2)
{
    return *(unsigned char *)&((fields::IOManager *)self)->bTasksPaused;
}
}   // namespace ns_IOManager_GetPaused

// @f4 0x140d4d200  bsmenu/MenuCursor.h:59
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t MenuCursor_GetShouldForceOSCursor(char* self)
{
    uint8_t value1 = *((self + 0x54));
    *((self + 0x54)) = 0x0;
    return value1;
}

// @f4 0x140d4d210  shared/tesforms/world/TESObjectCELL.h:701
// TESObjectCELL_GetSkyLightShadows: tests two status bits packed into the 16-bit word at offset 0x40.
// src: reasoned name (the word holds flag bits 8 and 11 of the object's status).
bool TESObjectCELL_GetSkyLightShadows(const void* object) {
    uint16_t flags = *reinterpret_cast<const uint16_t*>(
        static_cast<const char*>(object) + 0x40);

    uint8_t first = static_cast<uint8_t>(flags >> 8);
    uint8_t second = static_cast<uint8_t>(flags >> 11);
    return (first & 1) && (second & 1);
}

// @f4 0x140d4d230  shared/sky/Sun.h:110
struct Sun {
    uint64_t unk00;
    uint64_t spRoot;
    uint64_t spSunBaseNode;
    uint64_t spSunGlareNode;
    uint64_t spSunBase;
    uint8_t unk28;
    void* GetSunQueryGeo();
};

void* Sun::GetSunQueryGeo() {
    return &unk28;
}

// @f4 0x140d4d270  bsshader/BSFadeNode.h:233

extern unsigned int BSFadeNode_iFadeCounter;
void BSFadeNode::IncFadeCounter()
{
    ++BSFadeNode_iFadeCounter;
}


// @f4 0x140d4d280  bssystem/BSSearchPath.h:62
namespace ns_BSSearchPath_InitCallback {
extern char BSSearchPath_GetBSSearchPath[];
extern char* NiSearchPath_spSearchPathCreateCallback;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSSearchPath_InitCallback()
{
    NiSearchPath_spSearchPathCreateCallback = BSSearchPath_GetBSSearchPath;
}
}   // namespace ns_BSSearchPath_InitCallback

// @f4 0x140d4d290  bsmain/Setting.h:1137
namespace ns_SettingT_RegSettingCollection_InitCollection {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void* SettingT_RegSettingCollection_pCollection;
extern "C" uint8_t RegSettingCollection_vftable[];

struct RegSettingCollection {
    void* vftable;
    uint8_t unk08;
    uint8_t unk09[0x107];
    void* pHandle;
    Setting* SettingsA_m_item;
    void* SettingsA_m_pkNext;
};

extern "C" void SettingT_RegSettingCollection_InitCollection()
{
    if (SettingT_RegSettingCollection_pCollection != nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    RegSettingCollection* obj = static_cast<RegSettingCollection*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x128, false, false));
    if (obj != nullptr) {
        obj->pHandle = nullptr;
        obj->unk08 = 0;
        obj->SettingsA_m_item = nullptr;
        obj->SettingsA_m_pkNext = nullptr;
        obj->vftable = RegSettingCollection_vftable;
        SettingT_RegSettingCollection_pCollection = obj;
    } else {
        SettingT_RegSettingCollection_pCollection = nullptr;
    }
}
}   // namespace ns_SettingT_RegSettingCollection_InitCollection

// @f4 0x140d4d320  bsmain/bspointerhandlemanager.h:124
namespace ns_BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM {
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
void memset_2(uint64_t, uint64_t, uint64_t);

void BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM(void)

{
  uint32_t value1;
  uint32_t value2;
  uint32_t *destination3;

  BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead = 0;
  memset_2((uint64_t)(reinterpret_cast<uintptr_t>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries)),(uint64_t)(0),(uint64_t)(0x2000000));
  destination3 = (uint32_t *)reinterpret_cast<uintptr_t>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries);
  value2 = 0;
  do {
    value1 = value2 + 1;
    if (value1 < 0x200000) {
      value2 = value1;
    }
    *destination3 = *destination3 & 0xffe00000;
    *destination3 = *destination3 | value2 & 0x1fffff;
    destination3 = destination3 + 4;
    value2 = value1;
  } while (value1 < 0x200000);
  BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0x1fffff;
  return;
}
}   // namespace ns_BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM

// @f4 0x140d4d390  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MovementControllerSetDescriptions {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MovementControllerSetDescriptions;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MovementControllerSetDescriptions()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions)
        BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = MovementControllerSetDescriptions_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MovementControllerSetDescriptions);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MovementControllerSetDescriptions

// @f4 0x140d4d3c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer;
Singleton* ActorEquipManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ActorEquipManager)
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = ActorEquipManager_ctor(&BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d3f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ActorMediator)
        BSTSingletonSDMBase_pinstanceS_ActorMediator = ActorMediator_ctor(&BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d420  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationObjects)
        BSTSingletonSDMBase_pinstanceS_AnimationObjects = AnimationObjects_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d450  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AttractionObjectLOSManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_AttractionObjectLOSManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager)
        BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = AttractionObjectLOSManager_ctor(&BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AttractionObjectLOSManager

// @f4 0x140d4d480  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSAIOperationsMeter {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSAIOperationsMeter()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter)
        BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = BGSAIOperationsMeter_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAIOperationsMeter

// @f4 0x140d4d4b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSCreatedObjectManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSCreatedObjectManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager)
        BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = BGSCreatedObjectManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSCreatedObjectManager

// @f4 0x140d4d4e0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSDecalManager)
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager = BGSDecalManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d510  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSDismembermentManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSDismembermentManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager)
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = BGSDismembermentManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSDismembermentManager

// @f4 0x140d4d540  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSFootstepManager)
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = BGSFootstepManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d570  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSGrassManager)
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager = BGSGrassManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d5a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSImpactManager)
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager = BGSImpactManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d5d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSInventoryInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSInventoryInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface)
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = BGSInventoryInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSInventoryInterface

// @f4 0x140d4d600  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
void* BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();

void BSTSingletonSDM_InitSDM_BGSRangeFormationsSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSRangeFormationsSingleton

// @f4 0x140d4d620  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSSceneFillerSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main[];
extern unsigned char cBuffer_24_Main[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_BGSSceneFillerSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main);
        BSTArrayBase_ctor(cBuffer_24_Main);
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSSceneFillerSingleton

// @f4 0x140d4d670  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSStoryManager)
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager = BGSStoryManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d6a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSStoryTeller)
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = BGSStoryTeller_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d6d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenManager)
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = BSFaceGenManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d700  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSGFxEventBuffer_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSGFxEventBuffer_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer)
        BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer = BSGFxEventBuffer_ctor(&BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSGFxEventBuffer_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d730  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)
        BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = BSIdleInputWatcher_ctor(&BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d760  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSInputDeviceManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSInputDeviceManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = BSInputDeviceManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSInputDeviceManager

// @f4 0x140d4d790  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSPathEventManager)
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager = BSPathEventManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d7c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSResourceReloadManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSResourceReloadManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager)
        BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = BSResourceReloadManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSResourceReloadManager

// @f4 0x140d4d7f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSScaleformManager)
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager = BSScaleformManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d820  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTreeManager)
        BSTSingletonSDMBase_pinstanceS_BSTreeManager = BSTreeManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d850  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BackgroundScreenModel {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BackgroundScreenModel()
{
    if (!BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel)
        BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = BackgroundScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BackgroundScreenModel

// @f4 0x140d4d880  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CharacterCollisionHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_CharacterCollisionHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler)
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = CharacterCollisionHandler_ctor(&BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_CharacterCollisionHandler

// @f4 0x140d4d8b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatManager)
        BSTSingletonSDMBase_pinstanceS_CombatManager = CombatManager_ctor(&BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d910  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ControlMap)
        BSTSingletonSDMBase_pinstanceS_ControlMap = ControlMap_ctor(&BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d940  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_DynamicNavmesh)
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = DynamicNavmesh_ctor(&BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d970  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_FOCollisionListener {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_FOCollisionListener()
{
    if (!BSTSingletonSDMBase_pinstanceS_FOCollisionListener)
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener = FOCollisionListener_ctor(&BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_FOCollisionListener

// @f4 0x140d4d9a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_FavoritesManager)
        BSTSingletonSDMBase_pinstanceS_FavoritesManager = FavoritesManager_ctor(&BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4d9d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;
void* FlatScreenModel_ctor(void*);

void BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FlatScreenModel == 0)
    {
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel = FlatScreenModel_ctor(BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da00  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct GameUIModel;

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_GameUIModel;
extern GameUIModel BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GameUIModel == 0)
    {
        BSTSingletonSDMBase_pinstanceS_GameUIModel = GameUIModel_ctor(&BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da30  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_GameVM;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_GameVM)
        BSTSingletonSDMBase_pinstanceS_GameVM = GameVM_ctor(&BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da60  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDScreenModel)
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel = HUDScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4da90  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
// BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM: lazily creates the cached singleton the first time it is needed.

struct SingletonStorage
{
    unsigned char pad00[0x8];
};

extern SingletonStorage BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;

void* HelpMessageManager_ctor(SingletonStorage* a_storage);

void BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_HelpMessageManager) {
        BSTSingletonSDMBase_pinstanceS_HelpMessageManager = HelpMessageManager_ctor(&BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dac0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_HolotapeDataManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_HolotapeDataManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_HolotapeDataManager)
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = HolotapeDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HolotapeDataManager

// @f4 0x140d4daf0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_LooksMenuEventHelper {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer;
Singleton* LooksMenuEventHelper_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_LooksMenuEventHelper()
{
    if (!BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper)
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = LooksMenuEventHelper_ctor(&BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_LooksMenuEventHelper

// @f4 0x140d4db50  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();

void BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Explosion == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Explosion = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4db70  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_3[];
extern unsigned char cBuffer_24_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_Hazard;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Hazard == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Hazard = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_3);
        BSTArrayBase_ctor(cBuffer_24_Main_2);
        BSTSingletonSDMBase_pinstanceS_Hazard = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dbc0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_NonActorMagicCaster {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_NonActorMagicCaster;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_NonActorMagicCaster()
{
    if (!BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster)
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = NonActorMagicCaster_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_NonActorMagicCaster);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_NonActorMagicCaster

// @f4 0x140d4dbf0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Projectile;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_Projectile)
        BSTSingletonSDMBase_pinstanceS_Projectile = Projectile_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dc20  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuControls)
        BSTSingletonSDMBase_pinstanceS_MenuControls = MenuControls_ctor(&BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dc50  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_InitSDM {
// One-time initializer for the MenuCursor singleton: constructs it into the
// static buffer on first use.  // src: PDB 1.10.155
// MenuCursor::MenuCursor(buffer)  // src: PDB 1.10.155

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern unsigned char BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer[];
extern unsigned char* MenuCursor_ctor(unsigned char* buffer);

void BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_MenuCursor == 0)
		BSTSingletonSDMBase_pinstanceS_MenuCursor = (unsigned __int64)MenuCursor_ctor(BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dc80  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager)
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager = MenuTopicManager_ctor(&BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dcb0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_MessageMenuManager)
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager = MessageMenuManager_ctor(&BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dce0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MovementAvoidBoxManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MovementAvoidBoxManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager)
        BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = MovementAvoidBoxManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MovementAvoidBoxManager

// @f4 0x140d4dd10  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MovementAvoidanceManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MovementAvoidanceManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager)
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager = MovementAvoidanceManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MovementAvoidanceManager

// @f4 0x140d4dd40  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MovementNavmeshBoundsManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MovementNavmeshBoundsManager;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MovementNavmeshBoundsManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager)
        BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = MovementNavmeshBoundsManager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MovementNavmeshBoundsManager);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MovementNavmeshBoundsManager

// @f4 0x140d4dd70  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MultiActivateManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MultiActivateManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MultiActivateManager)
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager = MultiActivateManager_ctor(&BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MultiActivateManager

// @f4 0x140d4dda0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_NavMeshObstacleManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_NavMeshObstacleManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager)
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = NavMeshObstacleManager_ctor(&BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_NavMeshObstacleManager

// @f4 0x140d4ddd0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Pathing;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_Pathing)
        BSTSingletonSDMBase_pinstanceS_Pathing = Pathing_ctor(&BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de00  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_PipboyDataManager)
        BSTSingletonSDMBase_pinstanceS_PipboyDataManager = PipboyDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de30  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_PipboyManager)
        BSTSingletonSDMBase_pinstanceS_PipboyManager = PipboyManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de60  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerControls)
        BSTSingletonSDMBase_pinstanceS_PlayerControls = PlayerControls_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4de90  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ProcessLists)
        BSTSingletonSDMBase_pinstanceS_ProcessLists = ProcessLists_ctor(&BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dec0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_StaticAvoidNodeManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_StaticAvoidNodeManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager)
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = StaticAvoidNodeManager_ctor(&BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_StaticAvoidNodeManager

// @f4 0x140d4def0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int cBuffer_32_Main_2;
extern unsigned char BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_4[];
extern unsigned char cBuffer_24_Main_3[];
extern unsigned char cBuffer_40_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SubtitleManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_4);
        BSTArrayBase_ctor(cBuffer_24_Main_3);
        cBuffer_32_Main_2 = BSUntypedPointerHandle_21_5_hNull;
        BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(cBuffer_40_Main_2);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4df60  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI3DSceneManager)
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = UI3DSceneManager_ctor(&BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4df90  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UIBlurManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_UIBlurManager)
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = UIBlurManager_ctor(&BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dfc0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_UISaveLoadManager)
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = UISaveLoadManager_ctor(&BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4dff0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_VATS;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_VATS)
        BSTSingletonSDMBase_pinstanceS_VATS = VATS_ctor(&BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d4e020  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MovementControllerSetDescriptions {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MovementControllerSetDescriptions;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MovementControllerSetDescriptions()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions)
        BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = MovementControllerSetDescriptions_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MovementControllerSetDescriptions);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MovementControllerSetDescriptions

// @f4 0x140d4e050  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ActorEquipManager {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern unsigned char BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer[];

// Constructs the singleton object in the supplied static buffer, returning it.
extern unsigned __int64 ActorEquipManager_ctor(unsigned char* buffer);

// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, ...> >::InitSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_InitSDM_ActorEquipManager()
{
    if (BSTSingletonSDMBase_pinstanceS_ActorEquipManager == 0)
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = ActorEquipManager_ctor(BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ActorEquipManager

// @f4 0x140d4e080  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ActorMediator {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_ActorMediator()
{
    if (!BSTSingletonSDMBase_pinstanceS_ActorMediator)
        BSTSingletonSDMBase_pinstanceS_ActorMediator = ActorMediator_ctor(&BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ActorMediator

// @f4 0x140d4e0b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationObjects {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AnimationObjects()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationObjects)
        BSTSingletonSDMBase_pinstanceS_AnimationObjects = AnimationObjects_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationObjects

// @f4 0x140d4e0e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AttractionObjectLOSManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AttractionObjectLOSManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager)
        BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = AttractionObjectLOSManager_ctor(&BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AttractionObjectLOSManager

// @f4 0x140d4e110  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAIOperationsMeter {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAIOperationsMeter()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter)
        BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = BGSAIOperationsMeter_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAIOperationsMeter

// @f4 0x140d4e140  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSCreatedObjectManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSCreatedObjectManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager)
        BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager = BGSCreatedObjectManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSCreatedObjectManager

// @f4 0x140d4e170  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSDecalManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSDecalManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSDecalManager)
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager = BGSDecalManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSDecalManager

// @f4 0x140d4e1a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSDismembermentManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSDismembermentManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager)
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = BGSDismembermentManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSDismembermentManager

// @f4 0x140d4e1d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSFootstepManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSFootstepManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSFootstepManager)
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = BGSFootstepManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSFootstepManager

// @f4 0x140d4e200  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSGrassManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSGrassManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSGrassManager)
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager = BGSGrassManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSGrassManager

// @f4 0x140d4e230  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSImpactManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSImpactManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSImpactManager)
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager = BGSImpactManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSImpactManager

// @f4 0x140d4e260  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSInventoryInterface {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSInventoryInterface()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface)
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = BGSInventoryInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSInventoryInterface

// @f4 0x140d4e290  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
void* BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();

void BSTSingletonSDMBase_InitSDM_BGSRangeFormationsSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSRangeFormationsSingleton

// @f4 0x140d4e2b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSSceneFillerSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main[];
extern unsigned char cBuffer_24_Main[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BGSSceneFillerSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main);
        BSTArrayBase_ctor(cBuffer_24_Main);
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSSceneFillerSingleton

// @f4 0x140d4e300  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSStoryManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSStoryManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSStoryManager)
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager = BGSStoryManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSStoryManager

// @f4 0x140d4e330  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSStoryTeller {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSStoryTeller()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSStoryTeller)
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = BGSStoryTeller_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSStoryTeller

// @f4 0x140d4e360  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSFaceGenManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSFaceGenManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenManager)
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = BSFaceGenManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSFaceGenManager

// @f4 0x140d4e390  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSGFxEventBuffer {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSGFxEventBuffer()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer)
        BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer = BSGFxEventBuffer_ctor(&BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSGFxEventBuffer

// @f4 0x140d4e3c0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSIdleInputWatcher {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSIdleInputWatcher()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)
        BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = BSIdleInputWatcher_ctor(&BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSIdleInputWatcher

// @f4 0x140d4e3f0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSInputDeviceManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSInputDeviceManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = BSInputDeviceManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSInputDeviceManager

// @f4 0x140d4e420  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSPathEventManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSPathEventManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSPathEventManager)
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager = BSPathEventManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSPathEventManager

// @f4 0x140d4e450  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSResourceReloadManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSResourceReloadManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager)
        BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = BSResourceReloadManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSResourceReloadManager

// @f4 0x140d4e480  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSScaleformManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSScaleformManager)
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager = BSScaleformManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSScaleformManager

// @f4 0x140d4e4b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSTreeManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSTreeManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTreeManager)
        BSTSingletonSDMBase_pinstanceS_BSTreeManager = BSTreeManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTreeManager

// @f4 0x140d4e4e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BackgroundScreenModel {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BackgroundScreenModel()
{
    if (!BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel)
        BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = BackgroundScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BackgroundScreenModel

// @f4 0x140d4e510  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CharacterCollisionHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_CharacterCollisionHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler)
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = CharacterCollisionHandler_ctor(&BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CharacterCollisionHandler

// @f4 0x140d4e540  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CombatManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_CombatManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_CombatManager)
        BSTSingletonSDMBase_pinstanceS_CombatManager = CombatManager_ctor(&BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CombatManager

// @f4 0x140d4e5a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ControlMap {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_ControlMap()
{
    if (!BSTSingletonSDMBase_pinstanceS_ControlMap)
        BSTSingletonSDMBase_pinstanceS_ControlMap = ControlMap_ctor(&BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ControlMap

// @f4 0x140d4e5d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_DynamicNavmesh {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DynamicNavmesh()
{
    if (!BSTSingletonSDMBase_pinstanceS_DynamicNavmesh)
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = DynamicNavmesh_ctor(&BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DynamicNavmesh

// @f4 0x140d4e600  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_FOCollisionListener {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_FOCollisionListener()
{
    if (!BSTSingletonSDMBase_pinstanceS_FOCollisionListener)
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener = FOCollisionListener_ctor(&BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_FOCollisionListener

// @f4 0x140d4e630  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_FavoritesManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_FavoritesManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_FavoritesManager)
        BSTSingletonSDMBase_pinstanceS_FavoritesManager = FavoritesManager_ctor(&BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_FavoritesManager

// @f4 0x140d4e660  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_FlatScreenModel {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer;
Singleton* FlatScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_FlatScreenModel()
{
    if (!BSTSingletonSDMBase_pinstanceS_FlatScreenModel)
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel = FlatScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_FlatScreenModel

// @f4 0x140d4e690  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_GameUIModel {
struct GameUIModel;

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_GameUIModel;
extern GameUIModel BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDMBase_InitSDM_GameUIModel()
{
    if (BSTSingletonSDMBase_pinstanceS_GameUIModel == 0)
    {
        BSTSingletonSDMBase_pinstanceS_GameUIModel = GameUIModel_ctor(&BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_GameUIModel

// @f4 0x140d4e6c0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_GameVM_BSTSingletonSDMOpStaticBuffer {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_GameVM;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_GameVM_BSTSingletonSDMOpStaticBuffer()
{
    if (!BSTSingletonSDMBase_pinstanceS_GameVM)
        BSTSingletonSDMBase_pinstanceS_GameVM = GameVM_ctor(&BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_GameVM_BSTSingletonSDMOpStaticBuffer

// @f4 0x140d4e6f0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_HUDScreenModel {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_HUDScreenModel()
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDScreenModel)
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel = HUDScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDScreenModel

// @f4 0x140d4e720  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_HelpMessageManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer;
Singleton* HelpMessageManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_HelpMessageManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_HelpMessageManager)
        BSTSingletonSDMBase_pinstanceS_HelpMessageManager = HelpMessageManager_ctor(&BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HelpMessageManager

// @f4 0x140d4e750  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_HolotapeDataManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_HolotapeDataManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_HolotapeDataManager)
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = HolotapeDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HolotapeDataManager

// @f4 0x140d4e780  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_LooksMenuEventHelper {
struct LookupTable;
struct LookupEntry;

extern LookupEntry* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
extern LookupTable BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer;

LookupEntry* LooksMenuEventHelper_ctor(LookupTable* table);

// Fetches the cached entry from the table the first time it is needed.
void BSTSingletonSDMBase_InitSDM_LooksMenuEventHelper()
{
    if (!BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper)
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = LooksMenuEventHelper_ctor(&BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_LooksMenuEventHelper

// @f4 0x140d4e7e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Explosion {
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();

void BSTSingletonSDMBase_InitSDM_Explosion()
{
    if (BSTSingletonSDMBase_pinstanceS_Explosion == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Explosion = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Explosion

// @f4 0x140d4e800  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Hazard {
extern unsigned char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_3[];
extern unsigned char cBuffer_24_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_Hazard;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_Hazard()
{
    if (BSTSingletonSDMBase_pinstanceS_Hazard == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Hazard = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_3);
        BSTArrayBase_ctor(cBuffer_24_Main_2);
        BSTSingletonSDMBase_pinstanceS_Hazard = BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Hazard

// @f4 0x140d4e850  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_NonActorMagicCaster {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_NonActorMagicCaster;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_NonActorMagicCaster()
{
    if (!BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster)
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = NonActorMagicCaster_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_NonActorMagicCaster);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_NonActorMagicCaster

// @f4 0x140d4e880  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Projectile {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Projectile;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Projectile()
{
    if (!BSTSingletonSDMBase_pinstanceS_Projectile)
        BSTSingletonSDMBase_pinstanceS_Projectile = Projectile_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Projectile

// @f4 0x140d4e8b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MenuControls {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MenuControls()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuControls)
        BSTSingletonSDMBase_pinstanceS_MenuControls = MenuControls_ctor(&BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MenuControls

// @f4 0x140d4e8e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MenuCursor {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer;
Singleton* MenuCursor_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MenuCursor()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuCursor)
        BSTSingletonSDMBase_pinstanceS_MenuCursor = MenuCursor_ctor(&BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MenuCursor

// @f4 0x140d4e910  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MenuTopicManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MenuTopicManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager)
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager = MenuTopicManager_ctor(&BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MenuTopicManager

// @f4 0x140d4e940  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MessageMenuManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MessageMenuManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MessageMenuManager)
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager = MessageMenuManager_ctor(&BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MessageMenuManager

// @f4 0x140d4e970  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MovementAvoidBoxManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MovementAvoidBoxManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager)
        BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = MovementAvoidBoxManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MovementAvoidBoxManager

// @f4 0x140d4e9a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MovementAvoidanceManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MovementAvoidanceManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager)
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager = MovementAvoidanceManager_ctor(&BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MovementAvoidanceManager

// @f4 0x140d4e9d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MovementNavmeshBoundsManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MovementNavmeshBoundsManager;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MovementNavmeshBoundsManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager)
        BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = MovementNavmeshBoundsManager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MovementNavmeshBoundsManager);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MovementNavmeshBoundsManager

// @f4 0x140d4ea00  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MultiActivateManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MultiActivateManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_MultiActivateManager)
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager = MultiActivateManager_ctor(&BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MultiActivateManager

// @f4 0x140d4ea30  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_NavMeshObstacleManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_NavMeshObstacleManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager)
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = NavMeshObstacleManager_ctor(&BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_NavMeshObstacleManager

// @f4 0x140d4ea60  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Pathing {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Pathing;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Pathing()
{
    if (!BSTSingletonSDMBase_pinstanceS_Pathing)
        BSTSingletonSDMBase_pinstanceS_Pathing = Pathing_ctor(&BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Pathing

// @f4 0x140d4ea90  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PipboyDataManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_PipboyDataManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_PipboyDataManager)
        BSTSingletonSDMBase_pinstanceS_PipboyDataManager = PipboyDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PipboyDataManager

// @f4 0x140d4eac0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PipboyManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_PipboyManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_PipboyManager)
        BSTSingletonSDMBase_pinstanceS_PipboyManager = PipboyManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PipboyManager

// @f4 0x140d4eaf0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PlayerControls {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_PlayerControls()
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerControls)
        BSTSingletonSDMBase_pinstanceS_PlayerControls = PlayerControls_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PlayerControls

// @f4 0x140d4eb20  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ProcessLists {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_ProcessLists()
{
    if (!BSTSingletonSDMBase_pinstanceS_ProcessLists)
        BSTSingletonSDMBase_pinstanceS_ProcessLists = ProcessLists_ctor(&BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ProcessLists

// @f4 0x140d4eb50  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_StaticAvoidNodeManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_StaticAvoidNodeManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager)
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = StaticAvoidNodeManager_ctor(&BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_StaticAvoidNodeManager

// @f4 0x140d4eb80  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_SubtitleManager {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int cBuffer_32_Main_2;
extern unsigned char BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_Main_4[];
extern unsigned char cBuffer_24_Main_3[];
extern unsigned char cBuffer_40_Main_2[];
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_SubtitleManager()
{
    if (BSTSingletonSDMBase_pinstanceS_SubtitleManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(cBuffer_8_Main_4);
        BSTArrayBase_ctor(cBuffer_24_Main_3);
        cBuffer_32_Main_2 = BSUntypedPointerHandle_21_5_hNull;
        BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(cBuffer_40_Main_2);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_SubtitleManager

// @f4 0x140d4ebf0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_UI3DSceneManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_UI3DSceneManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI3DSceneManager)
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = UI3DSceneManager_ctor(&BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_UI3DSceneManager

// @f4 0x140d4ec20  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_UIBlurManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UIBlurManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_UIBlurManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_UIBlurManager)
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = UIBlurManager_ctor(&BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_UIBlurManager

// @f4 0x140d4ec50  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_UISaveLoadManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_UISaveLoadManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_UISaveLoadManager)
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = UISaveLoadManager_ctor(&BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_UISaveLoadManager

// @f4 0x140d4ec80  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_VATS {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_VATS;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_VATS()
{
    if (!BSTSingletonSDMBase_pinstanceS_VATS)
        BSTSingletonSDMBase_pinstanceS_VATS = VATS_ctor(&BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_VATS

// @f4 0x140d4ecc0  bssystemutilities/BSAwardsSystemUtility.h:30
namespace ns_BSAwardsSystemUtility_Initialize {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSAwardsSystemUtility_Initialize(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*)>(self))[3](self);
    char* value3 = *reinterpret_cast<char**>(self);
    (*reinterpret_cast<void (***)(char*)>(self))[1](self);
}
}   // namespace ns_BSAwardsSystemUtility_Initialize

// @f4 0x140d4ed10  game/misc/Main.cpp:1293
namespace ns_InitGameDataThread_IsActive {
void BSThread_Close(char*);
extern char* InitGameDataThread_pInstance;
extern void* imp_WaitForSingleObject;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool InitGameDataThread_IsActive()
{
    char* value1 = InitGameDataThread_pInstance;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t result3 = reinterpret_cast<uint32_t (*)(char*, uint32_t)>(imp_WaitForSingleObject)(value2, 0);
        if (result3 == 0) {
            char* value4 = InitGameDataThread_pInstance;
            BSThread_Close(value4);
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_InitGameDataThread_IsActive

// @f4 0x140d4ed80  bssystem/BSPackedTaskQueue.h:189
namespace ns_BSPackedTaskQueue_Kill {
class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual void Push();
    virtual void TryPush();
    virtual void Pop();
    virtual bool Next(void* item);

    void BSPackedTaskQueue_Kill();
};

// Steps the enumerator to its end, discarding every item.
void BSPackedTaskQueue::BSPackedTaskQueue_Kill()
{
    char task[0x80];
    memset(task, 0, sizeof(task));
    while (Next(task)) {
    }
}
}   // namespace ns_BSPackedTaskQueue_Kill

// @f4 0x140d4edc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MovementControllerSetDescriptions {
extern void* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDM_KillSDM_MovementControllerSetDescriptions()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions != 0)
    {
        MovementControllerSetDescriptions_dtor(BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions);
        BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MovementControllerSetDescriptions

// @f4 0x140d4edf0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" {
    void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
}

void BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

    if (val != 0)
    {
        BSTEventSource_ActorEquipManagerEvent_Event_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ActorEquipManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ee20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern ActorMediator* BSTSingletonSDMBase_pinstanceS_ActorMediator_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>
struct ActorMediatorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ActorMediator_global) {
        BSTSingletonSDMBase_pinstanceS_ActorMediator_global->~ActorMediator();
        BSTSingletonSDMBase_pinstanceS_ActorMediator_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_ActorMediator_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ee50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
void AnimationObjects_dtor(void*);

void BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationObjects != 0)
    {
        AnimationObjects_dtor(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        BSTSingletonSDMBase_pinstanceS_AnimationObjects = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_AnimationObjects_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ee80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AttractionObjectLOSManager {
extern void* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDM_KillSDM_AttractionObjectLOSManager()
{
    if (BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager != 0)
    {
        AttractionObjectLOSManager_dtor(BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager);
        BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AttractionObjectLOSManager

// @f4 0x140d4eec0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager != 0)
    {
        BGSDecalManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSDecalManager);
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4eef0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSDismembermentManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDM_KillSDM_BGSDismembermentManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager != 0)
    {
        BGSDismembermentManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager);
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSDismembermentManager

// @f4 0x140d4ef20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>
struct BGSFootstepManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootstepManager_global) {
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager_global->~BGSFootstepManager();
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSFootstepManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ef50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSGrassManager != 0)
    {
        BGSGrassManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSGrassManager);
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSGrassManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4ef80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>
struct BGSImpactManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSImpactManager_global) {
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager_global->~BGSImpactManager();
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSImpactManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4efb0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSInventoryInterface {
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void BGSInventoryInterface_dtor(void*);

void BSTSingletonSDM_KillSDM_BGSInventoryInterface()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface != 0)
    {
        BGSInventoryInterface_dtor(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface);
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSInventoryInterface

// @f4 0x140d4efe0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSRangeFormationsSingleton {
extern "C" void BSTScatterTableBase_dtor_RangeLeaderInfo(void* self);
extern "C" void BSTScatterTableBase_dtor_RangeFollowerInfo(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

extern "C" void BSTSingletonSDM_KillSDM_BGSRangeFormationsSingleton()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
    if (p != nullptr) {
        BSTScatterTableBase_dtor_RangeLeaderInfo(reinterpret_cast<uint8_t*>(p) + 0x48);
        BSTScatterTableBase_dtor_RangeFollowerInfo(reinterpret_cast<uint8_t*>(p) + 0x18);
        BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSRangeFormationsSingleton

// @f4 0x140d4f020  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSSceneFillerSingleton {
// BSTSingletonSDM_KillSDM_BGSSceneFillerSingleton: tears down the object that BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

void BSTSingletonSDM_KillSDM_BGSSceneFillerSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSSceneFillerSingleton

// @f4 0x140d4f070  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryManager) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->~BGSStoryManager();
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSStoryManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f0a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryTellerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryTeller) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->~BGSStoryTeller();
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BGSStoryTeller_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f0d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager != 0)
    {
        BSFaceGenManager_dtor(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSFaceGenManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f110  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct BSIdleInputWatcher
{
    virtual void unknown000(bool value);
};

struct Container
{
    uint8_t unknown000[0x10];
    BSIdleInputWatcher unknown010;
};

extern Container* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;

void BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    Container* object = BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
    if (object != NULL)
    {
        object->unknown010.unknown000(false);
        BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_BSIdleInputWatcher_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f140  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSInputDeviceManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDM_KillSDM_BSInputDeviceManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager != 0)
    {
        BSInputDeviceManager_dtor(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSInputDeviceManager

// @f4 0x140d4f170  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSInputEnableManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDM_KillSDM_BSInputEnableManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager != 0)
    {
        BSInputEnableManager_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSInputEnableManager

// @f4 0x140d4f1a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialManager != 0)
    {
        BSMaterialManager_dtor(BSTSingletonSDMBase_pinstanceS_BSMaterialManager);
        BSTSingletonSDMBase_pinstanceS_BSMaterialManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f1d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>
struct BSPathEventManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPathEventManager) {
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager->~BSPathEventManager();
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BSPathEventManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f200  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSResourceReloadManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDM_KillSDM_BSResourceReloadManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager != 0)
    {
        BSResourceReloadManager_dtor(BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager);
        BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSResourceReloadManager

// @f4 0x140d4f230  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>
struct BSScaleformManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager) {
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->~BSScaleformManager();
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BSScaleformManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f260  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSThreadStagesManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDM_KillSDM_BSThreadStagesManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager != 0)
    {
        BSThreadStagesManager_dtor(BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager);
        BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSThreadStagesManager

// @f4 0x140d4f290  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
void BSTreeManager_dtor(void*);

void BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTreeManager != 0)
    {
        BSTreeManager_dtor(BSTSingletonSDMBase_pinstanceS_BSTreeManager);
        BSTSingletonSDMBase_pinstanceS_BSTreeManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSTreeManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f2c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BackgroundScreenModel {
extern void* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDM_KillSDM_BackgroundScreenModel()
{
    if (BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel != 0)
    {
        BackgroundScreenModel_dtor(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
        BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BackgroundScreenModel

// @f4 0x140d4f2f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
void Calendar_dtor(void*);

void BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Calendar != 0)
    {
        Calendar_dtor(BSTSingletonSDMBase_pinstanceS_Calendar);
        BSTSingletonSDMBase_pinstanceS_Calendar = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Calendar_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f320  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_CharacterCollisionHandler {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>
struct CharacterCollisionHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler) {
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler->~CharacterCollisionHandler();
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_CharacterCollisionHandler

// @f4 0x140d4f350  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
void CombatManager_dtor(void*);

void BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatManager != 0)
    {
        CombatManager_dtor(BSTSingletonSDMBase_pinstanceS_CombatManager);
        BSTSingletonSDMBase_pinstanceS_CombatManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_CombatManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f380  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ConsoleLog_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_dtor(void*);

void BSTSingletonSDM_ConsoleLog_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ConsoleLog != 0)
    {
        ConsoleLog_dtor(BSTSingletonSDMBase_pinstanceS_ConsoleLog);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ConsoleLog_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f3b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
void ControlMap_dtor(void*);

void BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ControlMap != 0)
    {
        ControlMap_dtor(BSTSingletonSDMBase_pinstanceS_ControlMap);
        BSTSingletonSDMBase_pinstanceS_ControlMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f3e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DynamicNavmesh != 0)
    {
        DynamicNavmesh_dtor(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_DynamicNavmesh_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f410  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_FOCollisionListener {

extern FOCollisionListener* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>
struct FOCollisionListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FOCollisionListener) {
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener->~FOCollisionListener();
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_FOCollisionListener

// @f4 0x140d4f440  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct FavoritesManager
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

void BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_FavoritesManager)
	{
		reinterpret_cast<FavoritesManager*>(BSTSingletonSDMBase_pinstanceS_FavoritesManager + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_FavoritesManager = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_FavoritesManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f470  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern FlatScreenModel* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>
struct FlatScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FlatScreenModel) {
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel->~FlatScreenModel();
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_FlatScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f4a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_KillSDM {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_GameUIModel;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>
struct GameUIModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GameUIModel) {
        BSTSingletonSDMBase_pinstanceS_GameUIModel->~GameUIModel();
        BSTSingletonSDMBase_pinstanceS_GameUIModel = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_GameUIModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f4d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_KillSDM {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>
struct GameVMSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GameVM) {
        BSTSingletonSDMBase_pinstanceS_GameVM->~GameVM();
        BSTSingletonSDMBase_pinstanceS_GameVM = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_GameVM_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f500  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern HUDScreenModel* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>
struct HUDScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDScreenModel) {
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel->~HUDScreenModel();
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_HUDScreenModel_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f530  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct HelpMessageManager
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;

void BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_HelpMessageManager)
	{
		reinterpret_cast<HelpMessageManager*>(BSTSingletonSDMBase_pinstanceS_HelpMessageManager + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_HelpMessageManager = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_HelpMessageManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f560  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HolotapeDataManager {

extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>
struct HolotapeDataManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HolotapeDataManager) {
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager->~HolotapeDataManager();
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HolotapeDataManager

// @f4 0x140d4f590  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_LooksMenuEventHelper {
extern "C" {
    void BSTEventSource_LooksMenuEvent_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
}

void BSTSingletonSDM_KillSDM_LooksMenuEventHelper()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;

    if (val != 0)
    {
        BSTEventSource_LooksMenuEvent_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_LooksMenuEventHelper

// @f4 0x140d4f5c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_MainCullingCamera_BSTSingletonSDMOpStaticBuffer_KillSDM {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class MainCullingCamera {
public:
    virtual ~MainCullingCamera();
};

extern MainCullingCamera* BSTSingletonSDMBase_pinstanceS_MainCullingCamera;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_MainCullingCameraSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MainCullingCamera) {
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera->~MainCullingCamera();
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_MainCullingCamera_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f5f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Explosion != 0)
    {
        Explosion_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Explosion);
        BSTSingletonSDMBase_pinstanceS_Explosion = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Explosion_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f620  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayOwner {
    void* unk00;
    PointerArray items;
};

extern ArrayOwner* BSTSingletonSDMBase_pinstanceS_Hazard;

// Tears down the owner's array and clears the global pointer to it.
void BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    ArrayOwner* owner = BSTSingletonSDMBase_pinstanceS_Hazard;
    if (owner) {
        owner->items.Destroy();
        BSTSingletonSDMBase_pinstanceS_Hazard = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Hazard_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f670  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_NonActorMagicCaster {
// BSTSingletonSDM_KillSDM_NonActorMagicCaster: tears down the object that BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void BSTSingletonSDM_KillSDM_NonActorMagicCaster()
{
    if (BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster)
    {
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_NonActorMagicCaster

// @f4 0x140d4f6c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_Projectile;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Projectile != 0)
    {
        Projectile_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Projectile);
        BSTSingletonSDMBase_pinstanceS_Projectile = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Projectile_Manager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f6f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
void MenuControls_dtor(void*);

void BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MenuControls != 0)
    {
        MenuControls_dtor(BSTSingletonSDMBase_pinstanceS_MenuControls);
        BSTSingletonSDMBase_pinstanceS_MenuControls = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_MenuControls_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f720  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct MenuCursor
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_MenuCursor;

void BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_MenuCursor)
	{
		reinterpret_cast<MenuCursor*>(BSTSingletonSDMBase_pinstanceS_MenuCursor + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_MenuCursor = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_MenuCursor_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f750  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>
struct MenuTopicManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager) {
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->~MenuTopicManager();
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f780  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MessageMenuManager != 0)
    {
        MessageMenuManager_dtor(BSTSingletonSDMBase_pinstanceS_MessageMenuManager);
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_MessageMenuManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f7b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MovementAvoidBoxManager {
extern void* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDM_KillSDM_MovementAvoidBoxManager()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager != 0)
    {
        MovementAvoidBoxManager_dtor(BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager);
        BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MovementAvoidBoxManager

// @f4 0x140d4f7e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MovementAvoidanceManager {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>
struct MovementAvoidanceManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager) {
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager->~MovementAvoidanceManager();
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MovementAvoidanceManager

// @f4 0x140d4f810  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MovementNavmeshBoundsManager {
extern void* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDM_KillSDM_MovementNavmeshBoundsManager()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager != 0)
    {
        MovementNavmeshBoundsManager_dtor(BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager);
        BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MovementNavmeshBoundsManager

// @f4 0x140d4f840  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MultiActivateManager {

extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>
struct MultiActivateManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MultiActivateManager) {
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager->~MultiActivateManager();
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MultiActivateManager

// @f4 0x140d4f870  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_NavMeshObstacleManager {
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDM_KillSDM_NavMeshObstacleManager()
{
    if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager != 0)
    {
        NavMeshObstacleManager_dtor(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager);
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_NavMeshObstacleManager

// @f4 0x140d4f8a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_KillSDM {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>
struct PathingSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Pathing) {
        BSTSingletonSDMBase_pinstanceS_Pathing->~Pathing();
        BSTSingletonSDMBase_pinstanceS_Pathing = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_Pathing_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f8d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyDataManager != 0)
    {
        PipboyDataManager_dtor(BSTSingletonSDMBase_pinstanceS_PipboyDataManager);
        BSTSingletonSDMBase_pinstanceS_PipboyDataManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_PipboyDataManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f900  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>
struct PipboyManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->~PipboyManager();
        BSTSingletonSDMBase_pinstanceS_PipboyManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_PipboyManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f930  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct PlayerControls
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_PlayerControls;

void BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_PlayerControls)
	{
		reinterpret_cast<PlayerControls*>(BSTSingletonSDMBase_pinstanceS_PlayerControls + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_PlayerControls = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f960  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_KillSDM {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>
struct ProcessListsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ProcessLists) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists->~ProcessLists();
        BSTSingletonSDMBase_pinstanceS_ProcessLists = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_ProcessLists_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4f990  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_StaticAvoidNodeManager {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>
struct StaticAvoidNodeManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager) {
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager->~StaticAvoidNodeManager();
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_StaticAvoidNodeManager

// @f4 0x140d4f9c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern "C" void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void* self);
extern "C" void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void* self);

extern "C" void BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
    if (p != nullptr) {
        BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(reinterpret_cast<uint8_t*>(p) + 0x28);
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(p) + 8);
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_SubtitleManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UI3DSceneManager != 0)
    {
        UI3DSceneManager_dtor(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager);
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_UI3DSceneManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_KillSDM {
struct UI
{
    virtual void PerformInputProcessing();
    virtual void unknown008(bool value);
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    UI* object = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (object != NULL)
    {
        object->unknown008(false);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_KillSDM {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* BSTSingletonSDMBase_pinstanceS_UIBlurManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>
struct UIBlurManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UIBlurManager) {
        BSTSingletonSDMBase_pinstanceS_UIBlurManager->~UIBlurManager();
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_UIBlurManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fa90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue != 0)
    {
        UIMessageQueue_dtor(BSTSingletonSDMBase_pinstanceS_UIMessageQueue);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fac0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>
struct UISaveLoadManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager) {
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->~UISaveLoadManager();
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_UISaveLoadManager_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4faf0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>
struct VATSSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_VATS) {
        BSTSingletonSDMBase_pinstanceS_VATS->~VATS();
        BSTSingletonSDMBase_pinstanceS_VATS = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_VATS_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d4fb20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MovementControllerSetDescriptions {
extern void* BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDMBase_KillSDM_MovementControllerSetDescriptions()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions != 0)
    {
        MovementControllerSetDescriptions_dtor(BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions);
        BSTSingletonSDMBase_pinstanceS_MovementControllerSetDescriptions = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MovementControllerSetDescriptions

// @f4 0x140d4fb50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ActorEquipManager {
extern "C" {
    void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);
}

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
}

void BSTSingletonSDMBase_KillSDM_ActorEquipManager()
{
    uint64_t val = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

    if (val != 0)
    {
        BSTEventSource_ActorEquipManagerEvent_Event_dtor((void*)(val + 8));
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ActorEquipManager

// @f4 0x140d4fb80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ActorMediator {

extern ActorMediator* BSTSingletonSDMBase_pinstanceS_ActorMediator;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator>>>
struct ActorMediatorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ActorMediator) {
        BSTSingletonSDMBase_pinstanceS_ActorMediator->~ActorMediator();
        BSTSingletonSDMBase_pinstanceS_ActorMediator = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ActorMediator

// @f4 0x140d4fbb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationObjects {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
void AnimationObjects_dtor(void*);

void BSTSingletonSDMBase_KillSDM_AnimationObjects()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationObjects != 0)
    {
        AnimationObjects_dtor(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        BSTSingletonSDMBase_pinstanceS_AnimationObjects = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationObjects

// @f4 0x140d4fbe0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AttractionObjectLOSManager {
extern void* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_AttractionObjectLOSManager()
{
    if (BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager != 0)
    {
        AttractionObjectLOSManager_dtor(BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager);
        BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AttractionObjectLOSManager

// @f4 0x140d4fc20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSDecalManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSDecalManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager != 0)
    {
        BGSDecalManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSDecalManager);
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSDecalManager

// @f4 0x140d4fc50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSDismembermentManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSDismembermentManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager != 0)
    {
        BGSDismembermentManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager);
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSDismembermentManager

// @f4 0x140d4fc80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSFootstepManager {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>
struct BGSFootstepManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSFootstepManager) {
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager->~BGSFootstepManager();
        BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSFootstepManager

// @f4 0x140d4fcb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSGrassManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSGrassManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSGrassManager != 0)
    {
        BGSGrassManager_dtor(BSTSingletonSDMBase_pinstanceS_BGSGrassManager);
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSGrassManager

// @f4 0x140d4fce0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSImpactManager {

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>
struct BGSImpactManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSImpactManager) {
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager->~BGSImpactManager();
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSImpactManager

// @f4 0x140d4fd10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSInventoryInterface {
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void BGSInventoryInterface_dtor(void* arg);

void BSTSingletonSDMBase_KillSDM_BGSInventoryInterface()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    if (p) {
        BGSInventoryInterface_dtor(p);
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSInventoryInterface

// @f4 0x140d4fd40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSRangeFormationsSingleton {
void BSTScatterTableBase_dtor_RangeLeaderInfo(char*);
void BSTScatterTableBase_dtor_RangeFollowerInfo(char*);
extern char* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_BGSRangeFormationsSingleton()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
    if (value1 != 0) {
        BSTScatterTableBase_dtor_RangeLeaderInfo((value1 + 0x48));
        BSTScatterTableBase_dtor_RangeFollowerInfo((value1 + 0x18));
        BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSRangeFormationsSingleton

// @f4 0x140d4fd80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSSceneFillerSingleton {
// BSTSingletonSDMBase_KillSDM_BGSSceneFillerSingleton: tears down the object that BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

void BSTSingletonSDMBase_KillSDM_BGSSceneFillerSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton)
    {
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSSceneFillerSingleton

// @f4 0x140d4fdd0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSStoryManager {

extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>
struct BGSStoryManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryManager) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->~BGSStoryManager();
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSStoryManager

// @f4 0x140d4fe00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSStoryTeller {

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>
struct BGSStoryTellerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryTeller) {
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->~BGSStoryTeller();
        BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSStoryTeller

// @f4 0x140d4fe30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSFaceGenManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSFaceGenManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager != 0)
    {
        BSFaceGenManager_dtor(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSFaceGenManager

// @f4 0x140d4fe70  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSIdleInputWatcher {
struct BSIdleInputWatcher
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;

void BSTSingletonSDMBase_KillSDM_BSIdleInputWatcher()
{
	if (BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)
	{
		reinterpret_cast<BSIdleInputWatcher*>(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSIdleInputWatcher

// @f4 0x140d4fea0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSInputDeviceManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSInputDeviceManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager != 0)
    {
        BSInputDeviceManager_dtor(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSInputDeviceManager

// @f4 0x140d4fed0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSInputEnableManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSInputEnableManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager != 0)
    {
        BSInputEnableManager_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSInputEnableManager

// @f4 0x140d4ff00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSMaterialManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSMaterialManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialManager != 0)
    {
        BSMaterialManager_dtor(BSTSingletonSDMBase_pinstanceS_BSMaterialManager);
        BSTSingletonSDMBase_pinstanceS_BSMaterialManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSMaterialManager

// @f4 0x140d4ff30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSPathEventManager {

extern BSPathEventManager* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>
struct BSPathEventManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPathEventManager) {
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager->~BSPathEventManager();
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSPathEventManager

// @f4 0x140d4ff60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSResourceReloadManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSResourceReloadManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager != 0)
    {
        BSResourceReloadManager_dtor(BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager);
        BSTSingletonSDMBase_pinstanceS_BSResourceReloadManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSResourceReloadManager

// @f4 0x140d4ff90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSScaleformManager {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>
struct BSScaleformManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager) {
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->~BSScaleformManager();
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSScaleformManager

// @f4 0x140d4ffc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSThreadStagesManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSThreadStagesManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager != 0)
    {
        BSThreadStagesManager_dtor(BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager);
        BSTSingletonSDMBase_pinstanceS_BSThreadStagesManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSThreadStagesManager

// @f4 0x140d4fff0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTreeManager {
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
void BSTreeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSTreeManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTreeManager != 0)
    {
        BSTreeManager_dtor(BSTSingletonSDMBase_pinstanceS_BSTreeManager);
        BSTSingletonSDMBase_pinstanceS_BSTreeManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTreeManager

// @f4 0x140d50020  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BackgroundScreenModel {
extern void* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BackgroundScreenModel()
{
    if (BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel != 0)
    {
        BackgroundScreenModel_dtor(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
        BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BackgroundScreenModel

// @f4 0x140d50050  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Calendar {
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
void Calendar_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Calendar()
{
    if (BSTSingletonSDMBase_pinstanceS_Calendar != 0)
    {
        Calendar_dtor(BSTSingletonSDMBase_pinstanceS_Calendar);
        BSTSingletonSDMBase_pinstanceS_Calendar = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Calendar

// @f4 0x140d50080  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CharacterCollisionHandler {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>
struct CharacterCollisionHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler) {
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler->~CharacterCollisionHandler();
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CharacterCollisionHandler

// @f4 0x140d500b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
void CombatManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_CombatManager()
{
    if (BSTSingletonSDMBase_pinstanceS_CombatManager != 0)
    {
        CombatManager_dtor(BSTSingletonSDMBase_pinstanceS_CombatManager);
        BSTSingletonSDMBase_pinstanceS_CombatManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatManager

// @f4 0x140d500e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ConsoleLog {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_dtor(void*);

void BSTSingletonSDMBase_KillSDM_ConsoleLog()
{
    if (BSTSingletonSDMBase_pinstanceS_ConsoleLog != 0)
    {
        ConsoleLog_dtor(BSTSingletonSDMBase_pinstanceS_ConsoleLog);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ConsoleLog

// @f4 0x140d50110  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ControlMap {
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
void ControlMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_ControlMap()
{
    if (BSTSingletonSDMBase_pinstanceS_ControlMap != 0)
    {
        ControlMap_dtor(BSTSingletonSDMBase_pinstanceS_ControlMap);
        BSTSingletonSDMBase_pinstanceS_ControlMap = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ControlMap

// @f4 0x140d50140  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_DynamicNavmesh {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDMBase_KillSDM_DynamicNavmesh()
{
    if (BSTSingletonSDMBase_pinstanceS_DynamicNavmesh != 0)
    {
        DynamicNavmesh_dtor(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DynamicNavmesh

// @f4 0x140d50170  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_FOCollisionListener {

extern FOCollisionListener* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>
struct FOCollisionListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FOCollisionListener) {
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener->~FOCollisionListener();
        BSTSingletonSDMBase_pinstanceS_FOCollisionListener = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_FOCollisionListener

// @f4 0x140d501a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_FavoritesManager {
struct FavoritesManager
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

void BSTSingletonSDMBase_KillSDM_FavoritesManager()
{
	if (BSTSingletonSDMBase_pinstanceS_FavoritesManager)
	{
		reinterpret_cast<FavoritesManager*>(BSTSingletonSDMBase_pinstanceS_FavoritesManager + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_FavoritesManager = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_FavoritesManager

// @f4 0x140d501d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_FlatScreenModel {

extern FlatScreenModel* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>
struct FlatScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_FlatScreenModel) {
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel->~FlatScreenModel();
        BSTSingletonSDMBase_pinstanceS_FlatScreenModel = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_FlatScreenModel

// @f4 0x140d50200  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_GameUIModel {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* BSTSingletonSDMBase_pinstanceS_GameUIModel;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel>>>
struct GameUIModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GameUIModel) {
        BSTSingletonSDMBase_pinstanceS_GameUIModel->~GameUIModel();
        BSTSingletonSDMBase_pinstanceS_GameUIModel = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_GameUIModel

// @f4 0x140d50230  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_GameVM {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM>>>
struct GameVMSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_GameVM) {
        BSTSingletonSDMBase_pinstanceS_GameVM->~GameVM();
        BSTSingletonSDMBase_pinstanceS_GameVM = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_GameVM

// @f4 0x140d50260  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDScreenModel {

extern HUDScreenModel* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>
struct HUDScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDScreenModel) {
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel->~HUDScreenModel();
        BSTSingletonSDMBase_pinstanceS_HUDScreenModel = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDScreenModel

// @f4 0x140d50290  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HelpMessageManager {
struct HelpMessageManager
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;

void BSTSingletonSDMBase_KillSDM_HelpMessageManager()
{
	if (BSTSingletonSDMBase_pinstanceS_HelpMessageManager)
	{
		reinterpret_cast<HelpMessageManager*>(BSTSingletonSDMBase_pinstanceS_HelpMessageManager + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_HelpMessageManager = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HelpMessageManager

// @f4 0x140d502c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HolotapeDataManager {

extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>
struct HolotapeDataManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HolotapeDataManager) {
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager->~HolotapeDataManager();
        BSTSingletonSDMBase_pinstanceS_HolotapeDataManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HolotapeDataManager

// @f4 0x140d502f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_LooksMenuEventHelper {
extern void* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
void BSTEventSource_LooksMenuEvent_dtor(void*);

void BSTSingletonSDMBase_KillSDM_LooksMenuEventHelper()
{
    if (BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper != 0)
    {
        void* v1 = (void*)((uintptr_t)BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper + 8);
        BSTEventSource_LooksMenuEvent_dtor(v1);
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_LooksMenuEventHelper

// @f4 0x140d50320  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MainCullingCamera {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class MainCullingCamera {
public:
    virtual ~MainCullingCamera();
};

extern MainCullingCamera* BSTSingletonSDMBase_pinstanceS_MainCullingCamera;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::MainCullingCamera>>>
struct Anonymous_namespace_MainCullingCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MainCullingCamera) {
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera->~MainCullingCamera();
        BSTSingletonSDMBase_pinstanceS_MainCullingCamera = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MainCullingCamera

// @f4 0x140d50350  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Explosion {
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Explosion()
{
    if (BSTSingletonSDMBase_pinstanceS_Explosion != 0)
    {
        Explosion_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Explosion);
        BSTSingletonSDMBase_pinstanceS_Explosion = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Explosion

// @f4 0x140d50380  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Hazard {
// BSTSingletonSDMBase_KillSDM_Hazard: tears down the object that BSTSingletonSDMBase_pinstanceS_Hazard points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_Hazard;

void BSTSingletonSDMBase_KillSDM_Hazard()
{
    if (BSTSingletonSDMBase_pinstanceS_Hazard)
    {
        BSTSingletonSDMBase_pinstanceS_Hazard->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_Hazard = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Hazard

// @f4 0x140d503d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_NonActorMagicCaster {
// BSTSingletonSDMBase_KillSDM_NonActorMagicCaster: tears down the object that BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void BSTSingletonSDMBase_KillSDM_NonActorMagicCaster()
{
    if (BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster)
    {
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster->~ItemRegistry();
        BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_NonActorMagicCaster

// @f4 0x140d50420  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Projectile {
extern void* BSTSingletonSDMBase_pinstanceS_Projectile;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Projectile()
{
    if (BSTSingletonSDMBase_pinstanceS_Projectile != 0)
    {
        Projectile_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Projectile);
        BSTSingletonSDMBase_pinstanceS_Projectile = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Projectile

// @f4 0x140d50450  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MenuControls {
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
void MenuControls_dtor(void*);

void BSTSingletonSDMBase_KillSDM_MenuControls()
{
    if (BSTSingletonSDMBase_pinstanceS_MenuControls != 0)
    {
        MenuControls_dtor(BSTSingletonSDMBase_pinstanceS_MenuControls);
        BSTSingletonSDMBase_pinstanceS_MenuControls = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MenuControls

// @f4 0x140d50480  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MenuCursor {
struct MenuCursor
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_MenuCursor;

void BSTSingletonSDMBase_KillSDM_MenuCursor()
{
	if (BSTSingletonSDMBase_pinstanceS_MenuCursor)
	{
		reinterpret_cast<MenuCursor*>(BSTSingletonSDMBase_pinstanceS_MenuCursor + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_MenuCursor = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MenuCursor

// @f4 0x140d504b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MenuTopicManager {

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>
struct MenuTopicManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager) {
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->~MenuTopicManager();
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MenuTopicManager

// @f4 0x140d504e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MessageMenuManager {
extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_MessageMenuManager()
{
    if (BSTSingletonSDMBase_pinstanceS_MessageMenuManager != 0)
    {
        MessageMenuManager_dtor(BSTSingletonSDMBase_pinstanceS_MessageMenuManager);
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MessageMenuManager

// @f4 0x140d50510  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MovementAvoidBoxManager {
extern void* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_MovementAvoidBoxManager()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager != 0)
    {
        MovementAvoidBoxManager_dtor(BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager);
        BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MovementAvoidBoxManager

// @f4 0x140d50540  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MovementAvoidanceManager {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>
struct MovementAvoidanceManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager) {
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager->~MovementAvoidanceManager();
        BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MovementAvoidanceManager

// @f4 0x140d50570  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MovementNavmeshBoundsManager {
extern void* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_MovementNavmeshBoundsManager()
{
    if (BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager != 0)
    {
        MovementNavmeshBoundsManager_dtor(BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager);
        BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MovementNavmeshBoundsManager

// @f4 0x140d505a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MultiActivateManager {

extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>
struct MultiActivateManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MultiActivateManager) {
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager->~MultiActivateManager();
        BSTSingletonSDMBase_pinstanceS_MultiActivateManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MultiActivateManager

// @f4 0x140d505d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_NavMeshObstacleManager {
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_NavMeshObstacleManager()
{
    if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager != 0)
    {
        NavMeshObstacleManager_dtor(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager);
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_NavMeshObstacleManager

// @f4 0x140d50600  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Pathing {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing>>>
struct PathingSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Pathing) {
        BSTSingletonSDMBase_pinstanceS_Pathing->~Pathing();
        BSTSingletonSDMBase_pinstanceS_Pathing = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Pathing

// @f4 0x140d50630  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PipboyDataManager {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_PipboyDataManager()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyDataManager != 0)
    {
        PipboyDataManager_dtor(BSTSingletonSDMBase_pinstanceS_PipboyDataManager);
        BSTSingletonSDMBase_pinstanceS_PipboyDataManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PipboyDataManager

// @f4 0x140d50660  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PipboyManager {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager>>>
struct PipboyManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager) {
        BSTSingletonSDMBase_pinstanceS_PipboyManager->~PipboyManager();
        BSTSingletonSDMBase_pinstanceS_PipboyManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PipboyManager

// @f4 0x140d50690  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PlayerControls {
struct PlayerControls
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* BSTSingletonSDMBase_pinstanceS_PlayerControls;

void BSTSingletonSDMBase_KillSDM_PlayerControls()
{
	if (BSTSingletonSDMBase_pinstanceS_PlayerControls)
	{
		reinterpret_cast<PlayerControls*>(BSTSingletonSDMBase_pinstanceS_PlayerControls + 0x10)->Dtor(0);
		BSTSingletonSDMBase_pinstanceS_PlayerControls = 0;
	}
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PlayerControls

// @f4 0x140d506c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ProcessLists {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists>>>
struct ProcessListsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ProcessLists) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists->~ProcessLists();
        BSTSingletonSDMBase_pinstanceS_ProcessLists = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ProcessLists

// @f4 0x140d506f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_StaticAvoidNodeManager {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>
struct StaticAvoidNodeManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager) {
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager->~StaticAvoidNodeManager();
        BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_StaticAvoidNodeManager

// @f4 0x140d50720  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SubtitleManager {
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(char*);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(char*);
extern char* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_SubtitleManager()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_SubtitleManager;
    if (value1 != 0) {
        BSTValueEventSource_HUDSubtitleDisplayEvent_dtor((value1 + 0x28));
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor((value1 + 0x8));
        BSTSingletonSDMBase_pinstanceS_SubtitleManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SubtitleManager

// @f4 0x140d50760  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UI3DSceneManager {
extern void* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_UI3DSceneManager()
{
    if (BSTSingletonSDMBase_pinstanceS_UI3DSceneManager != 0)
    {
        UI3DSceneManager_dtor(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager);
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UI3DSceneManager

// @f4 0x140d50790  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UI_BSTSingletonSDMOpStaticBuffer {
extern char* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_UI_BSTSingletonSDMOpStaticBuffer()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[1](value1, 0);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UI_BSTSingletonSDMOpStaticBuffer

// @f4 0x140d507c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UIBlurManager {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* BSTSingletonSDMBase_pinstanceS_UIBlurManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>
struct UIBlurManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UIBlurManager) {
        BSTSingletonSDMBase_pinstanceS_UIBlurManager->~UIBlurManager();
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UIBlurManager

// @f4 0x140d507f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UIMessageQueue {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM_UIMessageQueue()
{
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue != 0)
    {
        UIMessageQueue_dtor(BSTSingletonSDMBase_pinstanceS_UIMessageQueue);
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UIMessageQueue

// @f4 0x140d50820  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UISaveLoadManager {

extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>
struct UISaveLoadManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager) {
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->~UISaveLoadManager();
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UISaveLoadManager

// @f4 0x140d50850  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_VATS {

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS>>>
struct VATSSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_VATS) {
        BSTSingletonSDMBase_pinstanceS_VATS->~VATS();
        BSTSingletonSDMBase_pinstanceS_VATS = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_VATS

// @f4 0x140d508c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSFootstepEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140d508f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MainStatus {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMainStatus_StageEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace ns_BSTArray_MoveItems_MainStatus

// @f4 0x140d50920  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_RangeFollowerInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RangeFollowerInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RangeFollowerInfo

// @f4 0x140d50930  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_RangeLeaderInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RangeLeaderInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RangeLeaderInfo

// @f4 0x140d50940  bscore/bstevent.h:207
namespace ns_BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify

// @f4 0x140d50c40  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerUpdateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerUpdateEvent_Notify

// @f4 0x140d50f40  bscore/bstevent.h:207
namespace ns_BSTEventSource_MainStatus_StageEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MainStatus_StageEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MainStatus_StageEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_Notify

// @f4 0x140d51240  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDSubtitleDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDSubtitleDisplayEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_Notify

// @f4 0x140d51590  bssystem/BSTMessageQueue.h:119
namespace ns_BSTCommonMessageQueue_BSPackedTask_Pop {
struct LockedCaller;
typedef bool (*LocalFn)(LockedCaller* self, void* arg);
struct LockedCaller { LocalFn* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller::CallLocked(void* aMessage) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, aMessage); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_Pop

// @f4 0x140d516d0  game/misc/Main.cpp:1946
namespace ns_CharacterCollisionMessagePlayerAdapter_ProcessEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Sent when the player is moved.  src: PC_PDB_2019 (PositionPlayerEvent)
struct PositionPlayerEvent {
    // The real value names are not known; 0 is sent before the move and 3 after it.
    enum EVENT_TYPE {
        EVENT_TYPE_0 = 0,
        EVENT_TYPE_3 = 3
    };

    EVENT_TYPE eType;
    bool bNoLoadScreen;
};

// The character collision message handler; the class is not identified yet.
struct Unknown_Handler {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0a;
};

extern Unknown_Handler* BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler;

// Pauses character collision messages while the player is repositioned.  src: PC_PDB_2019
class CharacterCollisionMessagePlayerAdapter : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d516d0
BSEventNotifyControl CharacterCollisionMessagePlayerAdapter::ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*)
{
    Unknown_ContextScope scope(0x47);
    if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_0) {
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler->unk0a = false;
    } else if (arEvent.eType == PositionPlayerEvent::EVENT_TYPE_3) {
        BSTSingletonSDMBase_pinstanceS_CharacterCollisionHandler->unk0a = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_CharacterCollisionMessagePlayerAdapter_ProcessEvent

// @f4 0x140d51810  game/misc/Main.cpp:1850
namespace ns_MovementAvoidBoxEventAdapter_ProcessEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct PositionPlayerEvent
{
    uint32_t eType;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
void MovementAvoidBoxManager_RemoveAllPendingOperations(Manager* manager, uint32_t flag) throw();

// src: RTTI (class name)
class MovementAvoidBoxEventAdapter
{
public:
    virtual void Slot0();
    virtual uint32_t ProcessEvent(const PositionPlayerEvent* event);
};

uint32_t MovementAvoidBoxEventAdapter::ProcessEvent(const PositionPlayerEvent* arEvent)
{
    ScopedMemoryContext scope(0x47);
    if (arEvent->eType == ::PositionPlayerEvent::POST_POSITION_PLAYER)
        MovementAvoidBoxManager_RemoveAllPendingOperations(BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager, MovementAvoidBoxResultSignal::RESULT_PASS);
    return Continue;
}
}   // namespace ns_MovementAvoidBoxEventAdapter_ProcessEvent

// @f4 0x140d51970  game/misc/Main.cpp:1898
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStartEvent {
// src: PC_PDB_2019 0x140d51970

enum BSEventNotifyControl
{
    kControlContinue = 0
};


class TESSleepStopEvent;
class TESWaitStartEvent;
class TESWaitStopEvent;


class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern unsigned int  BSPathManager_QInstance_local_static_guard;
    extern unsigned char instance_bForceImmediate;
    void atexit_BSPathManager_QInstance_instance_address(void);
}

extern BSPathManager BSPathManager_QInstance_instance;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS; etMemContextS = 0x47; }
    ~TlsGuard() { etMemContextS = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESSleepStartEvent const&, BSTEventSource<TESSleepStartEvent>*)
{
    {
        TlsGuard guard;
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard |= 1;
            ::new (&BSPathManager_QInstance_instance) BSPathManager();
            atexit(atexit_BSPathManager_QInstance_instance_address);
        }
    }
    instance_bForceImmediate = 1;
    return kControlContinue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStartEvent

// @f4 0x140d519e0  game/misc/Main.cpp:1908
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStopEvent {
// src: PC_PDB_2019 0x140d519e0

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int BSPathManager_QInstance_local_static_guard;
extern "C" unsigned char instance_bForceImmediate;
extern "C" char BSPathManager_QInstance_instance[];
extern "C" void* BSPathManager_ctor(void*);
extern "C" void atexit_BSPathManager_QInstance_instance_address(void);

enum BSEventNotifyControl { kBSEventNotifyControl_Continue = 0 };

struct TESSleepStopEvent;
template <class T> class BSTEventSource;

class PathManagerPositionPlayerAdapter {
public:
    virtual BSEventNotifyControl ProcessEvent(TESSleepStopEvent const& arEvent,
                                              BSTEventSource<TESSleepStopEvent>* apSource);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(
    TESSleepStopEvent const& arEvent, BSTEventSource<TESSleepStopEvent>* apSource)
{
    typedef struct { unsigned int v; } Saved;

    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 0x47;

    unsigned int flags = BSPathManager_QInstance_local_static_guard;
    if ((flags & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = flags | 1;
        BSPathManager_ctor(BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance_address);
    }

    etMemContextS = saved.v;
    instance_bForceImmediate = 0;
    return kBSEventNotifyControl_Continue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESSleepStopEvent

// @f4 0x140d51a50  game/misc/Main.cpp:1918
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStartEvent {
struct RegistryState
{
    void* entries;
    size_t count;
    size_t capacity;
    bool initialized;
    bool ready;
};

extern __declspec(thread) int32_t etMemContextS;
extern RegistryState BSPathManager_QInstance_instance;
extern uint32_t BSPathManager_QInstance_local_static_guard;

RegistryState* BSPathManager_ctor(RegistryState* registry);
int atexit_atonexit(void (*cleanup)());
void atexit_BSPathManager_QInstance_instance();

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t current)
    {
        previous = etMemContextS;
        etMemContextS = current;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

int32_t PathManagerPositionPlayerAdapter_ProcessEvent()
{
    AllocationContext context;
    context.Enter(0x47);
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit_atonexit(atexit_BSPathManager_QInstance_instance);
    }
    context.Leave();
    BSPathManager_QInstance_instance.ready = true;
    return Continue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStartEvent

// @f4 0x140d51ac0  game/misc/Main.cpp:1928
namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStopEvent {
// src: PC_PDB_2019 0x140d51ac0

enum BSEventNotifyControl
{
    kControlContinue = 0
};


class TESSleepStopEvent;
class TESWaitStartEvent;
struct TESWaitStopEvent
{
    bool bInterrupted;
};


class BSPathManager
{
public:
    BSPathManager() throw();
};

extern __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern unsigned int  BSPathManager_QInstance_local_static_guard;
    extern unsigned char instance_bForceImmediate;
    void atexit_BSPathManager_QInstance_instance_address(void);
}

extern BSPathManager BSPathManager_QInstance_instance;

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() { saved = etMemContextS; etMemContextS = 0x47; }
    ~TlsGuard() { etMemContextS = saved; }
};

class PathManagerPositionPlayerAdapter
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTEventSink<TESSleepStartEvent>
    , public BSTEventSink<TESSleepStopEvent>
    , public BSTEventSink<TESWaitStartEvent>
    , public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*);
};

BSEventNotifyControl PathManagerPositionPlayerAdapter::ProcessEvent(TESWaitStopEvent const&, BSTEventSource<TESWaitStopEvent>*)
{
    {
        TlsGuard guard;
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard |= 1;
            ::new (&BSPathManager_QInstance_instance) BSPathManager();
            atexit(atexit_BSPathManager_QInstance_instance_address);
        }
    }
    instance_bForceImmediate = 0;
    return kControlContinue;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_ProcessEvent_TESWaitStopEvent

// @f4 0x140d51b30  game/misc/Main.cpp:2060
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_PositionPlayerEvent {
struct Message
{
    int type;
};

class __declspec(novtable) Functor_IMovementControllerNPCFunctor_dtor
{
public:
    ~Functor_IMovementControllerNPCFunctor_dtor() throw();
    virtual void Call() = 0;
};

extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_ForEachMovementController(void* owner, Functor_IMovementControllerNPCFunctor_dtor* functor) throw();
void PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet(void* self) throw();

class PlayerSleepWaitMovementControllerAdapter
{
public:
    class SwitchToUnloadedSetControllerFunctor : public Functor_IMovementControllerNPCFunctor_dtor
    {
    public:
        SwitchToUnloadedSetControllerFunctor() throw() {}
        ~SwitchToUnloadedSetControllerFunctor() throw() {}
        virtual void Call();
    };

    virtual void v0();
    virtual int ProcessEvent(Message* msg);
};

int PlayerSleepWaitMovementControllerAdapter::ProcessEvent(Message* msg)
{
    int type = msg->type;
    if (type == 1)
    {
        SwitchToUnloadedSetControllerFunctor functor;
        ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_ProcessLists, &functor);
    }
    else if (type == 2)
    {
        PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet((char*)this - 0x20);
    }
    return Continue;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_PositionPlayerEvent

// @f4 0x140d51b90  game/misc/Main.cpp:2027
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStartEvent {
class PlayerSleepWaitMovementControllerAdapter;
extern "C" const unsigned char PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;

void ProcessLists_ForEachMovementController(unsigned __int64 instance, const unsigned char** functor);  // ProcessLists::ForEachMovementController  // src: PDB 1.10.155
void IMovementControllerNPCFunctor_dtor(const unsigned char** functor);  // IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor  // src: PDB 1.10.155

// PlayerSleepWaitMovementControllerAdapter::ProcessEvent  // src: PDB 1.10.155
__int64 PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStartEvent(PlayerSleepWaitMovementControllerAdapter* self, void* event, void* source)
{
    const unsigned char* functor = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_ProcessLists, &functor);
    functor = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    IMovementControllerNPCFunctor_dtor(&functor);
    return Continue;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStartEvent

// @f4 0x140d51bd0  game/misc/Main.cpp:2035
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent {
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor)
struct PlayerSleepWaitMovementControllerAdapter
{
    class SwitchToLoadedSetControllerFunctor
    {
    public:
        virtual bool operator()(const uint32_t& handle);
    };
};

// Reasoned: the list of actor handles the functor runs over (BSTArray: data at 0x40, size at 0x50).
struct PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_Manager
{
    uint8_t   unk00[0x40];
    uint32_t* handles; // 0x40
    uint64_t  unk48;
    uint32_t  count;   // 0x50
};

extern PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_Manager* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// A callback (its three arguments are not used). Switches every listed actor to its loaded-set movement controller, stopping when the functor says so.
int32_t PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent(void*, void*, void*)
{
    PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent_Manager* manager = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor functor;
    bool keepGoing = true;
    for (uint32_t i = 0; i < manager->count && keepGoing; ++i)
    {
        uint32_t handle = manager->handles[i];
        keepGoing = functor(handle);
    }
    return Continue;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESSleepStopEvent

// @f4 0x140d51c30  game/misc/Main.cpp:2043
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStartEvent {
class PlayerSleepWaitMovementControllerAdapter;
// The movement controller manager pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// The functor's vtable.  src: RTTI (SwitchToUnloadedSetControllerFunctor)
extern "C" char PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable[];

// Applies the functor to the manager.  src: traced callee
extern "C" void ProcessLists_ForEachMovementController(void* pManager, void* pFunctor);

// The functor's base destructor.  src: traced callee
extern "C" void IMovementControllerNPCFunctor_dtor(void* pFunctor);

// The functor object; only its vtable pointer is stored.  src: RTTI
struct SwitchToUnloadedSetControllerFunctor {
    void* m_pVTable;   // +0x00
};

// Applies the switch-to-unloaded functor and destroys it.
// src: RTTI (PlayerSleepWaitMovementControllerAdapter, virtual slot 1)
uint32_t PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStartEvent(PlayerSleepWaitMovementControllerAdapter* self, void* pArg1, void* pArg2)
{
    SwitchToUnloadedSetControllerFunctor functor;
    functor.m_pVTable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;

    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_ProcessLists, &functor);

    functor.m_pVTable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    IMovementControllerNPCFunctor_dtor(&functor);
    return Continue;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStartEvent

// @f4 0x140d51c70  game/misc/Main.cpp:2051
namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStopEvent {

// A handle to a reference: index and age bits.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

// A typed reference handle.  src: PC_PDB_2019 (BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

// A BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>.
struct Unknown_HandleArray {
    BSPointerHandle<Actor>& operator[](uint32_t index) { return static_cast<BSPointerHandle<Actor>*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lists of actors by process level.  src: PC_PDB_2019 (ProcessLists, 536 bytes)
class ProcessLists {
public:
    // Calls the functor for each high-process actor until it returns false.
    template <class Functor>
    void ForEachHighActor(Functor& functor)
    {
        bool keepGoing = true;
        for (uint32_t i = 0; i < HighActorHandleArray.base.size && keepGoing; ++i) {
            keepGoing = functor(HighActorHandleArray[i]);
        }
    }

    void* vtable;
    uint64_t unk08;
    uint64_t MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    uint32_t hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown_HandleArray HighActorHandleArray;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Switches the player's movement controllers around sleeping and waiting.  src: PC_PDB_2019
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>,
                                                 public BSTEventSink<TESSleepStopEvent>,
                                                 public BSTEventSink<TESWaitStartEvent>,
                                                 public BSTEventSink<TESWaitStopEvent>,
                                                 public BSTEventSink<PositionPlayerEvent> {
public:
    // Moves an actor back to its loaded movement controller set.  src: RTTI
    struct SwitchToLoadedSetControllerFunctor {
        virtual bool operator()(BSPointerHandle<Actor> hActor);  // src: PC_PDB_2019 0x140d48da0
    };

    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent& arEvent, BSTEventSource<TESSleepStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent& arEvent, BSTEventSource<TESSleepStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent& arEvent, BSTEventSource<TESWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent& arEvent, BSTEventSource<TESWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>*);
};

// src: PC_PDB_2019 0x140d51c70
BSEventNotifyControl PlayerSleepWaitMovementControllerAdapter::ProcessEvent(const TESWaitStopEvent&, BSTEventSource<TESWaitStopEvent>*)
{
    SwitchToLoadedSetControllerFunctor functor;
    BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachHighActor(functor);
    return BSEventNotify_Continue;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_ProcessEvent_TESWaitStopEvent

// @f4 0x140d51cd0  bssystem/BSTMessageQueue.h:97
#pragma push_macro("ENGINE_LOCKS_H")
namespace ns_BSTCommonMessageQueue_BSPackedTask_Push {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8


typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(&word, 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(&word, 0, 1);
}

#endif

struct BSPackedTask;


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t queueLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& aMessage)
{
    LockWord(queueLock);
    bool pushed = DoTryPush(aMessage);
    UnlockWord(queueLock);
    return pushed;
}

// src: PC_PDB_2019 0x140d51cd0
template bool BSTCommonMessageQueue<BSPackedTask>::Push(const BSPackedTask& message);
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_Push
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140d52190  bsmain/Setting.h:1131
namespace ns_SettingT_RegSettingCollection_QCollection {
extern void* SettingT_RegSettingCollection_pCollection;
void SettingT_RegSettingCollection_InitCollection();

void* SettingT_RegSettingCollection_QCollection()
{
    SettingT_RegSettingCollection_InitCollection();
    return SettingT_RegSettingCollection_pCollection;
}
}   // namespace ns_SettingT_RegSettingCollection_QCollection

// @f4 0x140d52290  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_StageEventSource_QInstance {
// src: PC_PDB_2019 0x140d52290

extern uint32_t BSTSingletonImplicit_StageEventSource_QInstance_initBarrier;
extern uint32_t BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard;
extern uint8_t atexit_BSTSingletonImplicit_instance_StageEventSource;

namespace {
struct StageEventSource {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

extern StageEventSource BSTSingletonImplicit_StageEventSource_QInstance_instance_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);
void atexit_atonexit(void* context);

uint32_t* BSTSingletonImplicit_StageEventSource_QInstance()
{
    uint32_t state = BSTSingletonImplicit_StageEventSource_QInstance_initBarrier;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_StageEventSource_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = BSTSingletonImplicit_StageEventSource_QInstance_initBarrier;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard & 1) == 0)
    {
        uint32_t flags = BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard | 1;
        BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_src[0] = 0;
        void* alloc1 = &BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator1;
        BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard = flags;
        BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_src[1] = 0;
        uint64_t source = BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator1);
        BSTArrayBase_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_array1);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator2);
        BSTArrayBase_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_array2);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator3);
        BSTArrayBase_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_array3);
        BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_bRegistered = 0;
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_StageEventSource);
    }

    uint32_t* result = (uint32_t*)&BSTSingletonImplicit_StageEventSource_QInstance_instance_src;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_StageEventSource_QInstance_initBarrier = 2;
    }
    return result;
}
}   // namespace ns_BSTSingletonImplicit_StageEventSource_QInstance

// @f4 0x140d527a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BGSFootstepEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BGSFootstepEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_RegisterSink

// @f4 0x140d52950  bscore/bstevent.h:131
namespace ns_BSTEventSource_MainStatus_StageEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MainStatus_StageEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_RegisterSink

// @f4 0x140d52b00  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink

// @f4 0x140d52cf0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140d52d50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MainStatus {
void BSTArray_RemoveFast_MainStatus(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MainStatus

// @f4 0x140d52db0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_float_BSPointerHandle {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_float_BSPointerHandle(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_float_BSPointerHandle

// @f4 0x140d52e30  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPointerHandle_Actor {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSPointerHandle_Actor(Object* object, bool abFreeMemory)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPointerHandle_Actor

// @f4 0x140d52eb0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_float_BSPointerHandle {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_float_BSPointerHandle(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_float_BSPointerHandle

// @f4 0x140d52f40  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPointerHandle_Actor {
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPointerHandle_Actor

// @f4 0x140d53350  game/misc/Main.cpp:1314
namespace ns_InitGameDataThread_Start {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* InitGameDataThread_pInstance;
extern const void* const InitGameDataThread_vftable[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void BSThread_ctor(void* thread) throw();
extern bool BSThread_Initialize(void* thread, uint32_t stackSize, const char* name) throw();

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* eventAttributes, int manualReset, int initialState, const char* name);

struct SavedContext {
    uint32_t saved;
};

struct LocalInitGameDataThread {
    const void* const* vtable;
    char baseData[0x48];
    void* startEvent;
};

// addr: 0x140d53350
// src: RTTI InitGameDataThread, PC_PDB_2019 0x140d53350 InitGameDataThread::Start
void InitGameDataThread_Start()
{
    SavedContext context;
    context.saved = etMemContextS;
    etMemContextS = 0x56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    LocalInitGameDataThread* thread = (LocalInitGameDataThread*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(LocalInitGameDataThread), 0, false);
    if (thread) {
        BSThread_ctor(thread);
        thread->vtable = InitGameDataThread_vftable;
        thread->startEvent = CreateEventA(nullptr, 1, 0, nullptr);
    } else {
        thread = nullptr;
    }
    InitGameDataThread_pInstance = thread;
    BSThread_Initialize(thread, 0x20000, "InitGameDataThread");
    etMemContextS = context.saved;
}
}   // namespace ns_InitGameDataThread_Start

// @f4 0x140d53420  game/misc/Main.cpp:1120
namespace ns_VMInitThread_Start {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// VMInitThread (anonymous namespace) vtable.  src: RTTI
extern const void* VMInitThread_vftable[];

struct InitThread
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* event;
};

void BSThread_ctor(InitThread* thread);
void BSThread_Initialize(InitThread* thread, uint32_t stackSize, const char* name);

extern InitThread* VMInitThread_pInstance;

// Creates the VM initialisation thread and starts it.
void VMInitThread_Start()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(InitThread), 0, false);
    InitThread* thread;
    if (memory)
    {
        thread = static_cast<InitThread*>(memory);
        BSThread_ctor(thread);
        thread->vtable = VMInitThread_vftable;
        thread->event = CreateEventA(0, 0, 0, 0);
    }
    else
    {
        thread = 0;
    }
    VMInitThread_pInstance = thread;
    BSThread_Initialize(thread, 0x10000, "VMInitThread");
}
}   // namespace ns_VMInitThread_Start

// @f4 0x140d534e0  game/misc/Main.cpp:2071
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet {
struct IdArray
{
    uint8_t pad00[0x40];
    uint32_t* data;         // 0x40
    uint8_t pad48[8];
    uint32_t size;          // 0x50
};

extern IdArray* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class PlayerSleepWaitMovementControllerAdapter
{
public:
    // src: RTTI (nested functor vtable)
    struct SwitchToLoadedSetControllerFunctor
    {
        virtual bool operator()(const uint32_t* id);
    };
public:
    void SwitchToLoadedSet();
};

void PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSet()
{
    IdArray* array = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor switchToLoadedSet;
    bool keepGoing = true;
    for (uint32_t i = 0; i < array->size && keepGoing; ++i)
    {
        uint32_t id = array->data[i];
        keepGoing = switchToLoadedSet(&id);
    }
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSet

// @f4 0x140d53540  game/misc/Main.cpp:2078


extern const void* const PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct Functor {
    const void* const* vtable;
};

void ProcessLists_ForEachMovementController(void* state, Functor* functor);
void IMovementControllerNPCFunctor_dtor(Functor* functor);

void PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSet()
{
    Functor functor;
    functor.vtable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    ProcessLists_ForEachMovementController(BSTSingletonSDMBase_pinstanceS_ProcessLists, &functor);
    functor.vtable = PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_vftable;
    IMovementControllerNPCFunctor_dtor(&functor);
}


// @f4 0x140d53580  game/misc/Main.cpp:1235
namespace ns_InitGameDataThread_ThreadProc {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Global;
struct Manager;
struct Queue;

extern Global BSGraphics_gRenderer;
extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void BSGraphics_Renderer_SetContext(Global* global, int value);
void Main_InitGameData();
void ArchiveManager_SetStartupFinished();
void TESDataHandler_SetMasterFileLargeBuffer(Manager* manager, int value);
Queue* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(Queue* queue, const uint32_t* value);

class InitGameDataThread
{
public:
    uint32_t InitGameDataThread_ThreadProc();
    void BSThread_SetThreadProcessor(uint32_t value);

    char pad[0x50];
    void* doneEvent;        // 0x50
};

uint32_t InitGameDataThread::InitGameDataThread_ThreadProc()
{
    BSGraphics_Renderer_SetContext(&BSGraphics_gRenderer, 0);
    BSThread_SetThreadProcessor(2);
    Main_InitGameData();
    ArchiveManager_SetStartupFinished();
    TESDataHandler_SetMasterFileLargeBuffer(BSTSingletonSDMBase_pinstanceS_TESDataHandler, -1);
    SetEvent(doneEvent);
    uint32_t message = 2;
    BSTEventSource_MainStatus_StageEvent_Notify(BSTSingletonImplicit_StageEventSource_QInstance(), &message);
    return 0;
}
}   // namespace ns_InitGameDataThread_ThreadProc

// @f4 0x140d535f0  game/misc/Main.cpp:1089
namespace ns_VMInitThread_ThreadProc {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;      // memory manager
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern char BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_CleanCompactingStore(void* manager, uint32_t arg) throw();
void* GameVM_ctor(void* source) throw();

class VMInitThread
{
public:
    uint32_t VMInitThread_ThreadProc();

    char pad00[0x50];
    void* WorkDoneEvent;        // 0x50
};

void BSThread_SetThreadProcessor(VMInitThread* thread, uint32_t arg) throw();

// Thread body: sets up the shared state under memory context 0x12, then signals the event.
uint32_t VMInitThread::VMInitThread_ThreadProc()
{
    BSThread_SetThreadProcessor(this, 3);
    ScopedMemoryContext scope(0x12);
    if (!BSTSingletonSDMBase_pinstanceS_GameVM)
        BSTSingletonSDMBase_pinstanceS_GameVM = GameVM_ctor(&BSTSingletonSDMOpStaticBuffer_GameVM_QBuffer_cBuffer);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_CleanCompactingStore(&MemoryManager_Instance_cbuffer, 0);
    SetEvent(WorkDoneEvent);
    return 0;
}
}   // namespace ns_VMInitThread_ThreadProc

// @f4 0x140d536c0  bssystem/BSTMessageQueue.h:160
namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPop {


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
    virtual bool PushInternal(const T& aMessage);
    virtual bool PopInternal(T& aMessage);

    unsigned int uiLock;    // 0x08
};

// src: PC_PDB_2019 0x140d536c0
template <>
bool BSTCommonMessageQueue<BSPackedTask>::TryPop(BSPackedTask& aMessage)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = PopInternal(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPop

// @f4 0x140d53720  bssystem/BSTMessageQueue.h:142
namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPush {
struct BSPackedTask;

// BSTCommonMessageQueue<BSPackedTask>: try-lock wrapper around the queue's locked pop (slot 5).
struct MessageQueue
{
    virtual void v0(); virtual void Push(); virtual void TryPush(); virtual void Pop(); virtual void TryPop();
    virtual bool DoTryPop(BSPackedTask& task);

    long lock;      // 0x08

    bool BSTCommonMessageQueue_BSPackedTask_TryPush(BSPackedTask& task);
};

bool MessageQueue::BSTCommonMessageQueue_BSPackedTask_TryPush(BSPackedTask& aMessage)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = DoTryPop(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }
    return result;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_TryPush

// @f4 0x140d53790  bscore/bstevent.h:166
namespace ns_BSTEventSource_BGSFootstepEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_UnregisterSink

// @f4 0x140d53930  bscore/bstevent.h:166
namespace ns_BSTEventSource_MainStatus_StageEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_MainStatus(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_MainStatus(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_UnregisterSink

// @f4 0x140d53ad0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_HUDSubtitleDisplayEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDSubtitleDisplayEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDSubtitleDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_HUDSubtitleDisplayEvent

// @f4 0x140d53cc0  game/misc/Main.cpp:1106
namespace ns_VMInitThread_WaitEnd {
extern char* VMInitThread_pInstance;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool VMInitThread_WaitEnd(char* arg0, uint32_t arg1)
{
    char* value1 = VMInitThread_pInstance;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x50));
        uint32_t value3 = arg1 | 0xffffffff;
        reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value2, value3, 0);
        char* value5 = VMInitThread_pInstance;
        if (value5 != 0) {
            char* value6 = *reinterpret_cast<char**>(value5);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value5))[0](value5, 1);
        }
        VMInitThread_pInstance = 0;
    }
    return true;
}
}   // namespace ns_VMInitThread_WaitEnd

// @f4 0x140d53d10  game/misc/Main.cpp:1257
namespace ns_InitGameDataThread_WaitFinished {
struct tagPOINT {
    long x;
    long y;
};

class HWND__;
struct tagMSG {
    HWND__* hwnd;
    unsigned int message;
    uint64_t wParam;
    int64_t lParam;
    unsigned long time;
    tagPOINT pt;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* message, void* hwnd, unsigned int filterMin, unsigned int filterMax, unsigned int removeMessage);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* message);
extern "C" __declspec(dllimport) int64_t __stdcall DispatchMessageA(const tagMSG* message);

// A worker whose completion event is waited on while the message pump keeps running.
class InitGameDataThread {
public:
    virtual ~InitGameDataThread();

    void* CriticalSection_CriticalSection_DebugInfo;
    void* unk10;
    void* CriticalSection_CriticalSection_OwningThread;
    void* CriticalSection_CriticalSection_LockSemaphore;
    void* CriticalSection_CriticalSection_SpinCount;
    void* m_ThreadHandle;
    void* m_ParentHandle;
    void* unk40;
    void* unk48;
    void* WorkDone;   // 0x50
};

extern InitGameDataThread* InitGameDataThread_pInstance;
extern bool RecordRawInputFlag;

// Waits for the background task to finish, pumping window messages meanwhile, then deletes it.
bool InitGameDataThread_WaitFinished()
{
    if (InitGameDataThread_pInstance) {
        while (InitGameDataThread_pInstance && WaitForSingleObject(InitGameDataThread_pInstance->WorkDone, 0) != 0) {
            Sleep(0);
            tagMSG msg;
            memset(&msg, 0, sizeof(msg));
            RecordRawInputFlag = false;
            while (PeekMessageA(&msg, 0, 0, 0, 1)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
            RecordRawInputFlag = true;
        }
        delete InitGameDataThread_pInstance;
        InitGameDataThread_pInstance = 0;
    }
    return true;
}
}   // namespace ns_InitGameDataThread_WaitFinished

// @f4 0x140d53eb0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_float_TESObjectREFR {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_float(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_float_TESObjectREFR

// @f4 0x142a9f220  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main

// @f4 0x142a9f250  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Main {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Main()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Main

// @f4 0x142a9f260  bscore/BSTScatterTable.h:163
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Main {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Main

// @f4 0x142a9f2b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Main

// @f4 0x142a9f2c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_Main

// @f4 0x142a9f2d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_Main

// @f4 0x142a9f2e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_Main

// @f4 0x142a9f2f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Main

// @f4 0x142a9f300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Main
