// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <string.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSSoundHandle.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESFileContainer.h"
#include "NiPoint3A.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "shared/QUEST_DATA.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/SubgraphIdentifier.h"
#include "types/NiNode.h"
#include "types/BaseExtraList.h"
#include "types/NiRTTI.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "types/NiCollisionObject.h"
#include "types/TaskQueueInterface.h"
#include "types/ScrapHeap.h"
#include "types/BGSRefAlias.h"
#include "types/BGSRefAliasInstanceData.h"
#include "types/BSMagicShaderParticles.h"
#include "types/BGSMaterialType.h"
#include "havok_base.h"
#include "types/DoorTeleportData.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESFaction.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundCategory.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TESPackage.h"
#include "types/BGSBaseAlias.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLocation.h"
#include "types/BGSMessage.h"
#include "types/TESRace.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/DialogueItem.h"
#include "types/BGSSaveLoadFormHeader.h"

// @f4 0x1400b71e0  shared/extradata/ExtraDataObjects.cpp:164
namespace ns_ExtraAnimGraphManager_dtor {
struct BSAnimationGraphManager { virtual ~BSAnimationGraphManager(); long rc; };
struct Ptr { BSAnimationGraphManager* p;
  void Reset() { BSAnimationGraphManager* o = p; if (o) { p = 0; if (_InterlockedDecrement(&o->rc) == 0) delete o; } }
  ~Ptr() { BSAnimationGraphManager* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraAnimGraphManager : BSExtraData { Ptr ptr; virtual ~ExtraAnimGraphManager(); };
// src: RTTI
ExtraAnimGraphManager::~ExtraAnimGraphManager() { ptr.Reset(); }
}   // namespace ns_ExtraAnimGraphManager_dtor

// @f4 0x1400b8170  shared/extradata/ExtraDataObjects.cpp:873
namespace ns_ExtraTeleport_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

void DoorTeleportData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraTeleport : public BSExtraData
{
public:
    virtual ~ExtraTeleport();

    DoorTeleportData* teleportData;
};

ExtraTeleport::~ExtraTeleport()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        DoorTeleportData_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_ExtraTeleport_dtor

// @f4 0x1400b8270  shared/extradata/ExtraDataObjects.cpp:901
namespace ns_ExtraMapMarker_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

void MapMarkerData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraMapMarker : public BSExtraData
{
public:
    virtual ~ExtraMapMarker();

    DoorTeleportData* teleportData;
};

ExtraMapMarker::~ExtraMapMarker()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        MapMarkerData_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_ExtraMapMarker_dtor

// @f4 0x1400b8f70  shared/extradata/ExtraDataObjects.cpp:1410
namespace ns_ExtraRagDollData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

void RagDollData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraRagDollData : public BSExtraData
{
public:
    virtual ~ExtraRagDollData();

    DoorTeleportData* teleportData;
};

ExtraRagDollData::~ExtraRagDollData()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        RagDollData_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_ExtraRagDollData_dtor

// @f4 0x1400b91c0  shared/extradata/ExtraDataObjects.cpp:1520
namespace ns_ExtraUsedMarkers_SetMarkerUsed {
// Marks or clears an actor's use of one furniture marker of the owning reference.

extern __declspec(thread) uint32_t etMemContextS; // current allocation context of this thread

// src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    // Handles are returned through a hidden pointer, as in the game's calls.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (symbol map)
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 (class name)
struct MarkerUsedData {
    BSPointerHandle<Actor> hActor;  // src: reasoned name
    uint32_t uiMarkerIndex;         // src: reasoned name
    float fTimeStamp;               // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t move = tail < count ? tail : count;
        MoveItems(this->data, index, size - move, move, sizeof(T));
        size -= count;
    }

    template <class A1, class A2, class A3>
    uint32_t Add(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            ConstructItems(index, 1, a1, a2, a3);
        }
        return index;
    }

private:
    template <class A1, class A2, class A3>
    void ConstructItems(uint32_t index, uint32_t count, A1 a1, A2 a2, A3 a3);
};

// Sets the thread's allocation context for the lifetime of the scope.
struct MemoryContextScope {
    MemoryContextScope(uint32_t uiContext) : uiSaved(etMemContextS) { etMemContextS = uiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};


// src: PC_PDB_2019 (class name)
class ExtraUsedMarkers : public BSExtraData {
public:
    void SetMarkerUsed(unsigned int auiMarkerIndex, Actor& arActor, bool abVal);

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

// src: PC_PDB_2019 0x1400b91c0
void ExtraUsedMarkers::SetMarkerUsed(unsigned int auiMarkerIndex, Actor& arActor, bool abVal)
{
    MemoryContextScope scope(0x5e);

    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < UsedMarkerArray.size; ++i) {
        MarkerUsedData& data = UsedMarkerArray[i];
        if (auiMarkerIndex == data.uiMarkerIndex && arActor.GetHandle().handle.handle == data.hActor.handle.handle) {
            if (!abVal) {
                UsedMarkerArray.RemoveFast(i);
            }
            bFound = true;
        }
    }

    if (!bFound && abVal) {
        UsedMarkerArray.Add(auiMarkerIndex, &arActor, 0.0f);
    }
}
}   // namespace ns_ExtraUsedMarkers_SetMarkerUsed

// @f4 0x1400b9450  shared/extradata/ExtraDataObjects.cpp:1596
namespace ns_ExtraReservedMarkers_SetMarkerReserved {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const Handle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// The empty handle (placeholder name: not in the symbols; its type as the untyped base is reasoned from the copy
// the conditional makes of the returned handle).
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
// The current game time in hours, and the two reservation lengths (placeholder names).
extern float AITimer_fTimer;
extern float real_4f9502f9;
extern float fReservationExpirationSeconds_uValue_str;

// Files the allocations made while it lives under one memory context (reasoned name: the type is not in the symbols).
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// The engine's array template, cut down to what this function uses (iterator and begin/end are reasoned names).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T* ptr;
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size); }

    // BSTArray::Add<unsigned int, Actor*, float> (symbols): grows the array by one and builds the item in place.
    template <class A1, class A2, class A3>
    uint32_t Add(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
        return uiIndex;
    }
};

// One reserved marker: who holds it and until when.  src: PC_PDB_2019 (names of the type and constructor)
struct MarkerUsedData {
    MarkerUsedData(unsigned int auiMarkerIndex, Actor* apActor, float afTime)
        : hActor(apActor ? apActor->GetActorHandle() : BSUntypedPointerHandle_21_5_hNull), uiMarkerIndex(auiMarkerIndex), fReservedUntil(-FLT_MAX)
    {
        fReservedUntil = AITimer_fTimer + afTime;
    }
    // Gives the marker to a new holder (reasoned name).
    void Set(Actor* apActor, float afTime)
    {
        hActor = apActor ? apActor->GetActorHandle() : BSUntypedPointerHandle_21_5_hNull;
        fReservedUntil = AITimer_fTimer + afTime;
    }

    BSPointerHandle<Actor> hActor;      // 0x0 (field names are guesses)
    unsigned int uiMarkerIndex;         // 0x4
    float fReservedUntil;               // 0x8
};


class ExtraReservedMarkers : public BSExtraData {
public:
    void SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abVal);

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> ReservedMarkerArray;   // 0x18
};

// src: PC_PDB_2019 0x1400b9450
void ExtraReservedMarkers::SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abVal)
{
    MemoryContextScope kContext(94);
    // abVal picks the longer or the shorter reservation (the meaning of the two lengths is a guess).
    float fTime = abVal ? real_4f9502f9 : fReservationExpirationSeconds_uValue_str;
    bool bFound = false;
    for (MarkerUsedData& kData : ReservedMarkerArray) {
        if (auiMarkerIndex == kData.uiMarkerIndex) {
            kData.Set(apActor, fTime);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        BSTArray<MarkerUsedData, BSTArrayHeapAllocator>& kArray = ReservedMarkerArray;
        kArray.Add(auiMarkerIndex, apActor, fTime);
    }
}
}   // namespace ns_ExtraReservedMarkers_SetMarkerReserved

// @f4 0x1400b9930  shared/extradata/ExtraDataObjects.cpp:1648
namespace ns_ExtraRunOncePacks_AddRunOncePack {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool zeroed);

class TESPackage;
struct RunOncePackage {
    void* pPackage;
    bool cday;
};

struct ListNode {
    RunOncePackage* item;
    ListNode* next;

    ListNode(RunOncePackage* first)
    {
        item = first;
        next = 0;
    }
};

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

struct ExtraRunOncePacks {
    char pad_00[0x18];
    ListNode* pPackageList;
    void AddRunOncePack(TESPackage* key, bool flag);
};

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

static void* AllocateNode()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, 0, false);
}

void ExtraRunOncePacks::AddRunOncePack(TESPackage* apPack, bool acDay)
{
    AllocationTagScope scope(0x5e);

    RunOncePackage* entry = 0;
    for (ListNode* node = pPackageList; node; node = node->next) {
        entry = node->item;
        if (!entry)
            break;
        if (entry->pPackage == apPack)
            goto done;
    }

    entry = static_cast<RunOncePackage*>(AllocateNode());
    ListNode* head = pPackageList;
    if (entry) {
        if (head->item) {
            void* memory = AllocateNode();
            ListNode* node = memory ? new (memory) ListNode(head->item) : 0;
            node->next = head->next;
            head->next = node;
            head->item = entry;
        } else {
            head->item = entry;
        }
    }
done:
    entry->pPackage = apPack;
    entry->cday = acDay;
}

}   // namespace ns_ExtraRunOncePacks_AddRunOncePack

// @f4 0x1400ba060  shared/extradata/ExtraDataObjects.cpp:1849
namespace ns_ExtraLinkedRef_SetLinkedRef {


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->QBuffer()); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size; }
};


extern BGSKeyword* WorkshopStackedItemParentObject_pForm;   // a default keyword whose links are saved by form id
extern BGSKeyword* WorkshopAcousticSpaceKeyword_DO_pForm;   // a second one

// src: PC_PDB_2019 (ExtraLinkedRef: the linked references by keyword; the flag at 0x38 is reasoned)
class ExtraLinkedRef : public BSExtraData
{
public:
    // One link: its keyword and the reference (or, before it is resolved, the reference's form id).
    struct LinkedRef
    {
        explicit LinkedRef(BGSKeyword* apKeyword) : pKeyword(apKeyword) {}

        BGSKeyword* pKeyword;   // 0x0
        TESObjectREFR* pRef;    // 0x8
    };

    void SetLinkedRef(BGSKeyword* apKeyword, TESObjectREFR* apRef, bool abKeepPointer);

    BSTSmallArray<LinkedRef, 1> kLinkedRefs;   // 0x18
    bool bStoreFormIDs;                        // 0x38
};

// Sets the reference linked by the keyword, adding the link if there is none; unless asked to keep the pointer, a link
// that is stored by form id keeps the reference's form id.
// src: PC_PDB_2019 0x1400ba060
void ExtraLinkedRef::SetLinkedRef(BGSKeyword* apKey, TESObjectREFR* apRef, bool aIsFormID)
{
    if (!aIsFormID)
    {
        bool bByFormID = bStoreFormIDs;
        if (!bByFormID)
        {
            BGSKeyword* const pFirst = WorkshopStackedItemParentObject_pForm;
            BGSKeyword* const pSecond = WorkshopAcousticSpaceKeyword_DO_pForm;
            bByFormID = (pFirst && apKey == pFirst) || (pSecond && apKey == pSecond);
        }
        if (bByFormID)
            apRef = reinterpret_cast<TESObjectREFR*>(static_cast<unsigned __int64>(apRef ? apRef->iFormID : 0));
    }
    LinkedRef* pLink = 0;
    for (LinkedRef* pIt = kLinkedRefs.begin(), *pEnd = kLinkedRefs.end(); pIt != pEnd; ++pIt)
    {
        if (pIt->pKeyword == apKey)
        {
            pLink = pIt;
            break;
        }
    }
    if (!pLink)
    {
        BSTSmallArray<LinkedRef, 1>& rLinkedRefs = kLinkedRefs;   // Q14: the append goes through a reference to the array, which orders the functor set-up as in the game
        const unsigned int uiCapacity = rLinkedRefs.uiAllocSize;
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(LinkedRef)> > kAllocFunctor(&rLinkedRefs);
        const unsigned int uiIndex = rLinkedRefs.AddUninitialized(kAllocFunctor, uiCapacity, sizeof(LinkedRef));
        if (uiIndex == static_cast<unsigned int>(-1))
            return;
        pLink = new (&static_cast<LinkedRef*>(kLinkedRefs.QBuffer())[uiIndex]) LinkedRef(apKey);
        if (!pLink)
            return;
    }
    pLink->pRef = apRef;
}
}   // namespace ns_ExtraLinkedRef_SetLinkedRef

// @f4 0x1400ba510  shared/extradata/ExtraDataObjects.cpp:1753
namespace ns_ExtraLinkedRefChildren_ctor {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The block of a small array that starts in the object itself.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmallArrayHeapAllocator {
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    uint8_t local[0x14];
};

// The references linked to this one.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraLinkedRefChildren : public BSExtraData {
public:
    ExtraLinkedRefChildren();
    ~ExtraLinkedRefChildren();

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void BSTArrayBase_ctor(void* array);

    BSTSmallArrayHeapAllocator allocator;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
ExtraLinkedRefChildren::ExtraLinkedRefChildren() : BSExtraData(0x51)
{
    BSTArrayBase_ctor(&size);
}
}   // namespace ns_ExtraLinkedRefChildren_ctor

// @f4 0x1400bad50  shared/extradata/ExtraDataObjects.cpp:2174
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ExtraActivateRef_CompareImpl {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400bad50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types below)

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, assignments, dereference,
// conversion, getPtr, comparisons, Acquire and Release); the bodies as the game's own copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};



// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer, its parameters, the const overload this function calls)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
class TESObjectREFR;
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class TESObjectREFR: bases, GetHandle); layout from the PDB records of its bases
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// src: PDB 1.10.155 (struct REF_ACTIVATE_DATA: members at their offsets, the size 0x8)
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;
};

template <class T>
unsigned int CountSimpleListItems(const BSSimpleList<T>& arList)
{
    unsigned int uiCount = 0;
    for (const BSSimpleList<T>* pNode = &arList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item)
            ++uiCount;
    }
    return uiCount;
}

// src: PDB 1.10.155 (class ExtraActivateRef: base, CompareImpl and its parameter, members at their offsets, the size 0x30)
class ExtraActivateRef : public BSExtraData
{
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    const REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef) const;

    unsigned char cActivateFlags;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;
};


const REF_ACTIVATE_DATA* ExtraActivateRef::GetData(TESObjectREFR* apRef) const
{
    const REF_ACTIVATE_DATA* pFoundData = 0;
    if (apRef)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHandle = apRef->GetHandle();
        for (const BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &ParentList; pNode && (pNode->m_pkNext || pNode->m_item); pNode = pNode->m_pkNext)
        {
            REF_ACTIVATE_DATA* pData = pNode->m_item;
            if (pData->hActivateRef == hHandle)
            {
                pFoundData = pData;
                break;
            }
        }
    }
    return pFoundData;
}

bool ExtraActivateRef::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraActivateRef& rCompare = static_cast<const ExtraActivateRef&>(arCompare);
    bool bDifferent; // Q14: the single result flag, kept for the bytes (the PDB lists no such local)
    if (cActivateFlags != rCompare.cActivateFlags || CountSimpleListItems(ParentList) != CountSimpleListItems(rCompare.ParentList))
        bDifferent = true;
    else
    {
        bDifferent = false;
        const BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &ParentList; // Q14: the current list node, kept for the bytes (the PDB lists no such local)
        while (pNode && (pNode->m_pkNext || pNode->m_item) && !bDifferent)
        {
            REF_ACTIVATE_DATA* pData = pNode->m_item; // Q14: the current entry, kept for the bytes (the PDB lists no such local)
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdataref(pData->hActivateRef);
            const REF_ACTIVATE_DATA* pFound = rCompare.GetData(spdataref); // Q14: the found entry, kept for the bytes (the PDB lists no such local)
            if (pFound && !memcmp(pFound, pData, sizeof(REF_ACTIVATE_DATA)))
                pNode = pNode->m_pkNext;
            else
                bDifferent = true;
        }
    }
    return bDifferent;
}
}   // namespace ns_ExtraActivateRef_CompareImpl
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x1400baf60  shared/extradata/ExtraDataObjects.cpp:2323
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraReflectedRefs_Copy {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T, class HandleType>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int N, int M>
class BSUntypedPointerHandle {};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void SetCapacity(uint32_t auiCap)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCap, sizeof(T));
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->QBuffer()) + index) T(item);
        return index;
    }
};

class ExtraReflectedRefs : public BSExtraData {
public:
    void ClearReferenceData();
    void Copy(BSExtraData* apCopy);

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400baf60
void ExtraReflectedRefs::Copy(BSExtraData* apCopy)
{
    AutoMemContext memContext(0x5e);
    if (cEtype != apCopy->cEtype)
        return;

    ClearReferenceData();
    ExtraReflectedRefs* pSrc = static_cast<ExtraReflectedRefs*>(apCopy);
    uint32_t uiNeeded = RefList.size + pSrc->RefList.size;
    uint32_t uiCap = RefList.QAllocSize();
    RefList.SetCapacity(uiCap > uiNeeded ? uiCap : uiNeeded);
    for (uint32_t i = 0; i < pSrc->RefList.size; ++i) {
        const ObjectRefHandle* pData = static_cast<const ObjectRefHandle*>(pSrc->RefList.QBuffer());
        RefList.Add(pData[i]);
    }
}
}   // namespace ns_ExtraReflectedRefs_Copy
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400bb300  shared/extradata/ExtraDataObjects.cpp:2222
namespace ns_ExtraReflectorRefs_InitItem {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

class TESFile;
class TESObjectREFR;

// src: PC_PDB_2019 (class layout)
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    TESFile** SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList
{
public:
    void SetReflectsRef(BSPointerHandle<TESObjectREFR> ahRef, bool abReflects);
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class layout); the base class data between 0x20 and 0x100 is not used here.
class BGSInventoryList;
class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown20;   // meaning unknown (base class data)
    uint64_t uiUnknown28;   // meaning unknown (base class data)
    uint64_t uiUnknown30;   // meaning unknown (base class data)
    uint64_t uiUnknown38;   // meaning unknown (base class data)
    uint64_t uiUnknown40;   // meaning unknown (base class data)
    uint64_t uiUnknown48;   // meaning unknown (base class data)
    uint64_t uiUnknown50;   // meaning unknown (base class data)
    uint64_t uiUnknown58;   // meaning unknown (base class data)
    uint64_t uiUnknown60;   // meaning unknown (base class data)
    uint64_t uiUnknown68;   // meaning unknown (base class data)
    uint64_t uiUnknown70;   // meaning unknown (base class data)
    uint64_t uiUnknown78;   // meaning unknown (base class data)
    uint64_t uiUnknown80;   // meaning unknown (base class data)
    uint64_t uiUnknown88;   // meaning unknown (base class data)
    uint64_t uiUnknown90;   // meaning unknown (base class data)
    uint64_t uiUnknown98;   // meaning unknown (base class data)
    uint64_t uiUnknownA0;   // meaning unknown (base class data)
    uint64_t uiUnknownA8;   // meaning unknown (base class data)
    uint64_t uiUnknownB0;   // meaning unknown (base class data)
    TESObjectCELL* pParentCell;      // 0xB8
    uint64_t uiDataC0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataC8;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataD0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataD8;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataE0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataE8;      // OBJ_REFR data, meaning unknown
    LOADED_REF_DATA* pLoadedData;      // 0xF0 LOADED_REF_DATA*
    BGSInventoryList* pInventoryList;   // 0xF8 BGSInventoryList*
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue (not bound in the symbol map)


// src: PC_PDB_2019 (class layout)
class ExtraReflectorRefs : public BSExtraData
{
public:
    void InitItem(TESForm* apOwner);

    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400bb300
void ExtraReflectorRefs::InitItem(TESForm* apOwner)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(94), false, 0, 0);
    for (unsigned int i = 0; i < RefList.size; ++i)
    {
        unsigned int uitempint = RefList[i].uiHandle;
        TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
        TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
        if (pRef && TESObjectREFR_GetRefPersists(pRef))
        {
            pRef->spExtraList->SetReflectsRef(static_cast<TESObjectREFR*>(apOwner)->GetHandle(), true);
            RefList[i] = pRef->GetHandle();
        }
        else
        {
            RefList.Remove(i, 1);
            --i;
        }
    }
}
}   // namespace ns_ExtraReflectorRefs_InitItem

// @f4 0x1400bb460  shared/extradata/ExtraDataObjects.cpp:2462
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraReflectorRefs_Copy {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T, class HandleType>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int N, int M>
class BSUntypedPointerHandle {};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void SetCapacity(uint32_t auiCap)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCap, sizeof(T));
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->QBuffer()) + index) T(item);
        return index;
    }
};

class ExtraReflectorRefs : public BSExtraData {
public:
    void ClearReferenceData();
    void Copy(BSExtraData* apCopy);

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400bb460
void ExtraReflectorRefs::Copy(BSExtraData* apCopy)
{
    AutoMemContext memContext(0x5e);
    if (cEtype != apCopy->cEtype)
        return;

    ClearReferenceData();
    ExtraReflectorRefs* pSrc = static_cast<ExtraReflectorRefs*>(apCopy);
    uint32_t uiNeeded = RefList.size + pSrc->RefList.size;
    uint32_t uiCap = RefList.QAllocSize();
    RefList.SetCapacity(uiCap > uiNeeded ? uiCap : uiNeeded);
    for (uint32_t i = 0; i < pSrc->RefList.size; ++i) {
        const ObjectRefHandle* pData = static_cast<const ObjectRefHandle*>(pSrc->RefList.QBuffer());
        RefList.Add(pData[i]);
    }
}
}   // namespace ns_ExtraReflectorRefs_Copy
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400bb700  shared/extradata/ExtraDataObjects.cpp:2495
namespace ns_ExtraReflectorRefs_AddReference {
// src: PC_PDB_2019 0x1400bb700
// ExtraReflectorRefs::AddReference: adds the reference's handle to the reflector list unless it is already there
// (allocations made meanwhile are tagged with memory context 0x5e).

extern __declspec(thread) int etMemContextS;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(int aiContext) : iOldContext(etMemContextS) { etMemContextS = aiContext; }
    ~BSAutoMemContext() { etMemContextS = iOldContext; }

    int iOldContext;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    U kHandle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& arItem);

    int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        int iIndex = -1;
        for (unsigned int i = auiStart; i < size && iIndex == -1; ++i)
        {
            if (((T*)this->data)[i] == arItem)
                iIndex = i;
        }
        return iIndex;
    }
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class ExtraReflectorRefs
{
public:
    void AddReference(TESObjectREFR* apRef);

    char pad00[0x18];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> RefList;
};

void ExtraReflectorRefs::AddReference(TESObjectREFR* apRef)
{
    BSAutoMemContext kContext(0x5e);
    if (apRef)
    {
        if (RefList.Find(apRef->GetHandle()) == -1)
            RefList.Add(apRef->GetHandle());
    }
}
}   // namespace ns_ExtraReflectorRefs_AddReference

// @f4 0x1400bcae0  shared/extradata/ExtraDataObjects.cpp:2911
namespace ns_ExtraSavedAnimation_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
inline void Free(void* p) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); MemoryManager_Instance_cbuffer.Deallocate(p, false); }
struct BGSLoadGameSubBuffer { void* p; ~BGSLoadGameSubBuffer() { Free(p); p = 0; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraSavedAnimation : BSExtraData { BGSLoadGameSubBuffer data; virtual ~ExtraSavedAnimation(); };
// src: RTTI
ExtraSavedAnimation::~ExtraSavedAnimation() {}
}   // namespace ns_ExtraSavedAnimation_dtor

// @f4 0x1400bcbe0  shared/extradata/ExtraDataObjects.cpp:2926
namespace ns_ExtraSavedHavokData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
inline void Free(void* p) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); MemoryManager_Instance_cbuffer.Deallocate(p, false); }
struct BGSLoadGameSubBuffer { void* p; ~BGSLoadGameSubBuffer() { Free(p); p = 0; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraSavedHavokData : BSExtraData { BGSLoadGameSubBuffer data; virtual ~ExtraSavedHavokData(); };
// src: RTTI
ExtraSavedHavokData::~ExtraSavedHavokData() {}
}   // namespace ns_ExtraSavedHavokData_dtor

// @f4 0x1400bcd00  shared/extradata/ExtraDataObjects.cpp:2941
namespace ns_ExtraFriendHits_AddHit {
// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Current game time stamp (bss, runtime-initialized).
extern float AITimer_fTimer;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

struct AITimeStamp {
    float fTime;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* p = &static_cast<T*>(this->data)[index];
            if (p) {
                *p = item;
            }
        }
    }
};


class ExtraFriendHits : public BSExtraData {
public:
    void RemoveOldHits();
    void AddHit();

    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;
};

// src: PC_PDB_2019 0x1400bcd00
void ExtraFriendHits::AddHit() {
    ScopedMemoryContext kContext(0x5e);
    RemoveOldHits();
    float fNow = AITimer_fTimer;
    int iCount = Hits.GetSize();
    if (iCount > 0) {
        AITimeStamp frecentHitTimeStamp = Hits[iCount - 1];
        if (!(fNow - frecentHitTimeStamp.fTime >= 0.5f)) {
            return;
        }
    }
    AITimeStamp ftimeStamp;
    ftimeStamp.fTime = fNow;
    Hits.push_back(ftimeStamp);
}
}   // namespace ns_ExtraFriendHits_AddHit

// @f4 0x1400bd540  shared/extradata/ExtraDataObjects.cpp:3160
namespace ns_ExtraFactionChanges_AddToFaction {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


struct FACTION_RANK {
    bool operator==(const TESFaction* apFaction) const { return faction == apFaction; }

    TESFaction* faction;
    char rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }

    template <class A1, class A2>
    uint32_t Add(A1, A2);
};


class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;

    void AddToFaction(TESFaction* apFaction, int aiRank);
};

// src: PC_PDB_2019 0x1400bd540
void ExtraFactionChanges::AddToFaction(TESFaction* apFaction, int aiRank)
{
    AutoMemContext memContext(0x5E);
    FACTION_RANK* it = FactionChangesA.begin();
    FACTION_RANK* end = FactionChangesA.end();
    bool bFound = false;
    for (; it != end; ++it) {
        bFound = *it == apFaction;
        if (bFound)
            break;
    }
    if (bFound)
        it->rank = static_cast<char>(aiRank);
    else
        FactionChangesA.Add<TESFaction*, char>(apFaction, static_cast<char>(aiRank));
}
}   // namespace ns_ExtraFactionChanges_AddToFaction

// @f4 0x1400bd740  shared/extradata/ExtraDataObjects.cpp:3206
namespace ns_ExtraFactionChanges_ExpelFromAllFactions {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFaction;
struct FACTION_RANK {
    TESFaction* pFaction;
    char cRank;
    FACTION_RANK(const FACTION_RANK& other) : pFaction(other.pFaction), cRank(other.cRank) {}
    FACTION_RANK(TESFaction* faction, char rank) : pFaction(faction), cRank(rank) {}
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* current;
        iterator(T* value) : current(value) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T*>(data); }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
    void Add(const T& value) {
        HeapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
};
class TESBoundAnimObject : public TESForm {
public:
    char boundState[0x48];
};
class TESActorBaseData : public BaseFormComponent {
public:
    char actorFields[0x48];
    BSTArray<FACTION_RANK> FactionsA;
};
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK> FactionChangesA;
    TESFaction* pCrimeFaction;

    __forceinline void SetFactionRankImpl(TESFaction* apFaction, char acRank) {
        MemoryContextScope context(0x5e);
        bool found = false;
        for (FACTION_RANK& entry : FactionChangesA) {
            found = (entry.pFaction == apFaction);
            if (found) {
                entry.cRank = acRank;
                break;
            }
        }
        if (!found)
            FactionChangesA.Add(FACTION_RANK(apFaction, acRank));
    }
    __forceinline void SetFactionRank(TESFaction* apFaction, char acRank) {
        MemoryContextScope context(0x5e);
        if (apFaction)
            SetFactionRankImpl(apFaction, acRank);
    }
    void ExpelFromAllFactions(TESActorBase* apActorBase);
};

// src: PC_PDB_2019 0x1400bd740
void ExtraFactionChanges::ExpelFromAllFactions(TESActorBase* apActorBase)
{
    MemoryContextScope context(0x5e);
    for (FACTION_RANK& rank : apActorBase->FactionsA)
        SetFactionRank(rank.pFaction, -1);
    for (FACTION_RANK& rank : FactionChangesA)
        rank.cRank = -1;
}
}   // namespace ns_ExtraFactionChanges_ExpelFromAllFactions

// @f4 0x1400be1b0  shared/extradata/ExtraDataObjects.cpp:718
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExtraGuardedRefData_AddGuard {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};


// The guards watching a reference (layout from the 2019 PC symbols; GuardInfo's field names are reasoned from
// AddGuard's parameter names).
class ExtraGuardedRefData : public BSExtraData
{
public:
    // One guard (0x18 bytes).
    struct GuardInfo
    {
        unsigned int     uiGuardFormID;           // 0x00
        unsigned __int64 iGuardActiveTimeStamp;   // 0x08
        bool             bOldStyleGuardPackage;   // 0x10
    };

    void AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);

protected:
    // FindGuardByFormIDFunc (see its definition below).
    static bool FindGuardByFormIDFunc(const GuardInfo& arGuard, const unsigned int& auiFormID);

public:
    BSTArray<GuardInfo, BSTArrayHeapAllocator> Guards;   // 0x18
};

// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline unsigned int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// Adds one uninitialised item at the end and gives its index (the array's inline helper).
template <class T, class A>
inline unsigned int AddOneUninitialized(BSTArray<T, A>& arArray)
{
    BSTArrayAllocatorFunctor<A> allocator(&arArray);
    return arArray.AddUninitialized(allocator, arArray.QAllocSize(), sizeof(T));
}

// ExtraGuardedRefData::FindGuardByFormIDFunc: tells whether this guard is the actor with the given form ID.
// AddGuard's code shows that its body is known where AddGuard is compiled (the form ID stays in a register across
// the calls), so its body is carried here under its address (the shared file placement is reasoned).
bool ExtraGuardedRefData::FindGuardByFormIDFunc(const GuardInfo& arGuard, const unsigned int& auiFormID)
{
    return arGuard.uiGuardFormID == auiFormID;
}

// src: PC_PDB_2019 0x1400be1b0
void ExtraGuardedRefData::AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage)
{
    MemoryContextScope memoryContext(0x5E);
    unsigned int inumID = apActor->iFormID;
    unsigned int uiIndex = FindIndexInArray(Guards, &FindGuardByFormIDFunc, inumID);
    if (uiIndex == 0xFFFFFFFF)
        uiIndex = AddOneUninitialized(Guards);
    GuardInfo& rGuard = static_cast<GuardInfo*>(Guards.QBuffer())[uiIndex];
    rGuard.uiGuardFormID = inumID;
    rGuard.iGuardActiveTimeStamp = aiTimestamp;
    rGuard.bOldStyleGuardPackage = abOldStyleGuardPackage;
}
}   // namespace ns_ExtraGuardedRefData_AddGuard
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400be2b0  shared/extradata/ExtraDataObjects.cpp:742
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExtraGuardedRefData_RemoveGuard {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};


// The guards watching a reference (layout from the 2019 PC symbols).
class ExtraGuardedRefData : public BSExtraData
{
public:
    // One guard (0x18 bytes); only the form ID is modelled here.
    struct GuardInfo
    {
        unsigned int uiFormID;   // 0x00: the guard actor's form ID
        unsigned int unk04;
        void*        unk08;
        void*        unk10;
    };

    void RemoveGuard(Actor* apActor);

protected:
    // FindGuardByFormIDFunc (see its definition below).
    static bool FindGuardByFormIDFunc(const GuardInfo& arGuard, const unsigned int& auiFormID);

public:
    BSTArray<GuardInfo, BSTArrayHeapAllocator> Guards;   // 0x18
};


// Index of the first item the predicate accepts, or -1 (the array's inline search). The predicate is called through
// the helper's own copy of the pointer.
template <class T, class A, class K>
inline int FindIndexInArray(BSTArray<T, A>& arArray, bool (*apFunc)(const T&, const K&), const K& arKey)
{
    bool (*pFunc)(const T&, const K&) = apFunc;
    int iIndex = -1;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && iIndex == -1; ++i)
    {
        if (pFunc(static_cast<T*>(arArray.QBuffer())[i], arKey))
            iIndex = i;
    }
    return iIndex;
}

// Removes auiCount items at auiIndex by moving the last items into the gap (the array's inline fast removal).
template <class T, class A>
inline void RemoveFastFromArray(BSTArray<T, A>& arArray, unsigned int auiIndex, unsigned int auiCount)
{
    const unsigned int uiTail = arArray.size - auiIndex - auiCount;
    const unsigned int uiMove = uiTail < auiCount ? uiTail : auiCount;
    arArray.MoveItems(arArray.QBuffer(), auiIndex, arArray.size - uiMove, uiMove, sizeof(T));
    arArray.size -= auiCount;
}

// ExtraGuardedRefData::FindGuardByFormIDFunc: tells whether this guard is the actor with the given form ID.
// RemoveGuard's code shows that its body is known where RemoveGuard is compiled (the array's size stays in a register
// across the calls), so its body is carried here under its address (the shared file placement is reasoned).
bool ExtraGuardedRefData::FindGuardByFormIDFunc(const GuardInfo& arGuard, const unsigned int& auiFormID)
{
    return arGuard.uiFormID == auiFormID;
}

// src: PC_PDB_2019 0x1400be2b0
void ExtraGuardedRefData::RemoveGuard(Actor* apActor)
{
    MemoryContextScope memoryContext(0x5E);
    if (apActor)
    {
        const unsigned int inumID = apActor->iFormID;
        const int iIndex = FindIndexInArray(Guards, &FindGuardByFormIDFunc, inumID);
        if (iIndex != -1)
            RemoveFastFromArray(Guards, iIndex, 1);
    }
}
}   // namespace ns_ExtraGuardedRefData_RemoveGuard
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400be7d0  shared/extradata/ExtraDataObjects.cpp:3355
namespace ns_ExtraSayTopicInfoOnceADay_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct SayOnceTopicInfos;

void BSSimpleList_SayOnceTopicInfos_dtor(BSSimpleList<SayOnceTopicInfos*>* pList);

inline void DeleteNode(BSSimpleList<SayOnceTopicInfos*>* pNode)
{
    if (pNode)
    {
        BSSimpleList_SayOnceTopicInfos_dtor(pNode);
        MemoryManager::GetSingleton().Deallocate(pNode, false);
    }
}

inline void RemoveHead(BSSimpleList<SayOnceTopicInfos*>* pList)
{
    BSSimpleList<SayOnceTopicInfos*>* pNext = pList->m_pkNext;
    if (pNext)
    {
        pList->m_pkNext = pNext->m_pkNext;
        pList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        DeleteNode(pNext);
    }
    else
    {
        pList->m_item = 0;
    }
}

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    virtual ~ExtraSayTopicInfoOnceADay();

    BSSimpleList<SayOnceTopicInfos*>* pListofSaidOnceTopicInfos;
};

// src: PC_PDB_2019 0x1400be7d0
ExtraSayTopicInfoOnceADay::~ExtraSayTopicInfoOnceADay()
{
    BSSimpleList<SayOnceTopicInfos*>* pList = pListofSaidOnceTopicInfos;
    while (pList && pList->m_item)
    {
        SayOnceTopicInfos* pInfo = pList->m_item;
        RemoveHead(pList);
        MemoryManager::GetSingleton().Deallocate(pInfo, false);
    }

    DeleteNode(pListofSaidOnceTopicInfos);
}
}   // namespace ns_ExtraSayTopicInfoOnceADay_dtor

// @f4 0x1400be9d0  shared/extradata/ExtraDataObjects.cpp:3381
namespace ns_ExtraSayToTopicInfo_dtor {
class TESTopic;
class NiControllerSequence;
class LipSynchAnim;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push (0x1400dabd0) does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits one turn of the release queue.
        void Release(LipEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 1);
            }
        }

        uint8_t pad0[0x2600];
        EntryBucketQueue<LipEntry, 2> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}


// Base of every piece of extra data attached to a reference. // src: RTTI (??_7BSExtraData@@6B@)
// Its 0x18-byte size follows from ExtraSayToTopicInfo's first field; the field names are reasoned.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The topic a reference is saying, with its voice and lip-sync state. // src: PC_PDB_2019
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    virtual ~ExtraSayToTopicInfo();

    TESTopic* pTopic;
    DialogueItem* pItem;
    BGSDialogueBranch* pExclusiveBranch;
    BSSoundHandle SoundHandle;
    const BGSSoundOutput* pSoundOutput;
    const BGSSoundCategory* pCategory;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    bool bVoicePaused;
    bool bVoiceDone;
    unsigned int SoundID;
    NiControllerSequence* pTalkingSequence;
    BSResource::RHandleType<BSResource::LipEntry, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipFile;
};

// src: PC_PDB_2019 0x1400be9d0
ExtraSayToTopicInfo::~ExtraSayToTopicInfo()
{
    pItem = nullptr;
}
}   // namespace ns_ExtraSayToTopicInfo_dtor

// @f4 0x1400beef0  shared/extradata/ExtraDataObjects.cpp:3785
namespace ns_BGSRefAliasInstanceData_LoadGame {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};



// The base of every form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};


// A BSTArray<TESPackage*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BGSRefAliasInstanceData::pInstancedPackagesA
class Unknown_PackageArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


// An alias of a quest that points at a reference.  src: PC_PDB_2019 BGSRefAlias
class BGSRefAlias : public BGSBaseAlias {
public:
    // The packages this alias gives the reference.  src: PC_PDB_2019 0x1400dac50 (BGSRefAlias::QAliasPackageArray)
    const Unknown_PackageArray* QAliasPackageArray() const;
};

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(uint32_t auiID) const;
};

// The quest alias a reference fills, and the packages it gets from it.  src: PC_PDB_2019 BGSRefAliasInstanceData
class BGSRefAliasInstanceData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const Unknown_PackageArray* pInstancedPackagesA;
};

// Reads the quest and the alias id from a save game and looks the alias and its packages up again.
// src: PC_PDB_2019 0x1400beef0
void BGSRefAliasInstanceData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Unknown_ContextScope scope(0x5e);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
    uint32_t iid = 0;
    apLoadGameBuffer->LoadDataEndian(&iid, sizeof(iid), sizeof(iid));
    if (pQuest) {
        pAlias = static_cast<const BGSRefAlias*>(pQuest->GetAlias(iid));
    }
    if (pAlias) {
        pInstancedPackagesA = pAlias->QAliasPackageArray();
    }
}
}   // namespace ns_BGSRefAliasInstanceData_LoadGame

// @f4 0x1400bf120  shared/extradata/ExtraDataObjects.cpp:3621
namespace ns_ExtraAliasInstanceArray_AddAlias {
class TESQuest;
class TESPackage;
class BGSRefAlias;

// BSTArrayBase::InsertUninitialized (the header does not declare it yet).
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& arArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    // Where the item goes in the sorted array (the name is a guess).
    template <class SortFunc>
    uint32_t FindSortedIndex(const T& arItem, SortFunc aSortFunc) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        int iLow = 0;
        int iHigh = size;
        if (iHigh == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            --iHigh;
            while (iLow <= iHigh && uiIndex == (uint32_t)-1)
            {
                uint32_t uiMid = iLow + ((iHigh - iLow) >> 1);
                int iResult = aSortFunc(arItem, GetData()[uiMid]);
                if (iResult > 0)
                    iLow = uiMid + 1;
                else if (iResult < 0)
                    iHigh = uiMid - 1;
                else
                    uiIndex = uiMid;
            }
            if (uiIndex == (uint32_t)-1)
                uiIndex = iLow;
        }
        return uiIndex;
    }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(auiIndex))
            return false;
        T* pItem = GetData() + auiIndex;
        new (pItem) T(arItem);
        return true;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase_InsertUninitialized(*this, functor, this->data, this->capacity, auiIndex, sizeof(T));
    }
};

// One filled alias: the quest, the alias and its package list (field names are reasoned from the parameters).
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pPackArrayA;
};


// Write-lock policy for the engine's scoped lock guard (the name is a guess).
template <class T>
struct BSWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void AddAlias(TESQuest* apQuest, const BGSRefAlias* apAlias, const BSTArray<TESPackage*, BSTArrayHeapAllocator>* apPackArrayA);

private:
    static int PrioritySortFunc(const BGSRefAliasInstanceData& arA, const BGSRefAliasInstanceData& arB);

public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400bf120
void ExtraAliasInstanceArray::AddAlias(TESQuest* apQuest, const BGSRefAlias* apAlias, const BSTArray<TESPackage*, BSTArrayHeapAllocator>* apPackArrayA)
{
    MemoryContextScope context(94);
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(AliasArrayLock);

        BGSRefAliasInstanceData data;
        data.pQuest = apQuest;
        data.pAlias = apAlias;
        data.pPackArrayA = apPackArrayA;

        BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& rArray = pAliasArrayA;

        uint32_t uiIndex = rArray.FindSortedIndex(data, PrioritySortFunc);
        if (uiIndex != (uint32_t)-1)
        {
            rArray.Insert(uiIndex, data);
        }
    }
}
}   // namespace ns_ExtraAliasInstanceArray_AddAlias

// @f4 0x1400bf330  shared/extradata/ExtraDataObjects.cpp:3650
namespace ns_ExtraAliasInstanceArray_ForEachAlias {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 1
};
}


namespace TESObjectREFRDef {
class IAliasFunctor {
public:
    virtual ~IAliasFunctor();
    virtual BSContainer::ForEachResult operator()(BGSRefAlias* apAlias);
};
}

class TESQuest;
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* p = 0;
        if (this->size)
            p = static_cast<T*>(this->data);
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (this->size)
            p = static_cast<T*>(this->data) + this->size;
        return p;
    }
};


class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& arkFunctor);
};

// src: PC_PDB_2019 0x1400bf330
void ExtraAliasInstanceArray::ForEachAlias(TESObjectREFRDef::IAliasFunctor& arkFunctor)
{
    BSAutoReadLock lock(&AliasArrayLock);
    BGSRefAliasInstanceData* it = pAliasArrayA.begin();
    BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (; it != end; ++it) {
        if (it->pAlias && arkFunctor(it->pAlias) != BSContainer::Continue)
            break;
    }
}
}   // namespace ns_ExtraAliasInstanceArray_ForEachAlias

// @f4 0x1400bf3e0  shared/extradata/ExtraDataObjects.cpp:3661
namespace ns_ExtraAliasInstanceArray_FindCurrentPackage {
class TESQuest;


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};


// One alias a reference fills, with the packages the alias gives it (24 bytes; field names assumed).
// src: PC_PDB_2019 (BGSRefAliasInstanceData)
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    BSTArray<TESPackage*>* pInstancedPackagesA;
};


// src: PC_PDB_2019 (ExtraAliasInstanceArray, 56 bytes: pAliasArrayA at 0x18, AliasArrayLock at 0x30)
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    TESPackage* FindCurrentPackage(Actor* apActor);

    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;   // 0x18
    BSReadWriteLock AliasArrayLock;                   // 0x30
};

// The first alias package that qualifies as the actor's current package, or null.
// src: PC_PDB_2019 0x1400bf3e0
TESPackage* ExtraAliasInstanceArray::FindCurrentPackage(Actor* apActor)
{
    TESPackage* pPackage = 0;
    BSAutoReadLock kLock(&AliasArrayLock);
    const BSTArray<BGSRefAliasInstanceData>::const_iterator itEnd = pAliasArrayA.end();
    for (BSTArray<BGSRefAliasInstanceData>::const_iterator it = pAliasArrayA.begin(); it != itEnd && !pPackage; ++it)
    {
        if (it->pInstancedPackagesA)
        {
            const BSTArray<TESPackage*>::const_iterator itPackageEnd = it->pInstancedPackagesA->end();
            for (BSTArray<TESPackage*>::const_iterator itPackage = it->pInstancedPackagesA->begin(); itPackage != itPackageEnd && !pPackage; ++itPackage)
            {
                TESPackage* pCandidate = *itPackage;
                if (pCandidate && pCandidate->QualifyAsCurrentPackage(apActor))
                    pPackage = pCandidate;
            }
        }
    }
    return pPackage;
}
}   // namespace ns_ExtraAliasInstanceArray_FindCurrentPackage

// @f4 0x1400bfb40  shared/extradata/ExtraDataObjects.cpp:3760
namespace ns_ExtraAliasInstanceArray_PrinttoDebugtxtPackageList {
// src: modding community (BSTArray<T, Allocator>, reduced to what this function reads)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return !size ? 0 : (T*)this->data; }
    T* end() { return !size ? 0 : (T*)this->data + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};


// src: PC_PDB_2019 (BSAutoReadLock: holds a read lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};


class TESQuest : public TESForm
{
};


// src: PC_PDB_2019 (BGSBaseAlias; only the alias name)
class BGSRefAlias
{
public:
    virtual ~BGSRefAlias();

    BSFixedString aliasName;     // 08
};

// src: PC_PDB_2019 (BGSRefAliasInstanceData)
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;                                        // 00
    const BGSRefAlias* pAlias;                               // 08
    BSTArray<TESPackage*>* pInstancedPackages;               // 10
};

// src: PC_PDB_2019 (IDebugText: the on-screen debug text sink)
class IDebugText
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void Print(uint32_t auiColumn, uint32_t auiLines, const char* apFormat, ...) throw();
};

// src: PC_PDB_2019 (ExtraAliasInstanceArray; only the parts used here)
class ExtraAliasInstanceArray
{
public:
    void PrinttoDebugtxtPackageList(IDebugText* apDebugText);

    char pad00[0x18];
    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;          // 18
    BSReadWriteLock AliasArrayLock;                          // 30
};

// str_Quest_s_Alias_s_Package_List and str_Pack_s.
extern const char str_Quest_s_Alias_s_Package_List[];
extern const char str_Pack_s[];

// src: PC_PDB_2019 0x1400bfb40 (Shared/ExtraData/ExtraDataObjects.cpp)
// Prints each alias of the reference with the packages it adds.
void ExtraAliasInstanceArray::PrinttoDebugtxtPackageList(IDebugText* apDebugText)
{
    BSAutoReadLock kLock(AliasArrayLock);
    for (BGSRefAliasInstanceData* pData = pAliasArrayA.begin(), *pEnd = pAliasArrayA.end(); pData != pEnd; ++pData)
    {
        const char* pAliasName = pData->pAlias->aliasName.QString();
        apDebugText->Print(0, 1, str_Quest_s_Alias_s_Package_List, pData->pQuest->GetFormEditorID(), pAliasName);
        if (pData->pInstancedPackages)
        {
            for (uint32_t i = 0; i < pData->pInstancedPackages->size; ++i)
            {
                TESPackage* pPackage = (*pData->pInstancedPackages)[i];
                if (pPackage)
                    apDebugText->Print(0, 1, str_Pack_s, pPackage->GetFormEditorID());
            }
        }
    }
}
}   // namespace ns_ExtraAliasInstanceArray_PrinttoDebugtxtPackageList

// @f4 0x1400bfc80  shared/extradata/ExtraDataObjects.cpp:3820
namespace ns_ExtraAliasInstanceArray_LoadGame {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }
        iterator& operator++()
        {
            ++pPtr;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    iterator begin() { return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data)); }
    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    bool SetSize(uint32_t auiSize);

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }
};





class TESQuest;



class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;  // 0x18
    BSReadWriteLock AliasArrayLock;                  // 0x30
};

// src: PC_PDB_2019 0x1400bfc80
void ExtraAliasInstanceArray::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(AliasArrayLock);

    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    pAliasArrayA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        pAliasArrayA[i].LoadGame(apLoadGameBuffer);

    // Drop instances whose alias no longer exists.
    BSTArray<BGSRefAliasInstanceData>& aliases = pAliasArrayA;
    BSTArray<BGSRefAliasInstanceData>::iterator it = aliases.begin();
    while (&aliases != 0 && it != aliases.end())
    {
        if (it->pAlias == 0)
            it = aliases.Erase(it);
        else
            ++it;
    }
}
}   // namespace ns_ExtraAliasInstanceArray_LoadGame

// @f4 0x1400bfe00  shared/extradata/ExtraDataObjects.cpp:3830
namespace ns_ExtraAliasInstanceArray_FinishLoadGame {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};






// src: PC_PDB_2019 (class ExtraDataList, 40 bytes)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    // The game's own copy is 0x140023f30.
    bool HasExtra(unsigned char aeType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(aeType);
    }

    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // The game keeps QBuffer on BSTArrayHeapAllocator (out-of-line copy 0x140011fe0); the shared header lacks it.
    void* QBuffer() { return this->data; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

class TESFileArray;








class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESBoundObject;

class BGSInventoryList;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    LOADED_REF_DATA* pLoadedData;     // +F0
    BGSInventoryList* pInventoryList; // +F8
    BSTSmartPointer<ExtraDataList> spExtraList; // +100
};


class TESGlobal;
class TESQuest : public TESForm {
public:
    enum { QUEST_FLAG_ENABLED = 1 }; // name reasoned

    bool IsAliasedRef(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR> ahRef) const;

    uint64_t uiUnknown20; // BGSStoryManagerTreeForm data, meaning unknown
    uint64_t uiUnknown28; // TESFullName (vtable)
    uint64_t uiUnknown30; // TESFullName (name)
    BSTArray<void*, BSTArrayHeapAllocator> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<void*, BSTArrayHeapAllocator> pAliasesA;
    uint64_t uiAliasedLocMap88; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMap90; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMap98; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapA0; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapA8; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapB0; // pAliasedLocMap (hash map), meaning unknown
    BSTArray<void*, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;    // BGSLocation*
    TESGlobal* pQuestCompleteXPGlobal; // TESGlobal*
    void* cSWFFile;               // BSFixedString
    QUEST_DATA data;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    // Alias flag bit 22: "can apply data to non-aliased refs" (the editor's name for it; accessor name reasoned).
    enum { FLAG_APPLY_TO_NON_ALIASED_REFS = 0x400000 };

    bool QApplyToNonAliasedRefs() const { return (uiFlags & FLAG_APPLY_TO_NON_ALIASED_REFS) != 0; }

    uint32_t GetID() const { return uiAliasID; }

    uint64_t uiUnknown08;  // AliasName (BSFixedString), unused here
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    void RemoveFromRef(BSPointerHandle<TESObjectREFR> ahRef) const;
};

class BGSStoryTeller {
public:
    bool GetIsQuestStarted(TESQuest* apQuest) const;
};

// BGSStoryTeller::pinstanceS
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

namespace RadioManager {
void RegisterRadioTransmitter(TESObjectREFR& arRef, uint32_t auiQuestID, TESObjectREFR* apSource);
}

struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<void*, BSTArrayHeapAllocator>* pInstancedPackages;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    void FinishLoadGame(TESObjectREFR* apRef);

    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400bfe00
void ExtraAliasInstanceArray::FinishLoadGame(TESObjectREFR* apRef)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AliasArrayLock);
    if (apRef) {
        for (uint32_t i = 0; i < pAliasArrayA.size; ++i) {
            BGSRefAliasInstanceData data = pAliasArrayA[i];
            if ((data.pAlias->QApplyToNonAliasedRefs() || data.pQuest->IsAliasedRef(data.pAlias->GetID(), apRef->GetHandle()))
                && ((data.pQuest->data.usFlags & TESQuest::QUEST_FLAG_ENABLED) || BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetIsQuestStarted(data.pQuest))) {
                if (apRef->spExtraList->HasExtra(100)) {
                    RadioManager::RegisterRadioTransmitter(*apRef, data.pQuest->iFormID, 0);
                }
            } else {
                data.pAlias->RemoveFromRef(apRef->GetHandle());
                --i;
            }
        }
    }
}
}   // namespace ns_ExtraAliasInstanceArray_FinishLoadGame

// @f4 0x1400bff60  shared/extradata/ExtraDataObjects.cpp:3812
namespace ns_ExtraAliasInstanceArray_SaveGame {


struct BGSRefAliasInstanceData {
    TESForm* pQuest;
    BGSBaseAlias* pAlias;
    uint64_t pInstancedPackagesA;
};



class BGSSaveGameBuffer {
public:
    uint64_t unk00;
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiPosition;

    void SaveVariableSizedValue(uint32_t auiVal);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags = 0);

    template <class T>
    void SaveData(T aVal) {
        uint32_t uiNewPos = uiPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > uiBufferSize)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aVal;
        uiPosition = uiNewPos;
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiSwapSize, bool abSwap);

    void SaveData(const void* apData, uint32_t auiSize) {
        if (auiSize == 4)
            SaveData(*reinterpret_cast<const uint32_t*>(apData));
        else
            SaveDataEndian(apData, auiSize, auiSize, false);
    }

protected:
    void ExpandBuffer(uint32_t auiNewSize);
};


class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t size() const { return BSTArrayBase::size; }
    T* data() { return static_cast<T*>(Allocator::data); }
    const T* data() const { return static_cast<const T*>(Allocator::data); }
    const T& operator[](uint32_t i) const { return data()[i]; }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x1400bff60
void ExtraAliasInstanceArray::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AliasArrayLock);

    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>* pArray = &pAliasArrayA;
    uint32_t uiCount = pArray ? pAliasArrayA.size() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (uint32_t i = 0; i < uiCount; ++i) {
        const BGSRefAliasInstanceData& data = (*pArray)[i];
        apSaveGameBuffer->SaveFormID(data.pQuest, 0);
        uint32_t uiAliasID = data.pAlias ? data.pAlias->uiAliasID : static_cast<uint32_t>(-1);
        apSaveGameBuffer->SaveData(&uiAliasID, sizeof(uiAliasID));
    }
}
}   // namespace ns_ExtraAliasInstanceArray_SaveGame

// @f4 0x1400c0050  shared/extradata/ExtraDataObjects.cpp:3893
namespace ns_ExtraAliasInstanceArray_HasKeyWord {


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


class TESQuest;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};


class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool HasKeyWord(const BGSKeyword* apKeyword) const;
};

// src: PC_PDB_2019 0x1400c0050
bool ExtraAliasInstanceArray::HasKeyWord(const BGSKeyword* apKeyword) const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias)
            found = it->pAlias->HasKeyword(apKeyword);
    }
    return found;
}
}   // namespace ns_ExtraAliasInstanceArray_HasKeyWord

// @f4 0x1400c04c0  shared/extradata/ExtraDataObjects.cpp:3982
namespace ns_ExtraPromotedRef_IsOwner {
extern __declspec(thread) int32_t etMemContextS;
extern BSSpinLock ExtraPromotedRef_Lock;
class TESForm;
struct AllocationScope {
    int32_t previous;
    AllocationScope(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AllocationScope() { etMemContextS = previous; }
};
struct OwnerArray : BSTArrayHeapAllocator, BSTArrayBase {
    int find(TESForm* owner) const {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<TESForm**>(data)[i] == owner)
                index = i;
        }
        return index;
    }
};
struct ExtraPromotedRef {
    char extraData[0x18];
    OwnerArray owners;
    bool IsOwner(TESForm* owner) const;
};
// src: PC_PDB_2019 0x1400c04c0
bool ExtraPromotedRef::IsOwner(TESForm* apOwner) const {
    AllocationScope context(0x5e);
    BSAutoLock<BSSpinLock> lock(ExtraPromotedRef_Lock);
    return owners.find(apOwner) != -1;
}
}   // namespace ns_ExtraPromotedRef_IsOwner

// @f4 0x1400c0640  shared/extradata/ExtraDataObjects.cpp:3992
namespace ns_ExtraPromotedRef_RemoveOwner {
class TESForm;
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context
extern BSSpinLock ExtraPromotedRef_Lock;                  // guards the shared table

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// Holds the shared table lock until the scope ends.
struct TableLocker
{
    TableLocker() { BSSpinLock_Lock(&ExtraPromotedRef_Lock, NULL); }
    ~TableLocker()
    {
        uint32_t count = ExtraPromotedRef_Lock.lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            ExtraPromotedRef_Lock.owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ExtraPromotedRef_Lock.lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement((long*)&ExtraPromotedRef_Lock.lockCount);
        }
    }
};

// src: reasoned (a BSTArray of pointers at 0x18)
struct ExtraPromotedRef
{
    void ExtraPromotedRef_RemoveOwner(TESForm* item);

    uint8_t               unk00[0x18];
    BSTArrayHeapAllocator allocator; // 0x18
    BSTArrayBase          base;      // 0x28
};

// In memory context 0x5E and under the shared lock, removes the item from the array (the last entry fills its slot).
void ExtraPromotedRef::ExtraPromotedRef_RemoveOwner(TESForm* apOwner)
{
    MemoryContextScope    context(0x5E);
    TableLocker locker;
    uint32_t size = base.size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (static_cast<void**>(allocator.data)[i] == apOwner)
            index = i;
    }
    if (index != 0xFFFFFFFF)
    {
        uint32_t tail = size - index - 1;
        uint32_t count = tail < 1 ? tail : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
        --base.size;
    }
}
}   // namespace ns_ExtraPromotedRef_RemoveOwner

// @f4 0x1400c07f0  shared/extradata/ExtraDataObjects.cpp:4016
namespace ns_ExtraAnimationSequencer_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

void BGSAnimationSequencer_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraAnimationSequencer : public BSExtraData
{
public:
    virtual ~ExtraAnimationSequencer();

    DoorTeleportData* teleportData;
};

ExtraAnimationSequencer::~ExtraAnimationSequencer()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        BGSAnimationSequencer_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_ExtraAnimationSequencer_dtor

// @f4 0x1400c0e80  shared/extradata/ExtraDataObjects.cpp:4798
namespace ns_ExtraTextDisplayData_LoadGame {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void** AssignStringHandle(void** apHandle, const char* apString);

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    uint32_t QLength() const;

    void* pHandle;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json
class BSFixedStringCS {
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pHandle, apString);
        return *this;
    }
    const char* QString() const;

    void* pHandle;
};

// A form.  src: f4decomp_symbols.json (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};


class TESQuest : public TESForm {
};



// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,TESForm*>
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (constructor)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    BSTArray(uint32_t auiInitialSize);

    void Add(const T& aValue)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(aValue);
        }
    }
};


// src: PC_PDB_2019 ExtraTextDisplayData (layout)
class ExtraTextDisplayData : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    uint32_t uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    uint16_t usCustomNameLength;
};

// Reads the display name, its message or owning quest and the text replacement pairs from a save game.
// src: PC_PDB_2019 0x1400c0e80
void ExtraTextDisplayData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    char ptemp[1024];
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pDisplayNameText = dynamic_cast<BGSMessage*>(TESForm::GetFormByNumericID(formID));
    formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pOwnerQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&uiOwnerInstance, 4, 4);
    uint16_t uiflags = 0;
    apLoadGameBuffer->LoadDataEndian(&uiflags, 2, 2);
    usFlags |= uiflags;
    if (!pDisplayNameText && !pOwnerQuest && uiOwnerInstance == 0xfffffffe) {
        apLoadGameBuffer->LoadStringA(ptemp);
        DisplayName = ptemp;
        const char* name = DisplayName.QString();
        if (!pDisplayNameText && !pOwnerQuest) {
            DisplayName = name;
            usCustomNameLength = static_cast<uint16_t>(strlen(name));
            uiOwnerInstance = 0xfffffffe;
        }
    } else if (pDisplayNameText || pOwnerQuest) {
        DisplayName = BSFixedStringCS::QEmptyString();
    }
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count) {
        pTextPairA = new BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>(count);
        while (count--) {
            BSTTuple<BSFixedString, TESForm*> pair;
            apLoadGameBuffer->LoadStringA(ptemp);
            pair.first = ptemp;
            formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pair.second = TESForm::GetFormByNumericID(formID);
            if (pair.first.QLength() && pair.second) {
                pTextPairA->Add(pair);
            }
        }
    }
}
}   // namespace ns_ExtraTextDisplayData_LoadGame

// @f4 0x1400c3b10  shared/extradata/ExtraDataObjects.cpp:4881
namespace ns_ExtraDecalGroup_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

void BGSDecalGroup_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraDecalGroup : public BSExtraData
{
public:
    virtual ~ExtraDecalGroup();

    DoorTeleportData* teleportData;
};

ExtraDecalGroup::~ExtraDecalGroup()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        BGSDecalGroup_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_ExtraDecalGroup_dtor

// @f4 0x1400c4640  shared/extradata/ExtraDataObjects.cpp:5492
namespace ns_ExtraScriptedAnimDependence_SaveGame {
// src: PC_PDB_2019 0x1400c4640 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for unsigned int 0x140043fe0; SaveSimpleData<unsigned int> 0x140041a70;
// SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};


// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x30)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int>,
             BSTArrayHeapAllocator> DependentManagerA;
};

// Saves the number of dependent managers, then for each the reference its handle names (none when the handle is
// stale) and its count. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void ExtraScriptedAnimDependence::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    unsigned int uinumDependent = DependentManagerA.GetSize();
    apSaveGameBuffer->SaveData(&uinumDependent, sizeof(uinumDependent), 0);
    for (unsigned int i = 0; i < uinumDependent; ++i)
    {
        apSaveGameBuffer->SaveFormID(DependentManagerA[i].First, 0);
        apSaveGameBuffer->SaveData(&DependentManagerA[i].Second, sizeof(unsigned int), 0);
    }
}
}   // namespace ns_ExtraScriptedAnimDependence_SaveGame

// @f4 0x1400c4f20  shared/extradata/ExtraDataObjects.cpp:5692
namespace ns_ExtraKeywords_AddOverride {
class TESFileArray;
class BGSKeyword {
public:
    virtual ~BGSKeyword();
    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

template <class T1, class T2>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;
    T2 second;
};


class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};


typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator and KeywordComparatorTuple in ExtraDataObjects.cpp (bodies kept: the caller's
// code depends on them being known in this unit)
// @f4-second-body 0x1400c99c0
int KeywordComparator(const BGSKeyword* apKeyword, const KeywordOverride& arOverride)
{
    int iResult = 0;
    if (arOverride.first && apKeyword) {
        uint32_t uiOther = arOverride.first->uiFormID;
        uint32_t uiThis = apKeyword->uiFormID;
        if (uiOther > uiThis) {
            return -1;
        }
        if (uiOther < uiThis) {
            iResult = 1;
        }
    }
    return iResult;
}

// @f4-second-body 0x1400c9980
int KeywordComparatorTuple(const KeywordOverride& arLeft, const KeywordOverride& arRight)
{
    int iResult = 0;
    if (arRight.first && arLeft.first) {
        if (arRight.first->uiFormID > arLeft.first->uiFormID) {
            return -1;
        }
        if (arRight.first->uiFormID < arLeft.first->uiFormID) {
            iResult = 1;
        }
    }
    return iResult;
}

class ExtraKeywords : public BSExtraData {
public:
    void AddOverride(const BGSKeyword& arKeyword, bool aKeywordAdded);

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    return static_cast<const T*>(arArray.data)[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare, bool& abFound)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    abFound = false;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                abFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iHigh = arArray.size - 1;
        int iLow = 0;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

// BSTArray<T, Allocator>::Insert
template <class T, class Allocator>
inline bool ArrayInsert(BSTArray<T, Allocator>& arArray, uint32_t auiIndex, const T& arItem)
{
    BSTArrayAllocatorFunctor<Allocator> kFunctor(&arArray);
    const bool bResult = arArray.InsertUninitialized(kFunctor, arArray.data, arArray.capacity, auiIndex, sizeof(T));
    if (bResult)
        new (static_cast<T*>(arArray.data) + auiIndex) T(arItem);
    return bResult;
}

template <class T, class Compare, class Allocator>
inline uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem, Compare& aCompare)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arItem, aCompare);
    if (uiIndex != 0xFFFFFFFF) {
        ArrayInsert(arArray, uiIndex, arItem);
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x1400c4f20
void ExtraKeywords::AddOverride(const BGSKeyword& arKeyword, bool aKeywordAdded)
{
    BSAutoWriteLock kLock(&KeywordLock);

    bool bFound;
    const uint32_t uiLow = FindFirstGreaterEqualSorted(Overrides, &arKeyword, KeywordComparator, bFound);
    const uint32_t uiIndex = bFound ? uiLow : 0xFFFFFFFF;
    if (uiIndex == 0xFFFFFFFF) {
        SortedInsert(Overrides, KeywordOverride(&arKeyword, !aKeywordAdded), KeywordComparatorTuple);
    } else {
        static_cast<KeywordOverride*>(Overrides.data)[uiIndex].second = !aKeywordAdded;
    }
}
}   // namespace ns_ExtraKeywords_AddOverride

// @f4 0x1400c5250  shared/extradata/ExtraDataObjects.cpp:5729
namespace ns_ExtraKeywords_GetOverride {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};


class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};


typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator in ExtraDataObjects.cpp
int KeywordComparator(const BGSKeyword* apKeyword, const KeywordOverride& arOverride);

class ExtraKeywords : public BSExtraData {
public:
    bool GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// Index of the first element not less than the key; abFound tells whether that element equals the key.
template <class T, class Allocator, class Key, class Compare>
inline uint32_t SortedSearch(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare aCompare, bool& abFound)
{
    int iFound = -1;
    abFound = false;
    int iLow = 0;
    if (arArray.size) {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && iFound == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCompare = aCompare(aKey, static_cast<const T*>(arArray.data)[static_cast<uint32_t>(iMid)]);
            if (iCompare > 0) {
                iLow = iMid + 1;
            } else if (iCompare < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                abFound = true;
            }
        }
    }
    if (iFound == -1) {
        iFound = iLow;
    }
    return iFound;
}

// src: PC_PDB_2019 0x1400c5250
bool ExtraKeywords::GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const
{
    BSAutoReadLock kLock(&KeywordLock);

    bool bFound;
    const uint32_t uiLow = SortedSearch(Overrides, &arKeyword, KeywordComparator, bFound);
    // The index of the entry, or 0xFFFFFFFF. The test below is on the expression itself, not on uiIndex.
    const uint32_t uiIndex = (bFound ? uiLow : 0xFFFFFFFF);
    if ((bFound ? uiLow : 0xFFFFFFFF) != 0xFFFFFFFF) {
        arKeywordAdded = !static_cast<const KeywordOverride*>(Overrides.data)[uiIndex].second;
        return uiIndex != 0xFFFFFFFF;
    }
    return uiIndex != 0xFFFFFFFF;
}
}   // namespace ns_ExtraKeywords_GetOverride

// @f4 0x1400c5350  shared/extradata/ExtraDataObjects.cpp:5744
namespace ns_ExtraKeywords_ApplyOverrides_bool {
struct BSReadWriteLock
{
    uint64_t unk00;
};

struct OverrideEntry
{
    void* keyword;
    bool applied;
};

struct OverrideArray
{
    OverrideEntry* data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
};

struct ExtraKeywords
{
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    OverrideArray Overrides;
    BSReadWriteLock KeywordLock;
    bool ApplyOverrides(void* arKeyword, bool aAlreadyFound);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
int KeywordComparator(void* keyword, const OverrideEntry* entry);

struct ReadLockGuard
{
    BSReadWriteLock* lock;

    explicit ReadLockGuard(BSReadWriteLock& target) : lock(&target)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};


// src: PC_PDB_2019 0x1400c5350
bool ExtraKeywords::ApplyOverrides(void* arKeyword, bool aAlreadyFound)
{
    ReadLockGuard guard(KeywordLock);

    uint32_t size = Overrides.size;
    int index = -1;
    bool found = false;
    int low = 0;

    if (size != 0)
    {
        int high = (int)size - 1;
        {
            while (low <= high && index == -1)
            {
                int mid = low + ((high - low) >> 1);
                int compare = KeywordComparator(arKeyword, &Overrides.data[(uint32_t)mid]);
                if (compare > 0)
                    low = mid + 1;
                else if (compare < 0)
                    high = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            }
        }
    }
    if (index == -1)
        index = low;

    unsigned int match = found ? index : -1;
    if (match == -1)
    {
        if (aAlreadyFound)
            return true;
    }
    else if (!(&Overrides.data[match].applied)[0])
    {
        return true;
    }
    return false;
}
}   // namespace ns_ExtraKeywords_ApplyOverrides_bool

// @f4 0x1400c5450  shared/extradata/ExtraDataObjects.cpp:5757
namespace ns_ExtraKeywords_ApplyOverrides_BSScrapArray {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* ptr;
        const_iterator(const T* p) : ptr(p) {}
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const T* operator->() const { return ptr; }
    };

    const_iterator begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    const_iterator end() const
    {
        return const_iterator(!this->size ? 0 : static_cast<const T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const U& arItem);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class BGSKeyword;


class ExtraKeywords : public BSExtraData {
public:
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;

    void ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const;
};

// src: PC_PDB_2019 0x1400c5450
void ExtraKeywords::ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const
{
    BSAutoReadLock lock(&KeywordLock);
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>::const_iterator it = Overrides.begin();
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>::const_iterator end = Overrides.end();
    for (; it != end; ++it) {
        if (it->first) {
            if (it->second)
                RemoveFirstEqualFast(arOutKeywords, it->first);
            else
                AddUnique(arOutKeywords, it->first);
        }
    }
}
}   // namespace ns_ExtraKeywords_ApplyOverrides_BSScrapArray

// @f4 0x1400c5d10  shared/extradata/ExtraDataObjects.cpp:5260
namespace ns_ExtraPowerArmor_SaveGame {
// src: PC_PDB_2019 0x1400c5d10 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for char 0x1400b5790; SaveSimpleData<char> 0x1400a7910; SaveFormID<TESObjectREFR,
// BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(char), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};



// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x30)
class ExtraPowerArmor : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArmorFurniture;
    unsigned int uiArmorFurnitureCollisionGroup;
    TESRace* pArmorRace;
    char cState;
    bool bAllowExit;
};

// Saves the power armor furniture the extra data's handle names (none when the handle is stale), then the armor's
// state. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void ExtraPowerArmor::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(hArmorFurniture, 0);
    apSaveGameBuffer->SaveData(&cState, sizeof(cState), 0);
}
}   // namespace ns_ExtraPowerArmor_SaveGame

// @f4 0x1400c60c0  shared/extradata/ExtraDataObjects.cpp:5916
namespace ns_ExtraDirectAtTarget_SaveGame {
// src: PC_PDB_2019 0x1400c60c0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveFormID and the SaveFormID template for a handle, with
// their parameters, and the local spForm); the handle overload resolves the handle and saves the reference it names,
// as the game's own copy of it does (SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x20)
class ExtraDirectAtTarget : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Saves the reference the extra data's target handle names (none when the handle is stale). The metadata argument is
// unused by this write and the game's code shows no value for it: written 0.
void ExtraDirectAtTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(hTarget, 0);
}
}   // namespace ns_ExtraDirectAtTarget_SaveGame

// @f4 0x1400c6390  shared/extradata/ExtraDataObjects.cpp:5994
namespace ns_ExtraRadioRepeater_SaveGame {
// src: PC_PDB_2019 0x1400c6390 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for bool 0x140006c00, float 0x1400088c0; SaveSimpleData<bool> 0x140002410, SaveSimpleData<float>
// 0x1400086d0; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x28)
class ExtraRadioRepeater : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TransmitterToRepeat;
    float InnerRadius;
    float OuterRadius;
    bool UnlimitedRange;
};

// Saves the transmitter the handle names (none when the handle is stale), the repeater's inner and outer radius and
// whether its range is unlimited. The metadata argument is unused by these writes and the game's code shows no value for
// it: written 0.
void ExtraRadioRepeater::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(TransmitterToRepeat, 0);
    apSaveGameBuffer->SaveData(&InnerRadius, sizeof(InnerRadius), 0);
    apSaveGameBuffer->SaveData(&OuterRadius, sizeof(OuterRadius), 0);
    apSaveGameBuffer->SaveData(&UnlimitedRange, sizeof(UnlimitedRange), 0);
}
}   // namespace ns_ExtraRadioRepeater_SaveGame

// @f4 0x1400c6df0  shared/extradata/ExtraDataObjects.cpp:6165
namespace ns_ExtraObjectBreakable_InitializeBreakableData {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_StartingPosition = 0x0E,
    kExtraData_ObjectBreakable = 0xC6
};

extern const BSFixedString DestructionNodeNameSC;  // the node name breakable objects need

void* AllocateDefaultAlignedBytes(size_t stSize);




// src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);
    BSExtraData* GetByTypeLocked(uint8_t aeType)
    {
        BSAutoReadLock kLocker(&kLock);
        return kExtraList.GetExtraData(aeType);
    }

    uint64_t uiRefCount;       // 00
    BaseExtraList kExtraList;  // 08
    BSReadWriteLock kLock;     // 20
};

// src: PC_PDB_2019 (class and member names).  Reasoned virtual slots.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t auiChangeFlags);
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Virtual139();
    virtual NiAVObject* Get3D() const;

    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint8_t unk08[0x100 - 0x08];
    ExtraDataList* pExtraList;  // 100
};

// Fills a new breakable-object extra from the 3D's breakable nodes (name from the shared symbol map)
bool ValidateAndProcessEntries(void* apExtra, void* ap3D);

// src: PC_PDB_2019 (class name)
class ExtraStartingPosition : public BSExtraData {
public:
    explicit ExtraStartingPosition(TESObjectREFR* apRef);

    static void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }

    uint8_t unk18[0x38 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class ExtraObjectBreakable : public BSExtraData {
public:
    ExtraObjectBreakable();
    virtual ~ExtraObjectBreakable();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* apMemory);

    static void InitializeBreakableData(TESObjectREFR& arRef);

private:
    bool AttachBodiesBasedOnHealth(NiAVObject& ar3D) const;

    uint8_t unk18[0x30 - 0x18];
};

// src: PC_PDB_2019 0x1400c6df0
void ExtraObjectBreakable::InitializeBreakableData(TESObjectREFR& arRefr)
{
    NiAVObject* p3D = arRefr.Get3D();
    if (!p3D || !p3D->GetObjectByName(DestructionNodeNameSC)) {
        return;
    }
    ExtraObjectBreakable* pExtra =
        static_cast<ExtraObjectBreakable*>(arRefr.pExtraList->GetByTypeLocked(kExtraData_ObjectBreakable));
    if (!pExtra) {
        ExtraObjectBreakable* pNew = new ExtraObjectBreakable();
        if (ValidateAndProcessEntries(pNew, p3D)) {
            arRefr.pExtraList->AddExtra(pNew);
            arRefr.AddChange(0x80000000);
            arRefr.AddChange(4);
            if (!arRefr.GetExtraData(kExtraData_StartingPosition)) {
                arRefr.pExtraList->AddExtra(new ExtraStartingPosition(&arRefr));
            }
        } else {
            delete pNew;
        }
    } else if (!pExtra->AttachBodiesBasedOnHealth(*p3D)) {
        arRefr.pExtraList->RemoveExtra(pExtra, true);
    }
}
}   // namespace ns_ExtraObjectBreakable_InitializeBreakableData

// @f4 0x1400c7a00  shared/extradata/ExtraDataObjects.cpp:6644
namespace ns_ExtraObjectBreakable_BreakOffBody {
// The memory-context guard: entering saves the thread's current context and
// installs the given one, leaving restores the saved one.
// src: PDB 1.10.155 (the enumerator)
enum MEM_CONTEXT
{
	MC_GAME_EXTRADATA = 0x5e
};

// src: PDB 1.10.155 (the member and the four methods)
class AutoMemContext
{
public:
	AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
	{
		Enter(memContext, overridable, apFile, aiLine);
	}

	~AutoMemContext()
	{
		Leave();
	}

	void Enter(MEM_CONTEXT memContext, bool, const char*, int)
	{
		iOldMemContext = (MEM_CONTEXT)etMemContextS;
		etMemContextS = (uint32_t)memContext;
	}

	void Leave()
	{
		etMemContextS = iOldMemContext;
	}

	MEM_CONTEXT iOldMemContext;
};

// A Havok local array: storage from the memory router's stack allocator for
// the initial capacity, falling back to the heap allocator when it grows.
// src: PDB 1.10.155 (the two members, the constructor, wasReallocated and the destructor)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity) : m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	T* m_localMemory;
	int m_initialCapacity;
};







class hknpBody;
class hknpBSWorld;
class hknpWorld;
class hknpMotionManager;




// src: PDB 1.10.155 (the handle base and the enumerators)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0xffff,
		PRESET_STATIC = 0,
		PRESET_DYNAMIC = 1,
		PRESET_KEYFRAMED = 2,
		PRESET_FROZEN = 3,
		PRESET_DEBRIS = 4,
		NUM_PRESETS = 5
	};
};

// src: PDB 1.10.155 (the members used and the size, 0x90)
class hknpBody
{
public:
	uint8_t unknown000[0x40];
	unsigned int m_flags; // +0x40 (hknpCollisionFlags)
	const hknpShape* m_shape; // +0x48
	uint8_t unknown050[0x10];
	hknpBodyId m_id; // +0x60
	hknpBodyId m_nextAttachedBodyId; // +0x64
	hknpMotionId m_motionId; // +0x68
	uint8_t unknown06c[0x90 - 0x6c];
};


// src: PDB 1.10.155 (the two access methods and the size, 0x38)
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();

	// src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_owner;
	};

	uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (the body array, the getter and the size, 0xc8)
class hknpBodyManager
{
public:
	hknpWorld* m_world; // +0x00
	hknpMotionManager* m_motionManager; // +0x08
	hkArray<hknpBody> m_bodies;
	uint8_t unknown020[0xc8 - 0x20];

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		return m_bodies[(int)bodyId.m_value];
	}
};

// src: PDB 1.10.155 (the body-manager pointer, the motion array and the size, 0x48)
class hknpMotionManager
{
public:
	hknpBodyManager* m_bodyManager; // +0x00
	hkArray<hknpMotion> m_motions; // +0x08
	uint8_t unknown018[0x48 - 0x18];
};

// src: PDB 1.10.155 (the managers and the thread-safety check at their offsets, the enumerators, getBodyUnchecked and getMotion, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
	enum UpdateMassPropertiesMode
	{
		REBUILD_MASS_PROPERTIES = 0,
		UPDATE_MASS_PROPERTIES = 1,
		KEEP_MASS_PROPERTIES = 2
	};

	enum RebuildMassPropertiesMode
	{
		REBUILD_NOW = 0,
		REBUILD_DELAYED = 1
	};

	void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode mode);

	const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_motionManager.m_motions[(int)motionId.m_value];
	}

	hknpBodyManager m_bodyManager; // +0x10
	hknpMotionManager m_motionManager; // +0xd8
	uint8_t unknown120[0x690 - 0x120];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck; // +0x690
	uint8_t unknown6c8[8];
};

// src: PDB 1.10.155 (the derived class and the methods used here, by their names)
class hknpBSWorld : public hknpWorld
{
public:
	void hknpBSWorld_markForRead(); // hknpBSWorld::markForRead
	void markForWrite(); // hknpBSWorld::markForWrite
	void unmarkForWrite(); // hknpBSWorld::unmarkForWrite
	void unmarkForRead(); // hknpBSWorld::unmarkForRead
	void detachBodies(const hknpBodyId* bodies, int size, hknpWorld::UpdateMassPropertiesMode mode); // hknpBSWorld::detachBodies

	void setBodyMass(hknpBodyId bodyId, float mass);
	void rebuildBodyCollisionCaches(hknpBodyId bodyId);
	hknpMotion& accessMotion(hknpMotionId motionId);
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// The scoped world access lock: marks the world for read or write access
// unless deferred commands are active, in which case it stays out of the way.
// Our stand-in: the PDB has no class for the inlined mark and unmark calls.
class bhkWorldLock
{
public:
	enum LockType
	{
		kRead = 0,
		kWrite = 1,
		kNone = 2
	};

	void Lock()
	{
		if (eType == kRead)
			pWorld->hknpBSWorld_markForRead();
		else
			pWorld->markForWrite();
	}

	bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
	{
		if (!bhkAutoWorldMark_UseEmptyMarks)
		{
			if (pWorld)
				Lock();
		}
		else
		{
			pWorld = 0;
			eType = kNone;
		}
	}

	~bhkWorldLock()
	{
		if (pWorld)
		{
			if (eType == kRead)
				pWorld->unmarkForRead();
			else
				pWorld->unmarkForWrite();
		}
	}

	hknpBSWorld* pWorld;
	LockType eType;
};


// src: PDB 1.10.155 (the methods used, the system index and the size, 0x30)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
	hknpBSWorld* AccessWorld() const; // bhkNPCollisionObject::AccessWorld
	const hknpBody* GetBody() const;
	static bhkNPCollisionObject* Getbhk(const hknpBody& body);
	float GetMassFromSystemData() const;
	bool SetMass(float mass);
	void SetMotionType(hknpMotionPropertiesId::Preset preset) const;

	uint8_t unknown020[8]; // spSystem (+0x20)
	unsigned int uiSystemBodyIdx; // +0x28
};


extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace bhkUtilFunctions
{
	void AttachBodies(hknpBSWorld& world, hknpBodyId bodyId, const hkLocalArray<hknpBodyId>& bodies);
	float ComputeAttachedBodySystemMass(const hknpBSWorld& world, hknpBodyId bodyId);
	unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int materialId);
}

namespace BSVisit
{
	enum BSVisitControl
	{
	};
}

// The lambda of this function, written out as the closure the compiler
// generates (its two captures), because only placeholder names bind for the
// traversal call.
// src: PDB 1.10.155 (the two reference members; the closure's own name is the compiler's)
struct BreakOffBodyLambda
{
	hkLocalArray<hknpBodyId>& attachedBodiesA;
	hkLocalArray<hknpBodyId>& attachedChildBodyA;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_eee3c07a(NiAVObject* object, const BreakOffBodyLambda& lambda); // BSVisit::TraverseScenegraphNPCollision

// src: PDB 1.10.155 (the method and the health array at 0x18, the size, 0x30)
class ExtraObjectBreakable : public BSExtraData
{
public:
	void BreakOffBody(bhkNPCollisionObject& arColObj) const;

	BSTArray<float, BSTArrayHeapAllocator> BodyHealthA; // +0x18
};

// src: PC_PDB_2019 0x1400c7a00
void ExtraObjectBreakable::BreakOffBody(bhkNPCollisionObject& arColObj) const
{
	AutoMemContext autoMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);

	NiAVObject* pSceneObject = arColObj.m_pkSceneObject;
	hknpBSWorld* pWorld = arColObj.AccessWorld();
	bhkWorldLock worldLock(pWorld, bhkWorldLock::kWrite);

	hkLocalArray<hknpBodyId> attachedBodiesA(BodyHealthA.size);

	const hknpBody* pBody = arColObj.GetBody();
	if (pBody)
	{
		const hknpBody* pCurrentBody = pBody;
		while (pCurrentBody->m_nextAttachedBodyId != pBody->m_id)
		{
			attachedBodiesA.pushBack(pCurrentBody->m_nextAttachedBodyId);
			pCurrentBody = &pWorld->getBodyUnchecked(pCurrentBody->m_nextAttachedBodyId);
		}
	}

	bool bChanged = false;
	bool bStaticOrKeyframed = pBody ? (pBody->m_flags & 5) != 0 : false;

	if (attachedBodiesA.getSize() != 0)
	{
		hkLocalArray<hknpBodyId> attachedChildBodyA(BodyHealthA.size);

		BreakOffBodyLambda lambda = { attachedBodiesA, attachedChildBodyA };
		BSVisit_TraverseScenegraphNPCollision_lambda_eee3c07a(pSceneObject, lambda);

		attachedChildBodyA.pushBack(pBody->m_id);

		for (hknpBodyId* pAttachedBody = attachedBodiesA.begin(); pAttachedBody != attachedBodiesA.end(); ++pAttachedBody)
		{
			hknpBodyId bodyId = *pAttachedBody; // kept for the bytes; 1682 B with it (exact), 1681 B without
			if (attachedChildBodyA.indexOf(bodyId) == -1)
			{
				bChanged = true;
				pWorld->detachBodies(attachedChildBodyA.begin(), attachedChildBodyA.getSize(), attachedChildBodyA.getSize() > 1 ? hknpWorld::KEEP_MASS_PROPERTIES : hknpWorld::REBUILD_MASS_PROPERTIES);
				attachedChildBodyA.popBack();

				if (attachedChildBodyA.getSize() != 0)
				{
					bhkUtilFunctions::AttachBodies(*pWorld, pBody->m_id, attachedChildBodyA);
				}
				else
				{
					bhkNPCollisionObject* pBhkObject = bhkNPCollisionObject::Getbhk(*pBody);
					if (pBhkObject)
						pBhkObject->SetMass(pBhkObject->GetMassFromSystemData());
				}

				for (hknpBodyId* pAttachedBody2 = attachedBodiesA.begin(); pAttachedBody2 != attachedBodiesA.end(); ++pAttachedBody2)
				{
					hknpBodyId bodyId = *pAttachedBody2;
					if (attachedChildBodyA.indexOf(bodyId) == -1)
					{
						if (bodyId == pBody->m_id)
							continue;
						if (bodyId == hknpBodyId(0x7fffffff))
							break;

						const hknpBody& body = pWorld->getBodyUnchecked(bodyId);
						if ((body.m_flags & 5) == 0)
						{
							pWorld->rebuildMotionMassProperties(body.m_motionId, hknpWorld::REBUILD_NOW);
							pWorld->setBodyMass(bodyId, bhkUtilFunctions::ComputeAttachedBodySystemMass(*pWorld, bodyId));
						}
						break;
					}
				}
				break;
			}
		}
	}

	if (pBody && bStaticOrKeyframed)
	{
		arColObj.SetMotionType(hknpMotionPropertiesId::PRESET_DYNAMIC);

		if (!bChanged && attachedBodiesA.getSize() != 0)
		{
			pWorld->detachBodies(attachedBodiesA.begin(), attachedBodiesA.getSize(), hknpWorld::KEEP_MASS_PROPERTIES);
			bhkUtilFunctions::AttachBodies(*pWorld, pBody->m_id, attachedBodiesA);
		}
		else
		{
			pWorld->rebuildMotionMassProperties(pBody->m_motionId, hknpWorld::REBUILD_NOW);
			pWorld->setBodyMass(pBody->m_id, bhkUtilFunctions::ComputeAttachedBodySystemMass(*pWorld, pBody->m_id));
		}

		if (NiNode* pNode = pSceneObject->IsNode())
		{
			TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance; // kept for the bytes: the global is read before the material call; 1682 B with it (exact), 1679 B without
			pTaskQueue->QueueBreakableParticleFX(bhkUtilFunctions::GetMaterialForShape(pBody->m_shape, -1), *pNode);
		}

		if (pWorld)
		{
			pWorld->rebuildBodyCollisionCaches(pBody->m_id);

			const hknpMotion& motion = pWorld->getMotion(pBody->m_motionId);
			if (motion.m_motionPropertiesId.m_value == hknpMotionPropertiesId::PRESET_KEYFRAMED)
				pWorld->accessMotion(pBody->m_motionId).m_motionPropertiesId.m_value = hknpMotionPropertiesId::PRESET_DYNAMIC;
		}
	}
}
}   // namespace ns_ExtraObjectBreakable_BreakOffBody

// @f4 0x1400c91c0  shared/extradata/ExtraDataObjects.cpp:7332
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraFurnitureEntryData_ctor {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

enum IO_TASK_PRIORITY : int;
class QueuedFile {
public:
    virtual ~QueuedFile();
    uint64_t iKey;
    QueuedFile *pLeft, *pRight, **ppRoot;
    uint64_t uiParentAndBlack;
    volatile long iRefCount;
    void QueueMe();
};
namespace BShkbHkxDB {
    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY, QueuedFile*);
    };
}

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(unsigned reserve) {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), reserve, sizeof(T));
    }
    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    bool empty() const { return size == 0; }
    T* begin() {
        T* it = static_cast<T*>(data);
        if (empty())
            it = 0;
        return it;
    }
    T* end() {
        T* it = 0;
        if (!empty())
            it = static_cast<T*>(data) + size;
        return it;
    }
};
struct FurnitureQuery {
    BSScrapArray<const IKeywordFormBase*>& targets;
    BSScrapArray<SubgraphIdentifier>& identifiers;
};
class AnimationClipDataSingleton {
public:
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier&, BShkbHkxDB::QueuedHandles&);
};
extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void TESDataHandler_ForEachFormOfType_lambda_a9e2bb6b(void*, int, FurnitureQuery&);
class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};
struct BSTSmartPointerGamebryoRefCount;
template<class T, class RefCountPolicy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void operator=(T* handles) {
        T* old = ptr;
        if (handles != old) {
            if (handles)
                _InterlockedIncrement(&handles->iRefCount);
            ptr = handles;
            if (old) {
                long remaining = _InterlockedDecrement(&old->iRefCount);
                if (remaining == 0) delete old;
            }
        }
    }
};
class ExtraFurnitureEntryData : public BSExtraData {
public:
    ExtraFurnitureEntryData(IO_TASK_PRIORITY, const IKeywordFormBase&, QueuedFile*);
    virtual ~ExtraFurnitureEntryData();
    BSTSmartPointer<BShkbHkxDB::QueuedHandles, BSTSmartPointerGamebryoRefCount> spFurnitureTextData;
};

// src: PC_PDB_2019 0x1400c91c0
ExtraFurnitureEntryData::ExtraFurnitureEntryData(IO_TASK_PRIORITY aePriority, const IKeywordFormBase& arRefrC, QueuedFile* apParent)
    : BSExtraData(0xd4) {
    BSScrapArray<const IKeywordFormBase*> targetA(1);
    targetA.Push(&arRefrC);
    BSScrapArray<SubgraphIdentifier> identifierA(32);
    FurnitureQuery query = {targetA, identifierA};
    TESDataHandler_ForEachFormOfType_lambda_a9e2bb6b(BSTSingletonSDMBase_pinstanceS_TESDataHandler, RACE_ID, query);
    if (identifierA.size) {
        void* memory = MemoryManager::Instance().Allocate(0xe0, 0, false);
        BShkbHkxDB::QueuedHandles* handles = new (memory) BShkbHkxDB::QueuedHandles(aePriority, apParent);
        spFurnitureTextData = handles;
        for (auto& id : identifierA)
            BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton->QueueSubgraphAndOffsetData(id, *spFurnitureTextData);
        spFurnitureTextData->QueueMe();
    }
}
}   // namespace ns_ExtraFurnitureEntryData_ctor
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400cb240  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_BSFixedString {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};


// The in-place buffer of a fixed-length string.  src: PC_PDB_2019 FixedLengthMemoryManagementPol<char,260>
struct Unknown_Buffer {
    char Buffer[260];
};

// A string kept in a 260-character buffer.  src: PC_PDB_2019 BSStringT<char,260,FixedLengthMemoryManagementPol>
class Unknown_String : public Unknown_Buffer {
public:
    explicit Unknown_String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { BSStringT_char_260_FixedLengthMemoryManagementPol_Set(apString, 0); }

    // BSStringT<char,260,FixedLengthMemoryManagementPol>::Set  src: f4decomp_symbols.json
    bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* apString, uint64_t auiMaxLen);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A static string of 260 characters.  src: PC_PDB_2019 BSStaticStringT<260>
class BSStaticStringT260 : public Unknown_String {
public:
    explicit BSStaticStringT260(const BSFixedString& aString) : Unknown_String(aString.QString()) {}
};

static_assert(sizeof(BSStaticStringT260) == 280, "BSStaticStringT<260>");

// A BSScrapArray<BSStaticStringT<260> >.
template <class T>
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1400cb240 (BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<BSFixedString const &>)
    template <class A0>
    uint32_t BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_BSFixedString(A0 aP0)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0);
        }
        return index;
    }
};

template uint32_t Unknown_Array<BSStaticStringT260>::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_BSFixedString<const BSFixedString&>(const BSFixedString& aP0);
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_BSFixedString

// @f4 0x1400cb300  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BSFixedString {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,BSFixedString>
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>::Add<const BSFixedString&, const BSFixedString&>.
    // src: PC_PDB_2019 0x1400cb300
    uint32_t BSTArray_Add_BSTTuple_BSFixedString(const BSFixedString& aP0, const BSFixedString& aP1);
};

uint32_t Unknown_Array::BSTArray_Add_BSTTuple_BSFixedString(const BSFixedString& aP0, const BSFixedString& aP1)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTTuple<BSFixedString, BSFixedString>));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BSTTuple<BSFixedString, BSFixedString>*>(data) + index) BSTTuple<BSFixedString, BSFixedString>(aP0, aP1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BSFixedString

// @f4 0x1400cb5b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_char {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A string in a fixed 260-character buffer.  src: PC_PDB_2019 BSStaticStringT<260>
class Unknown_String {
public:
    Unknown_String(const char* string) : text(nullptr), length(0), capacity(0)
    {
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(string, 0);
    }

    bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* string, uint64_t maxLength);

    char buffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

// A BSScrapArray of fixed strings.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a string made from string and returns its index.
    // src: PC_PDB_2019 0x1400cb5b0 (BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<char const *>)
    uint32_t BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_char(const char* string);
};

uint32_t Unknown_Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_char(const char* aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown_String));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_String*>(pBuffer) + index) Unknown_String(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_char

// @f4 0x1400cc220  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_ExtraLinkedRef {
class TESObjectREFR;
class BGSKeyword;

struct LinkedReference
{
    TESObjectREFR* reference;
    BGSKeyword* keyword;
};

enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

struct RemoveLinkedReference;
VisitResult ExtraDataObjects_lambda_72dbd5e1_operator_call(const RemoveLinkedReference* predicate, LinkedReference& item, bool& remove);

struct LinkedReferenceStorage
{
    uint32_t capacity : 31;
    uint32_t usingLocalStorage : 1;
    uint32_t reserveSize;
    union
    {
        LinkedReference* allocation;
        LinkedReference local;
    };

    LinkedReference* Data()
    {
        return usingLocalStorage ? &local : allocation;
    }
};

class LinkedReferenceArray : public LinkedReferenceStorage, public BSTArrayBase
{
public:
    struct iterator
    {
        LinkedReference* entry;

        iterator(LinkedReference* item) : entry(item) {}
        ~iterator() {}
        LinkedReference& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    iterator begin() { return size == 0 ? 0 : Data(); }
    iterator end() { return size == 0 ? 0 : Data() + size; }

    void Clear()
    {
        if (Data())
            size = 0;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        uint32_t tail = size - index - count;
        if (tail < moveCount)
            moveCount = tail;
        const uint32_t source = size - moveCount;
        MoveItems(Data(), index, source, moveCount, sizeof(LinkedReference));
        size -= count;
    }

    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size)
            Clear();
        else
        {
            const uint32_t moveCount = size - index - count;
            MoveItems(Data(), index, index + count, moveCount, sizeof(LinkedReference));
            size -= count;
        }
    }

    iterator EraseFast(iterator item)
    {
        uint32_t index = static_cast<uint32_t>(item.entry - Data());
        RemoveFast(index, 1);
        return size == 0 ? 0 : Data() + index;
    }

    iterator Erase(iterator item)
    {
        uint32_t index = static_cast<uint32_t>(item.entry - Data());
        Remove(index, 1);
        return size == 0 ? 0 : Data() + index;
    }

    void ConditionalRemove(const RemoveLinkedReference& predicate, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cc220
void LinkedReferenceArray::ConditionalRemove(const RemoveLinkedReference& aFunctor, bool abRemoveFast)
{
    bool bshouldDelete = false;
    iterator it = begin();
    VisitResult status = kContinue;
    while (it != end() && status == kContinue)
    {
        bshouldDelete = false;
        status = ExtraDataObjects_lambda_72dbd5e1_operator_call(&aFunctor, *it, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_ExtraLinkedRef

// @f4 0x1400cc400  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_bbfc9f75 {
class TESQuest;

struct RemoveNullAliasFunctor
{
    bool operator()(const BGSRefAliasInstanceData& arData) const
    {
        return arData.pAlias == 0;
    }
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem = 0) : pItem(apItem) {}
        ~iterator() {}

        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }

        T* pItem;
    };

    T* GetData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        return iterator(this->size == 0 ? 0 : GetData());
    }

    iterator end()
    {
        return iterator(this->size == 0 ? 0 : GetData() + this->size);
    }

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    iterator EraseFast(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - GetData());
        uint32_t uiMoveCount = 1;
        uint32_t uiTail = this->size - uiIndex - 1;
        if (uiTail < uiMoveCount)
            uiMoveCount = uiTail;
        MoveItems(this->data, uiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
        return iterator(this->size == 0 ? 0 : GetData() + uiIndex);
    }

    iterator Erase(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - GetData());
        if (this->size == 1)
        {
            Clear();
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        return iterator(this->size == 0 ? 0 : GetData() + uiIndex);
    }

    void ConditionalRemove(const RemoveNullAliasFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cc400
template <>
void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveNullAliasFunctor& aFunctor,
    bool abRemoveFast)
{
    iterator it = begin();
    while (this != 0 && it != end())
    {
        if (aFunctor(*it))
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_bbfc9f75

// @f4 0x1400cc730  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_dcce5b1a {
// ForEachResult, iterator and the Remove helpers below are reasoned names (only ConditionalRemove and Remove are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// The engine's pooled string: equal strings share one data pointer, so == compares pointers.
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    const char* pData;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Destroys the entry and fills its place with the last one.
    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        uint32_t uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        GetData()[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the caller's lambda (it captures one string by reference): it marks every pair whose second
// string equals that string for removal and never stops the walk.
struct RemovePairsWithValue
{
    const BSFixedString& rValue;

    BSContainer::ForEachResult operator()(BSTTuple<BSFixedString, BSFixedString>& arPair, bool& abRemove) const
    {
        abRemove = arPair.second == rValue;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1400cc730
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = RemoveFast(iter);
            else
                iter = RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}

template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConditionalRemove<RemovePairsWithValue>(const RemovePairsWithValue& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_dcce5b1a

// @f4 0x1400cc8a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_dd78897c {
class TESQuest;

// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove is from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}


// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        if (size - auiIndex - 1 < uiCount)
            uiCount = size - auiIndex - 1;
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveAt(uiIndex);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the caller's lambda (it captures one alias pointer by value): it marks the entry of that alias
// for removal and stops the walk.
struct RemoveAliasFunctor
{
    const BGSRefAlias* pAlias;

    BSContainer::ForEachResult operator()(BGSRefAliasInstanceData& arData, bool& abRemove) const
    {
        abRemove = false;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arData.pAlias == pAlias)
        {
            eResult = BSContainer::Stop;
            abRemove = true;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x1400cc8a0
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = RemoveFast(iter);
            else
                iter = RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}

template void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConditionalRemove<RemoveAliasFunctor>(const RemoveAliasFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_dd78897c

// @f4 0x1400cca70  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ffaf301c {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor : public TESFormBase, public BSHandleRefObject {
public:
    bool IsFollowing(Actor* apOther);
};

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};


struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

namespace ExtraFollower {
struct FollowerInfo {
    BSPointerHandle<Actor> hActor;
    uint32_t uiFlags;
};
}

struct RemoveNotFollowingFunctor {
    Actor* pTarget;

    bool operator()(const ExtraFollower::FollowerInfo& arInfo) const {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInfo.hActor, spActor);
        return !spActor || !spActor->IsFollowing(pTarget);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator() : pPtr(0) {}
        const_iterator(T* apPtr) : pPtr(apPtr) {}
        const_iterator(const const_iterator& aRhs) : pPtr(aRhs.pPtr) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& aRhs) { pPtr = aRhs.pPtr; return *this; }
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    class iterator : public const_iterator {
    public:
        iterator() : const_iterator(0) {}
        iterator(T* apPtr) : const_iterator(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *this->pPtr; }
        iterator& operator++() { ++this->pPtr; return *this; }
    };

    iterator begin() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear() {
        if (this->data) {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount) {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount) {
        if (auiCount == this->size) {
            Clear();
        } else {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    iterator Erase(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cca70
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    while (this != 0 && curr != end()) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = EraseFast(curr);
            else
                curr = Erase(curr);
        } else {
            ++curr;
        }
    }
}

template void BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::ConditionalRemove(const RemoveNotFollowingFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ffaf301c

// @f4 0x1400cd040  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_MarkerUsedData {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;

struct ActorHandle {
    unsigned value;
    ActorHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    ActorHandle(const ActorHandle& other) : value(other.value) {}
};
class Actor {
public:
    ActorHandle GetActorHandle();
};

struct AITimeStamp {
    float time;
    AITimeStamp() : time(-FLT_MAX) {}
};

struct MarkerUsedData {
    ActorHandle hActorinMarker;
    unsigned uiMarkerId;
    AITimeStamp Expiration;

    MarkerUsedData(unsigned auiMarkerIndex, Actor* apActor, float afSeconds)
        : hActorinMarker(apActor ? ActorHandle(apActor->GetActorHandle()) : ActorHandle()), uiMarkerId(auiMarkerIndex)
    {
        Expiration.time = AITimer_fTimer + afSeconds;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};

template<>
template<>
// src: PC_PDB_2019 0x1400cd040
void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::ConstructItems<unsigned, Actor*, float>(
    unsigned aiStartIndex, unsigned aiCount, unsigned aP0, Actor* aP1, float aP2)
{
    MarkerUsedData* next = static_cast<MarkerUsedData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MarkerUsedData(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_MarkerUsedData

// @f4 0x1400ce7f0  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_BGSMaterialType {
#define BSTARRAY_SPECIAL_MEMBERS



// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore (capacity with the local-buffer flag in the top bit)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? kData.cLocalBuffer : kData.pHeapBuffer; }

    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

// the captureless lambda handed to the particle array's ForEach
struct ReleaseParticlesFunctor
{
};

// src: PC_PDB_2019 BSTSmallArray<BSMagicShaderParticles*,5> (BSTArray over a 40-byte small-array allocator)
class MagicShaderParticlesArray : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase
{
public:
    ~MagicShaderParticlesArray()
    {
        if (QBuffer()) {
            BSTSmallArrayHeapAllocatorCore::Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    // BSTArray<BSMagicShaderParticles*,BSTSmallArrayHeapAllocator<40>>::ForEach<lambda> (lambda names cannot be bound)
    void BSTArray_ForEach_BSMagicShaderParticles(ReleaseParticlesFunctor& arFunctor);
};

struct MaterialParticlesEntry
{
    const BGSMaterialType* pKey;
    MagicShaderParticlesArray* pValue;
    MaterialParticlesEntry* pNext;
};


// the captureless lambda this ForEachImpl instance calls (inlined)
struct CleanupMaterialParticlesFunctor
{
    void operator()(MaterialParticlesEntry& arEntry) const
    {
        const BGSMaterialType* pMaterial = arEntry.pKey;
        MagicShaderParticlesArray* pParticles = arEntry.pValue;
        if (pMaterial && pParticles && pMaterial->GetModelForBreakableFX().QLength()) {
            ReleaseParticlesFunctor release;
            pParticles->BSTArray_ForEach_BSMagicShaderParticles(release);
            delete pParticles;
        }
    }
};

// an empty slot below the end of the entries
inline bool IsEmptySlot(const MaterialParticlesEntry* apEntry, const MaterialParticlesEntry* apEnd)
{
    return apEntry < apEnd && !apEntry->pNext;
}

// src: reasoned layout of BSTScatterTableBase<...BGSMaterialType const*, BSTSmallArray<BSMagicShaderParticles*,5>*...>
class MaterialParticlesTable
{
public:
    MaterialParticlesEntry* end() const
    {
        if (pEntries)
            return pEntries + uiCapacity;
        return 0;
    }

    void BSTScatterTableBase_ForEachImpl_BGSMaterialType(CleanupMaterialParticlesFunctor& aFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiLastFree;   // 0x0c
    MaterialParticlesEntry* pSentinel;   // 0x10
    void* pAllocatorPad;                 // 0x18
    MaterialParticlesEntry* pEntries;    // 0x20
};

// src: PC_PDB_2019 0x1400ce7f0 BSTScatterTableBase<...>::ForEachImpl<lambda> (lambda type cannot be named)
void MaterialParticlesTable::BSTScatterTableBase_ForEachImpl_BGSMaterialType(CleanupMaterialParticlesFunctor& aFunctor)
{
    MaterialParticlesEntry* pEntry = 0;
    MaterialParticlesEntry* pLimit = 0;
    if (pEntries) {
        pEntry = pEntries;
        pLimit = pEntries + uiCapacity;
        while (IsEmptySlot(pEntry, pLimit))
            ++pEntry;
    }
    MaterialParticlesEntry* pEnd = end();
    if (pEntry == pEnd)
        return;
    do {
        aFunctor(*pEntry);
        do
            ++pEntry;
        while (IsEmptySlot(pEntry, pLimit));
    } while (pEntry != pEnd);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSMaterialType
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400d38e0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpBodyId_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBodyId>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hknpBodyId_dtor

// @f4 0x1400d51f0  shared/extradata/ExtraDataObjects.cpp:4558
namespace ns_TextPairParserFunc_operator_call {
struct FixedString;
extern FixedString anonymous_namespace_TextPairParserFunc_operator_TokenTag;
extern int anonymous_namespace_TextPairParserFunc_operator_local_static_guard;
extern "C" void atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag(void);
extern "C" int atexit(void (*)(void));

FixedString* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_ctor_2(void*, const void*);
void BSFixedString_dtor(void*);

struct FixedString {
    BSStringPool::Entry* pData;

    FixedString() {}
    FixedString(const char* str) {
        BSFixedString_ctor_char(this, str);
    }
    FixedString(const FixedString& other) {
        BSFixedString_ctor_2(this, &other);
    }
    ~FixedString() {
        BSFixedString_dtor(this);
    }
    bool operator==(const FixedString& other) const {
        return pData == other.pData;
    }
};

struct TESForm {
    virtual void vf0();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf5(); virtual void vf6(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf50(); virtual void vf51(); virtual void GetRefCount();
    virtual const char* GetTextForParsedSubTag(const FixedString& subTag);
};

struct TextPair {
    FixedString First;
    TESForm* Second;
};

class PairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const TextPair* begin() const { return empty() ? 0 : static_cast<const TextPair*>(data); }
    const TextPair* end() const { return empty() ? 0 : static_cast<const TextPair*>(data) + size; }
};

struct TextPairParserFunc {
    const PairArray& rPairArray;

    const char* TextPairParserFunc_operator_call(const char* apTag, const char* apSubTag, const char* apLabel) const;
};

const char* TextPairParserFunc::TextPairParserFunc_operator_call(const char* apTag, const char* apSubTag, const char* apLabel) const
{
    const char* result = 0;
    if (apTag != 0 && apLabel != 0 && !rPairArray.empty()) {
        if ((anonymous_namespace_TextPairParserFunc_operator_local_static_guard & 1) == 0) {
            anonymous_namespace_TextPairParserFunc_operator_local_static_guard |= 1;
            BSFixedString_ctor_char(&anonymous_namespace_TextPairParserFunc_operator_TokenTag, "Token");
            atexit(atexit_anonymous_namespace_TextPairParserFunc_operator_TokenTag);
        }
        FixedString tag(apTag);
        if (tag == anonymous_namespace_TextPairParserFunc_operator_TokenTag) {
            FixedString label(apLabel);
            for (const TextPair& item : rPairArray) {
                TextPair pair(item);
                if (pair.First == label) {
                    if (pair.Second != 0) {
                        FixedString tmp;
                        result = pair.Second->GetTextForParsedSubTag(*BSFixedString_ctor_char(&tmp, apSubTag));
                    }
                    break;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TextPairParserFunc_operator_call

// @f4 0x1400d7f40  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_Add {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,TESForm*>
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>::Add.  src: PC_PDB_2019 0x1400d7f40
    uint32_t BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_Add(const BSTTuple<BSFixedString, TESForm*>& aValue);
};

uint32_t Unknown_Array::BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_Add(const BSTTuple<BSFixedString, TESForm*>& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTTuple<BSFixedString, TESForm*>));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BSTTuple<BSFixedString, TESForm*>*>(data) + index) BSTTuple<BSFixedString, TESForm*>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_Add

// @f4 0x1400db700  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSTTuple_BSFixedString {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamePair {
    BSFixedString first;
    BSFixedString second;
};

struct NamePairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Remove_BSTTuple_BSFixedString(uint32_t index, uint32_t count);
};

// Destroys count entries starting at index and closes the gap.
void NamePairArray::BSTArray_Remove_BSTTuple_BSFixedString(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        NamePair* items = static_cast<NamePair*>(data);
        if (items) {
            uint32_t total = size;
            for (uint32_t i = 0; i < total; ++i) {
                items->~NamePair();
                ++items;
            }
            size = 0;
        }
    } else {
        NamePair* item = static_cast<NamePair*>(data) + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i) {
            item->~NamePair();
            ++item;
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NamePair));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSTTuple_BSFixedString

// @f4 0x1400dc560  shared/extradata/ExtraDataObjects.h:3063
namespace ns_ExtraAttachedArrows3D_DataItem_ReplaceWithNULL {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
    char pad0c[0x28 - 0x0c];
    NiNode* m_pkParent;               // 0x28
};

// TaskQueueInterface::QueueNodeDetach
void TaskQueueInterface_QueueNodeDetach(void* queue, NiAVObject* object) throw();
extern void* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 0x1400dc560
struct DataItem
{
    NiAVObject* spArrow3D;      // 0x00
    uint64_t uiTimeStamp;       // 0x08
    void* pSource;              // 0x10

    bool ReplaceWithNULL();
};

bool DataItem::ReplaceWithNULL()
{
    ScopedMemoryContext scope(0x5e);
    bool result = false;
    if (spArrow3D)
    {
        result = true;
        if (spArrow3D->m_pkParent)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, spArrow3D);
    }
    NiAVObject* old = spArrow3D;
    if (old)
    {
        spArrow3D = 0;
        if (AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    uiTimeStamp = 0;
    pSource = 0;
    return result;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_ReplaceWithNULL

// @f4 0x1429a6510  shared/extradata/ExtraDataObjects.cpp:6138
namespace ns_init_fDestructionMassHealthMult {
// src: PC_PDB_2019 0x1429a6510: fDestructionMassHealthMult. One definition, two functions: its dynamic initializer 0x1429a6510 and its atexit
// destructor 0x142b546c0.
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);
}   // namespace ns_init_fDestructionMassHealthMult

// @f4 0x1429a6580  shared/extradata/ExtraDataObjects.cpp:1108
// src: PC_PDB_2019 0x1429a6580: fHealthDataValue1. One definition, two functions: its dynamic initializer 0x1429a6580 and its atexit
// destructor 0x142b54700.
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);

// @f4 0x1429a65f0  shared/extradata/ExtraDataObjects.cpp:1111
namespace ns_init_fHealthDataValue2 {
// src: PC_PDB_2019 0x1429a65f0: fHealthDataValue2. One definition, two functions: its dynamic initializer 0x1429a65f0 and its atexit
// destructor 0x142b54740.
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
}   // namespace ns_init_fHealthDataValue2

// @f4 0x1429a6660  shared/extradata/ExtraDataObjects.cpp:1114
// src: PC_PDB_2019 0x1429a6660: fHealthDataValue3. One definition, two functions: its dynamic initializer 0x1429a6660 and its atexit
// destructor 0x142b54780.
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);

// @f4 0x1429a66d0  shared/extradata/ExtraDataObjects.cpp:1117
namespace ns_init_fHealthDataValue4 {
// src: PC_PDB_2019 0x1429a66d0: fHealthDataValue4. One definition, two functions: its dynamic initializer 0x1429a66d0 and its atexit
// destructor 0x142b547c0.
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
}   // namespace ns_init_fHealthDataValue4

// @f4 0x1429a6740  shared/extradata/ExtraDataObjects.cpp:1120
// src: PC_PDB_2019 0x1429a6740: fHealthDataValue5. One definition, two functions: its dynamic initializer 0x1429a6740 and its atexit
// destructor 0x142b54800.
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);

// @f4 0x1429a67b0  shared/extradata/ExtraDataObjects.cpp:1123
namespace ns_init_fHealthDataValue6 {
// src: PC_PDB_2019 0x1429a67b0: fHealthDataValue6. One definition, two functions: its dynamic initializer 0x1429a67b0 and its atexit
// destructor 0x142b54840.
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
}   // namespace ns_init_fHealthDataValue6

// @f4 0x1429a6820  shared/extradata/ExtraDataObjects.cpp:2603
// src: PC_PDB_2019 0x1429a6820: fLeveledActorMultEasy. One definition, two functions: its dynamic initializer 0x1429a6820 and its atexit
// destructor 0x142b54880.
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);

// @f4 0x1429a6890  shared/extradata/ExtraDataObjects.cpp:2605
namespace ns_init_fLeveledActorMultHard {
// src: PC_PDB_2019 0x1429a6890: fLeveledActorMultHard. One definition, two functions: its dynamic initializer 0x1429a6890 and its atexit
// destructor 0x142b548c0.
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
}   // namespace ns_init_fLeveledActorMultHard

// @f4 0x1429a6900  shared/extradata/ExtraDataObjects.cpp:2604
// src: PC_PDB_2019 0x1429a6900: fLeveledActorMultMedium. One definition, two functions: its dynamic initializer 0x1429a6900 and its atexit
// destructor 0x142b54900.
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);

// @f4 0x1429a6970  shared/extradata/ExtraDataObjects.cpp:2606
namespace ns_init_fLeveledActorMultVeryHard {
// src: PC_PDB_2019 0x1429a6970: fLeveledActorMultVeryHard. One definition, two functions: its dynamic initializer 0x1429a6970 and its atexit
// destructor 0x142b54940.
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);
}   // namespace ns_init_fLeveledActorMultVeryHard

// @f4 0x1429a69e0  shared/extradata/ExtraDataObjects.cpp:124
// src: PC_PDB_2019 0x1429a69e0: fLeveledLockMult. One definition, two functions: its dynamic initializer 0x1429a69e0 and its atexit
// destructor 0x142b54980.
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);

// @f4 0x1429a6a90  shared/extradata/ExtraDataObjects.cpp:122
namespace ns_init_fRefTranslationAlmostDonePercentSC {
// src: PC_PDB_2019 0x1429a6a90: fRefTranslationAlmostDonePercentSC. One definition, two functions: its dynamic initializer 0x1429a6a90 and its atexit
// destructor 0x142b549c0.
SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
}   // namespace ns_init_fRefTranslationAlmostDonePercentSC

// @f4 0x1429a6b40  shared/extradata/ExtraDataObjects.cpp:496
// src: PC_PDB_2019 0x1429a6b40: iLockLevelMaxAverage. One definition, two functions: its dynamic initializer 0x1429a6b40 and its atexit
// destructor 0x142b54a00.
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);

// @f4 0x1429a6ba0  shared/extradata/ExtraDataObjects.cpp:499
namespace ns_init_iLockLevelMaxBarred {
// src: PC_PDB_2019 0x1429a6ba0: iLockLevelMaxBarred. One definition, two functions: its dynamic initializer 0x1429a6ba0 and its atexit
// destructor 0x142b54a40.
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
}   // namespace ns_init_iLockLevelMaxBarred

// @f4 0x1429a6c00  shared/extradata/ExtraDataObjects.cpp:500
// src: PC_PDB_2019 0x1429a6c00: iLockLevelMaxChained. One definition, two functions: its dynamic initializer 0x1429a6c00 and its atexit
// destructor 0x142b54a80.
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);

// @f4 0x1429a6c60  shared/extradata/ExtraDataObjects.cpp:495
namespace ns_init_iLockLevelMaxEasy {
// src: PC_PDB_2019 0x1429a6c60: iLockLevelMaxEasy. One definition, two functions: its dynamic initializer 0x1429a6c60 and its atexit
// destructor 0x142b54ac0.
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
}   // namespace ns_init_iLockLevelMaxEasy

// @f4 0x1429a6cc0  shared/extradata/ExtraDataObjects.cpp:497
// src: PC_PDB_2019 0x1429a6cc0: iLockLevelMaxHard. One definition, two functions: its dynamic initializer 0x1429a6cc0 and its atexit
// destructor 0x142b54b00.
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);

// @f4 0x1429a6d20  shared/extradata/ExtraDataObjects.cpp:503
namespace ns_init_iLockLevelMaxImpossible {
// src: PC_PDB_2019 0x1429a6d20: iLockLevelMaxImpossible. One definition, two functions: its dynamic initializer 0x1429a6d20 and its atexit
// destructor 0x142b54b40.
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);
}   // namespace ns_init_iLockLevelMaxImpossible

// @f4 0x1429a6d80  shared/extradata/ExtraDataObjects.cpp:502
// src: PC_PDB_2019 0x1429a6d80: iLockLevelMaxInaccessible. One definition, two functions: its dynamic initializer 0x1429a6d80 and its atexit
// destructor 0x142b54b80.
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);

// @f4 0x1429a6de0  shared/extradata/ExtraDataObjects.cpp:501
namespace ns_init_iLockLevelMaxTerminal {
// src: PC_PDB_2019 0x1429a6de0: iLockLevelMaxTerminal. One definition, two functions: its dynamic initializer 0x1429a6de0 and its atexit
// destructor 0x142b54bc0.
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
}   // namespace ns_init_iLockLevelMaxTerminal

// @f4 0x1429a6e40  shared/extradata/ExtraDataObjects.cpp:498
// src: PC_PDB_2019 0x1429a6e40: iLockLevelMaxVeryHard. One definition, two functions: its dynamic initializer 0x1429a6e40 and its atexit
// destructor 0x142b54c00.
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);

// @f4 0x1429a6ea0  shared/extradata/ExtraDataObjects.cpp:1110
namespace ns_init_sHealthDataPrefixArmo1 {
// src: PC_PDB_2019 0x1429a6ea0: sHealthDataPrefixArmo1. One definition, two functions: its dynamic initializer 0x1429a6ea0 and its atexit
// destructor 0x142b54c40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
}   // namespace ns_init_sHealthDataPrefixArmo1

// @f4 0x1429a6f00  shared/extradata/ExtraDataObjects.cpp:1113
// src: PC_PDB_2019 0x1429a6f00: sHealthDataPrefixArmo2. One definition, two functions: its dynamic initializer 0x1429a6f00 and its atexit
// destructor 0x142b54c80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");

// @f4 0x1429a6f60  shared/extradata/ExtraDataObjects.cpp:1116
namespace ns_init_sHealthDataPrefixArmo3 {
// src: PC_PDB_2019 0x1429a6f60: sHealthDataPrefixArmo3. One definition, two functions: its dynamic initializer 0x1429a6f60 and its atexit
// destructor 0x142b54cc0.
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
}   // namespace ns_init_sHealthDataPrefixArmo3

// @f4 0x1429a6fc0  shared/extradata/ExtraDataObjects.cpp:1119
// src: PC_PDB_2019 0x1429a6fc0: sHealthDataPrefixArmo4. One definition, two functions: its dynamic initializer 0x1429a6fc0 and its atexit
// destructor 0x142b54d00.
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");

// @f4 0x1429a7020  shared/extradata/ExtraDataObjects.cpp:1122
namespace ns_init_sHealthDataPrefixArmo5 {
// src: PC_PDB_2019 0x1429a7020: sHealthDataPrefixArmo5. One definition, two functions: its dynamic initializer 0x1429a7020 and its atexit
// destructor 0x142b54d40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");
}   // namespace ns_init_sHealthDataPrefixArmo5

// @f4 0x1429a7080  shared/extradata/ExtraDataObjects.cpp:1125
// src: PC_PDB_2019 0x1429a7080: sHealthDataPrefixArmo6. One definition, two functions: its dynamic initializer 0x1429a7080 and its atexit
// destructor 0x142b54d80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");

// @f4 0x1429a70e0  shared/extradata/ExtraDataObjects.cpp:1109
namespace ns_init_sHealthDataPrefixWeap1 {
// src: PC_PDB_2019 0x1429a70e0: sHealthDataPrefixWeap1. One definition, two functions: its dynamic initializer 0x1429a70e0 and its atexit
// destructor 0x142b54dc0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");
}   // namespace ns_init_sHealthDataPrefixWeap1

// @f4 0x1429a7140  shared/extradata/ExtraDataObjects.cpp:1112
// src: PC_PDB_2019 0x1429a7140: sHealthDataPrefixWeap2. One definition, two functions: its dynamic initializer 0x1429a7140 and its atexit
// destructor 0x142b54e00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");

// @f4 0x1429a71a0  shared/extradata/ExtraDataObjects.cpp:1115
namespace ns_init_sHealthDataPrefixWeap3 {
// src: PC_PDB_2019 0x1429a71a0: sHealthDataPrefixWeap3. One definition, two functions: its dynamic initializer 0x1429a71a0 and its atexit
// destructor 0x142b54e40.
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");
}   // namespace ns_init_sHealthDataPrefixWeap3

// @f4 0x1429a7200  shared/extradata/ExtraDataObjects.cpp:1118
// src: PC_PDB_2019 0x1429a7200: sHealthDataPrefixWeap4. One definition, two functions: its dynamic initializer 0x1429a7200 and its atexit
// destructor 0x142b54e80.
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");

// @f4 0x1429a7260  shared/extradata/ExtraDataObjects.cpp:1121
namespace ns_init_sHealthDataPrefixWeap5 {
// src: PC_PDB_2019 0x1429a7260: sHealthDataPrefixWeap5. One definition, two functions: its dynamic initializer 0x1429a7260 and its atexit
// destructor 0x142b54ec0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");
}   // namespace ns_init_sHealthDataPrefixWeap5

// @f4 0x1429a72c0  shared/extradata/ExtraDataObjects.cpp:1124
// src: PC_PDB_2019 0x1429a72c0: sHealthDataPrefixWeap6. One definition, two functions: its dynamic initializer 0x1429a72c0 and its atexit
// destructor 0x142b54f00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");

// @f4 0x1429a7320  shared/extradata/ExtraDataObjects.cpp:486
namespace ns_init_sLockLevelNameAverage {
// src: PC_PDB_2019 0x1429a7320: sLockLevelNameAverage. One definition, two functions: its dynamic initializer 0x1429a7320 and its atexit
// destructor 0x142b54f40.
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
}   // namespace ns_init_sLockLevelNameAverage

// @f4 0x1429a7380  shared/extradata/ExtraDataObjects.cpp:492
// src: PC_PDB_2019 0x1429a7380: sLockLevelNameBarred. One definition, two functions: its dynamic initializer 0x1429a7380 and its atexit
// destructor 0x142b54f80.
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");

// @f4 0x1429a73e0  shared/extradata/ExtraDataObjects.cpp:493
namespace ns_init_sLockLevelNameChained {
// src: PC_PDB_2019 0x1429a73e0: sLockLevelNameChained. One definition, two functions: its dynamic initializer 0x1429a73e0 and its atexit
// destructor 0x142b54fc0.
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");
}   // namespace ns_init_sLockLevelNameChained

// @f4 0x1429a7440  shared/extradata/ExtraDataObjects.cpp:485
// src: PC_PDB_2019 0x1429a7440: sLockLevelNameEasy. One definition, two functions: its dynamic initializer 0x1429a7440 and its atexit
// destructor 0x142b55000.
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");

// @f4 0x1429a74a0  shared/extradata/ExtraDataObjects.cpp:487
namespace ns_init_sLockLevelNameHard {
// src: PC_PDB_2019 0x1429a74a0: sLockLevelNameHard. One definition, two functions: its dynamic initializer 0x1429a74a0 and its atexit
// destructor 0x142b55040.
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
}   // namespace ns_init_sLockLevelNameHard

// @f4 0x1429a7500  shared/extradata/ExtraDataObjects.cpp:491
// src: PC_PDB_2019 0x1429a7500: sLockLevelNameImpossible. One definition, two functions: its dynamic initializer 0x1429a7500 and its atexit
// destructor 0x142b55080.
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");

// @f4 0x1429a7560  shared/extradata/ExtraDataObjects.cpp:490
namespace ns_init_sLockLevelNameInaccessible {
// src: PC_PDB_2019 0x1429a7560: sLockLevelNameInaccessible. One definition, two functions: its dynamic initializer 0x1429a7560 and its atexit
// destructor 0x142b550c0.
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");
}   // namespace ns_init_sLockLevelNameInaccessible

// @f4 0x1429a75c0  shared/extradata/ExtraDataObjects.cpp:489
// src: PC_PDB_2019 0x1429a75c0: sLockLevelNameTerminal. One definition, two functions: its dynamic initializer 0x1429a75c0 and its atexit
// destructor 0x142b55100.
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");

// @f4 0x1429a7620  shared/extradata/ExtraDataObjects.cpp:488
namespace ns_init_sLockLevelNameVeryHard {
// src: PC_PDB_2019 0x1429a7620: sLockLevelNameVeryHard. One definition, two functions: its dynamic initializer 0x1429a7620 and its atexit
// destructor 0x142b55140.
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
}   // namespace ns_init_sLockLevelNameVeryHard

// @f4 0x142b546c0
// src: PC_PDB_2019 0x1429a6510: fDestructionMassHealthMult. One definition, two functions: its dynamic initializer 0x1429a6510 and its atexit
// destructor 0x142b546c0.
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);

// @f4 0x142b54700
namespace ns_atexit_fHealthDataValue1 {
// src: PC_PDB_2019 0x1429a6580: fHealthDataValue1. One definition, two functions: its dynamic initializer 0x1429a6580 and its atexit
// destructor 0x142b54700.
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
}   // namespace ns_atexit_fHealthDataValue1

// @f4 0x142b54740
// src: PC_PDB_2019 0x1429a65f0: fHealthDataValue2. One definition, two functions: its dynamic initializer 0x1429a65f0 and its atexit
// destructor 0x142b54740.
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);

// @f4 0x142b54780
namespace ns_atexit_fHealthDataValue3 {
// src: PC_PDB_2019 0x1429a6660: fHealthDataValue3. One definition, two functions: its dynamic initializer 0x1429a6660 and its atexit
// destructor 0x142b54780.
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
}   // namespace ns_atexit_fHealthDataValue3

// @f4 0x142b547c0
// src: PC_PDB_2019 0x1429a66d0: fHealthDataValue4. One definition, two functions: its dynamic initializer 0x1429a66d0 and its atexit
// destructor 0x142b547c0.
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);

// @f4 0x142b54800
namespace ns_atexit_fHealthDataValue5 {
// src: PC_PDB_2019 0x1429a6740: fHealthDataValue5. One definition, two functions: its dynamic initializer 0x1429a6740 and its atexit
// destructor 0x142b54800.
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
}   // namespace ns_atexit_fHealthDataValue5

// @f4 0x142b54840
// src: PC_PDB_2019 0x1429a67b0: fHealthDataValue6. One definition, two functions: its dynamic initializer 0x1429a67b0 and its atexit
// destructor 0x142b54840.
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);

// @f4 0x142b54880
namespace ns_atexit_fLeveledActorMultEasy {
// src: PC_PDB_2019 0x1429a6820: fLeveledActorMultEasy. One definition, two functions: its dynamic initializer 0x1429a6820 and its atexit
// destructor 0x142b54880.
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
}   // namespace ns_atexit_fLeveledActorMultEasy

// @f4 0x142b548c0
// src: PC_PDB_2019 0x1429a6890: fLeveledActorMultHard. One definition, two functions: its dynamic initializer 0x1429a6890 and its atexit
// destructor 0x142b548c0.
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);

// @f4 0x142b54900
namespace ns_atexit_fLeveledActorMultMedium {
// src: PC_PDB_2019 0x1429a6900: fLeveledActorMultMedium. One definition, two functions: its dynamic initializer 0x1429a6900 and its atexit
// destructor 0x142b54900.
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
}   // namespace ns_atexit_fLeveledActorMultMedium

// @f4 0x142b54940
// src: PC_PDB_2019 0x1429a6970: fLeveledActorMultVeryHard. One definition, two functions: its dynamic initializer 0x1429a6970 and its atexit
// destructor 0x142b54940.
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);

// @f4 0x142b54980
namespace ns_atexit_fLeveledLockMult {
// src: PC_PDB_2019 0x1429a69e0: fLeveledLockMult. One definition, two functions: its dynamic initializer 0x1429a69e0 and its atexit
// destructor 0x142b54980.
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
}   // namespace ns_atexit_fLeveledLockMult

// @f4 0x142b549c0
// src: PC_PDB_2019 0x1429a6a90: fRefTranslationAlmostDonePercentSC. One definition, two functions: its dynamic initializer 0x1429a6a90 and its atexit
// destructor 0x142b549c0.
SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);

// @f4 0x142b54a00
namespace ns_atexit_iLockLevelMaxAverage {
// src: PC_PDB_2019 0x1429a6b40: iLockLevelMaxAverage. One definition, two functions: its dynamic initializer 0x1429a6b40 and its atexit
// destructor 0x142b54a00.
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
}   // namespace ns_atexit_iLockLevelMaxAverage

// @f4 0x142b54a40
// src: PC_PDB_2019 0x1429a6ba0: iLockLevelMaxBarred. One definition, two functions: its dynamic initializer 0x1429a6ba0 and its atexit
// destructor 0x142b54a40.
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);

// @f4 0x142b54a80
namespace ns_atexit_iLockLevelMaxChained {
// src: PC_PDB_2019 0x1429a6c00: iLockLevelMaxChained. One definition, two functions: its dynamic initializer 0x1429a6c00 and its atexit
// destructor 0x142b54a80.
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
}   // namespace ns_atexit_iLockLevelMaxChained

// @f4 0x142b54ac0
// src: PC_PDB_2019 0x1429a6c60: iLockLevelMaxEasy. One definition, two functions: its dynamic initializer 0x1429a6c60 and its atexit
// destructor 0x142b54ac0.
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);

// @f4 0x142b54b00
namespace ns_atexit_iLockLevelMaxHard {
// src: PC_PDB_2019 0x1429a6cc0: iLockLevelMaxHard. One definition, two functions: its dynamic initializer 0x1429a6cc0 and its atexit
// destructor 0x142b54b00.
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
}   // namespace ns_atexit_iLockLevelMaxHard

// @f4 0x142b54b40
// src: PC_PDB_2019 0x1429a6d20: iLockLevelMaxImpossible. One definition, two functions: its dynamic initializer 0x1429a6d20 and its atexit
// destructor 0x142b54b40.
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);

// @f4 0x142b54b80
namespace ns_atexit_iLockLevelMaxInaccessible {
// src: PC_PDB_2019 0x1429a6d80: iLockLevelMaxInaccessible. One definition, two functions: its dynamic initializer 0x1429a6d80 and its atexit
// destructor 0x142b54b80.
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
}   // namespace ns_atexit_iLockLevelMaxInaccessible

// @f4 0x142b54bc0
// src: PC_PDB_2019 0x1429a6de0: iLockLevelMaxTerminal. One definition, two functions: its dynamic initializer 0x1429a6de0 and its atexit
// destructor 0x142b54bc0.
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);

// @f4 0x142b54c00
namespace ns_atexit_iLockLevelMaxVeryHard {
// src: PC_PDB_2019 0x1429a6e40: iLockLevelMaxVeryHard. One definition, two functions: its dynamic initializer 0x1429a6e40 and its atexit
// destructor 0x142b54c00.
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
}   // namespace ns_atexit_iLockLevelMaxVeryHard

// @f4 0x142b54c40
// src: PC_PDB_2019 0x1429a6ea0: sHealthDataPrefixArmo1. One definition, two functions: its dynamic initializer 0x1429a6ea0 and its atexit
// destructor 0x142b54c40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");

// @f4 0x142b54c80
namespace ns_atexit_sHealthDataPrefixArmo2 {
// src: PC_PDB_2019 0x1429a6f00: sHealthDataPrefixArmo2. One definition, two functions: its dynamic initializer 0x1429a6f00 and its atexit
// destructor 0x142b54c80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
}   // namespace ns_atexit_sHealthDataPrefixArmo2

// @f4 0x142b54cc0
// src: PC_PDB_2019 0x1429a6f60: sHealthDataPrefixArmo3. One definition, two functions: its dynamic initializer 0x1429a6f60 and its atexit
// destructor 0x142b54cc0.
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");

// @f4 0x142b54d00
namespace ns_atexit_sHealthDataPrefixArmo4 {
// src: PC_PDB_2019 0x1429a6fc0: sHealthDataPrefixArmo4. One definition, two functions: its dynamic initializer 0x1429a6fc0 and its atexit
// destructor 0x142b54d00.
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
}   // namespace ns_atexit_sHealthDataPrefixArmo4

// @f4 0x142b54d40
// src: PC_PDB_2019 0x1429a7020: sHealthDataPrefixArmo5. One definition, two functions: its dynamic initializer 0x1429a7020 and its atexit
// destructor 0x142b54d40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");

// @f4 0x142b54d80
namespace ns_atexit_sHealthDataPrefixArmo6 {
// src: PC_PDB_2019 0x1429a7080: sHealthDataPrefixArmo6. One definition, two functions: its dynamic initializer 0x1429a7080 and its atexit
// destructor 0x142b54d80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");
}   // namespace ns_atexit_sHealthDataPrefixArmo6

// @f4 0x142b54dc0
// src: PC_PDB_2019 0x1429a70e0: sHealthDataPrefixWeap1. One definition, two functions: its dynamic initializer 0x1429a70e0 and its atexit
// destructor 0x142b54dc0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");

// @f4 0x142b54e00
namespace ns_atexit_sHealthDataPrefixWeap2 {
// src: PC_PDB_2019 0x1429a7140: sHealthDataPrefixWeap2. One definition, two functions: its dynamic initializer 0x1429a7140 and its atexit
// destructor 0x142b54e00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");
}   // namespace ns_atexit_sHealthDataPrefixWeap2

// @f4 0x142b54e40
// src: PC_PDB_2019 0x1429a71a0: sHealthDataPrefixWeap3. One definition, two functions: its dynamic initializer 0x1429a71a0 and its atexit
// destructor 0x142b54e40.
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");

// @f4 0x142b54e80
namespace ns_atexit_sHealthDataPrefixWeap4 {
// src: PC_PDB_2019 0x1429a7200: sHealthDataPrefixWeap4. One definition, two functions: its dynamic initializer 0x1429a7200 and its atexit
// destructor 0x142b54e80.
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");
}   // namespace ns_atexit_sHealthDataPrefixWeap4

// @f4 0x142b54ec0
// src: PC_PDB_2019 0x1429a7260: sHealthDataPrefixWeap5. One definition, two functions: its dynamic initializer 0x1429a7260 and its atexit
// destructor 0x142b54ec0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");

// @f4 0x142b54f00
namespace ns_atexit_sHealthDataPrefixWeap6 {
// src: PC_PDB_2019 0x1429a72c0: sHealthDataPrefixWeap6. One definition, two functions: its dynamic initializer 0x1429a72c0 and its atexit
// destructor 0x142b54f00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");
}   // namespace ns_atexit_sHealthDataPrefixWeap6

// @f4 0x142b54f40
// src: PC_PDB_2019 0x1429a7320: sLockLevelNameAverage. One definition, two functions: its dynamic initializer 0x1429a7320 and its atexit
// destructor 0x142b54f40.
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");

// @f4 0x142b54f80
namespace ns_atexit_sLockLevelNameBarred {
// src: PC_PDB_2019 0x1429a7380: sLockLevelNameBarred. One definition, two functions: its dynamic initializer 0x1429a7380 and its atexit
// destructor 0x142b54f80.
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");
}   // namespace ns_atexit_sLockLevelNameBarred

// @f4 0x142b54fc0
// src: PC_PDB_2019 0x1429a73e0: sLockLevelNameChained. One definition, two functions: its dynamic initializer 0x1429a73e0 and its atexit
// destructor 0x142b54fc0.
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");

// @f4 0x142b55000
namespace ns_atexit_sLockLevelNameEasy {
// src: PC_PDB_2019 0x1429a7440: sLockLevelNameEasy. One definition, two functions: its dynamic initializer 0x1429a7440 and its atexit
// destructor 0x142b55000.
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
}   // namespace ns_atexit_sLockLevelNameEasy

// @f4 0x142b55040
// src: PC_PDB_2019 0x1429a74a0: sLockLevelNameHard. One definition, two functions: its dynamic initializer 0x1429a74a0 and its atexit
// destructor 0x142b55040.
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");

// @f4 0x142b55080
namespace ns_atexit_sLockLevelNameImpossible {
// src: PC_PDB_2019 0x1429a7500: sLockLevelNameImpossible. One definition, two functions: its dynamic initializer 0x1429a7500 and its atexit
// destructor 0x142b55080.
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");
}   // namespace ns_atexit_sLockLevelNameImpossible

// @f4 0x142b550c0
// src: PC_PDB_2019 0x1429a7560: sLockLevelNameInaccessible. One definition, two functions: its dynamic initializer 0x1429a7560 and its atexit
// destructor 0x142b550c0.
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");

// @f4 0x142b55100
namespace ns_atexit_sLockLevelNameTerminal {
// src: PC_PDB_2019 0x1429a75c0: sLockLevelNameTerminal. One definition, two functions: its dynamic initializer 0x1429a75c0 and its atexit
// destructor 0x142b55100.
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");
}   // namespace ns_atexit_sLockLevelNameTerminal

// @f4 0x142b55140
// src: PC_PDB_2019 0x1429a7620: sLockLevelNameVeryHard. One definition, two functions: its dynamic initializer 0x1429a7620 and its atexit
// destructor 0x142b55140.
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
