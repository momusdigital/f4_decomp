// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <xmmintrin.h>
#include "NiPointer.h"
#include <new>
#include "shared/BSTIteratorBase.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "BSPointerHandle.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/hkCommand.h"
#include "shared/BSPrecisionTimer.h"
#include "types/BGSZoneTargetListener.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hknpEvent.h"
#include "types/ExtraDataList.h"
#include "types/LOADED_REF_DATA.h"
#include "NiAVObject.h"

// @f4 0x1406409a0  shared/havok/TESTrapListener.cpp:114
namespace ns_TrapTargetEntry_DataSetupFinished {



template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : H(rhs) {}
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);


namespace TESTrapHitEvent { enum TrapHitEventType { kHit = 0 }; }
namespace hknpMotionPropertiesId { enum Preset { kInvalid = 0xffff }; }
namespace TESObjectREFR_Events
{
    void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeType, const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTarget,
                     const hkVector4f& arLocation, const hkVector4f& arVelocity, unsigned int auiMaterial, bool abFlag, hknpMotionPropertiesId::Preset aePreset);
}

static __forceinline NiPointer<TESObjectREFR> GetRef(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> sp;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, sp);
    return sp;
}

class ZoneEntry
{
public:
    char pad00[0x1c];
    BSPointerHandle<TESObjectREFR> hRef; // +0x1c
    void* pTargets;                      // +0x20
};

class TargetEntry
{
public:
    virtual ~TargetEntry();
    bool bFlag : 1;                      // +0x08
    char pad09[0x13];
    BSPointerHandle<TESObjectREFR> hRef; // +0x1c
    char pad20[0x20];
    unsigned int uiMaterial;             // +0x40
};

class TrapTargetEntry : public TargetEntry
{
public:
    virtual void DataSetupFinished(ZoneEntry* apZone, bool abIsNewlyAdded);
};

void TrapTargetEntry::DataSetupFinished(ZoneEntry* apZone, bool abIsNewlyAdded)
{
    if (abIsNewlyAdded)
    {
        NiPointer<TESObjectREFR> spref = GetRef(hRef);
        if (spref)
        {
            hkVector4f trapVel; trapVel.setZero();
            hkVector4f trapLoc; trapLoc.setZero();
            const bool bFlagCopy = bFlag;
            const unsigned int uiMaterialCopy = uiMaterial;
            TESObjectREFR_Events::SendTrapHit(TESTrapHitEvent::kHit, GetRef(apZone->hRef), spref, trapVel, trapLoc, uiMaterialCopy, bFlagCopy, hknpMotionPropertiesId::kInvalid);
        }
    }
}
}   // namespace ns_TrapTargetEntry_DataSetupFinished

// @f4 0x140640ae0  shared/havok/TESTrapListener.cpp:577
namespace ns_ActiveTriggers_ContactEvent {

// src: PC_PDB_2019 0x140411410 (handle type of TESObjectREFR::GetHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 0x140411410
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: PC_PDB_2019 0x140641870 (NiPointer<TESObjectREFR> parameter of BodyInTrigger)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: modding-community layout (scoped owner of a reference looked up by handle; releases it at scope end)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};


// src: reasoned layout (Havok hknpBody: transform, then the body flags; 0x90 bytes per body)
class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1, IS_DYNAMIC = 2 };

    // A body slot is in use when the body is static or dynamic.
    unsigned int isValid() const { return m_flags & (IS_STATIC | IS_DYNAMIC); }

    float m_rotation[3][4];                     // 00
    float m_position[4];                        // 30
    uint32_t m_flags;                           // 40
    uint32_t m_collisionFilterInfo;             // 44
    const hknpShape* m_shape;                        // 48
    uint64_t unk50;                             // 50
    uint64_t unk58;                             // 58
    hknpBodyId m_id;                            // 60
    uint32_t m_nextAttachedBodyId_m_value;                             // 64
    uint64_t unk68;                             // 68
    uint64_t unk70;                             // 70
    uint64_t unk78;                             // 78
    uint64_t m_motionToBodyRotation_m_vec;                             // 80
    uint64_t m_userData;                             // 88
};


// src: reasoned name (scoped read-access check on a world, released when it goes out of scope)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: reasoned layout (Havok hknpBodyManager: owning world, then the body array)
struct hknpBodyManager
{
    // Number of body slots: the array capacity without its flag bits.
    int getCapacity() const { return m_bodiesCapacityAndFlags & 0x3fffffff; }

    class hknpWorld* m_world;                   // 00
    uint64_t m_motionManager;                             // 08
    hknpBody* m_bodies;                         // 10
    int m_bodiesSize;                           // 18
    int m_bodiesCapacityAndFlags;               // 1c
};

// src: reasoned layout (Havok hknpWorld: body manager at 10, thread-safety check at 690)
class hknpWorld
{
public:
    // Whether a body id names a body slot that is in use, read under the world's read check.
    __forceinline unsigned int isBodyInUse(hknpBodyId aBodyId)
    {
        hknpReadAccessScope access(m_threadSafetyCheck);
        return aBodyId.value() < (uint32_t)m_bodyManager.getCapacity() &&
            m_bodyManager.m_bodies[(int)aBodyId.value()].isValid();
    }

    // The body for a body id, read under the world's read check.
    __forceinline const hknpBody& readBody(hknpBodyId aBodyId)
    {
        hknpReadAccessScope access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[(int)aBodyId.value()];
    }

    virtual ~hknpWorld();                       // 00

    uint32_t m_memSizeAndRefCount;              // 08
    hknpBodyManager m_bodyManager;              // 10
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;   // 30
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088;   // 60
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;   // 90
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;   // c0
    uint64_t unk0f0, unk0f8, unk100, unk108, unk110, unk118;   // f0
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148;   // 120
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178;   // 150
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;   // 180
    uint64_t unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;   // 1b0
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;   // 1e0
    uint64_t unk210, unk218, unk220, unk228, unk230, unk238;   // 210
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268;   // 240
    uint64_t unk270, unk278, unk280, unk288, unk290, unk298;   // 270
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;   // 2a0
    uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;   // 2d0
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328;   // 300
    uint64_t unk330, unk338, unk340, unk348, unk350, unk358;   // 330
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388;   // 360
    uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;   // 390
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8;   // 3c0
    uint64_t unk3f0, unk3f8, unk400, unk408, unk410, unk418;   // 3f0
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448;   // 420
    uint64_t unk450, unk458, unk460, unk468, unk470, unk478;   // 450
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8;   // 480
    uint64_t unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;   // 4b0
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;   // 4e0
    uint64_t unk510, unk518, unk520, unk528, unk530, unk538;   // 510
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568;   // 540
    uint64_t unk570, unk578, unk580, unk588, unk590, unk598;   // 570
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;   // 5a0
    uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;   // 5d0
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628;   // 600
    uint64_t unk630, unk638, unk640, unk648, unk650, unk658;   // 630
    uint64_t unk660, unk668, unk670, unk678, unk680, unk688;   // 660
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

// src: PC_PDB_2019 0x14063baf0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x140640ae0 (pdb layout)
class hknpSolverData;
struct hknpEventHandlerInput
{
    hknpWorld* m_world;                         // 00
    hknpSolverData* m_solverData;                         // 08
    void* m_commandWriter;                      // 10
    hknpSimulationThreadContext* m_simulationThreadContext;            // 18
    unsigned int m_bodiesAreReversed;           // 20
};



// src: reasoned layout (Havok hknpBinaryBodyEvent: the two bodies of the event)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];                    // 08
};

// src: reasoned layout (Havok hknpTriggerEvent: entered or left)
struct hknpTriggerEvent : public hknpBinaryBodyEvent
{
    enum Type { ENTERED = 0, EXITED = 1 };

    uint8_t m_source_m_storage;                              // 10
    uint8_t m_type;                             // 11
};

namespace TESHavokUtilities {
    // src: PC_PDB_2019 0x14063baf0
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace ActiveTriggers {
    // src: PC_PDB_2019 0x140641870
    void BodyInTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arTrapRef);
    // src: PC_PDB_2019 0x140641c50
    void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arTrapRef);
    void ContactEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
}

// src: PC_PDB_2019 0x140640ae0
void ActiveTriggers::ContactEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent)
{
    const hknpTriggerEvent& triggerEvent = static_cast<const hknpTriggerEvent&>(arEvent);
    // Q14: both body ids are read through one pointer to the id pair; indexing triggerEvent.m_bodyIds directly
    // gives the event and the constant 1 (also the valid flag) each other's saved registers.
    const hknpBodyId* pBodyIds = triggerEvent.m_bodyIds;

    // The trap is the reference that owns the trigger body.
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(*static_cast<const hknpBSWorld*>(arInput.m_world),
        pBodyIds[arInput.m_bodiesAreReversed]);
    if (pTrap) {
        // Q14: the holder looks the trap up in its constructor; a default holder handed to GetSmartPointer
        // clears the pointer before the handle is fetched instead of after.
        BSScopedHandleRef<TESObjectREFR> sptriggeredTrap(pTrap->GetHandle());

        // The other body entered or left the trigger; tell the trap about it if that body still exists.
        hknpBodyId otherBodyId = pBodyIds[1 - arInput.m_bodiesAreReversed];
        if (otherBodyId.isValid() && arInput.m_world->isBodyInUse(otherBodyId)) {
            if (triggerEvent.m_type == hknpTriggerEvent::ENTERED)
                BodyInTrigger(arInput.m_world->readBody(otherBodyId), sptriggeredTrap);
            else if (triggerEvent.m_type == hknpTriggerEvent::EXITED)
                BodyLeftTrigger(arInput.m_world->readBody(otherBodyId), sptriggeredTrap);
        }
    }
}
}   // namespace ns_ActiveTriggers_ContactEvent

// @f4 0x140640c60  shared/havok/TESTrapListener.cpp:648
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActiveTriggers_IsRefInTrigger {
#define BSTARRAY_SPECIAL_MEMBERS


template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    uint32_t value;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;


class BSPrecisionTimeStamp {
public:
    BSPrecisionTimeStamp() { Reset(); }
    void Reset() { ticks = BSPrecisionTimer::GetTimer(); }
    int64_t ticks;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), local(1) {}
    void Deallocate();
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        uint32_t inlineBodyID;
    };
};

class TriggerBodyArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~TriggerBodyArray() {
        if (local || heap) {
            Deallocate();
            size = 0;
        }
    }
};

namespace ActiveTriggers {
struct TrapTriggerInfo {
    RefHandle trigger;
    RefHandle ref;
    TriggerBodyArray bodies;
    BSPrecisionTimeStamp timestamp;

    TrapTriggerInfo(RefHandle trigger, RefHandle ref) : trigger(trigger), ref(ref) {
        timestamp.Reset();
    }
};

bool CompareTrapTriggerInfo(const TrapTriggerInfo&, const TrapTriggerInfo&);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* buffer() const { return static_cast<const T*>(data); }
};

template <class Key, class Compare, class Allocator, class T>
inline uint32_t Find(const BSTArray<T, Allocator>& array, const Key& key, uint32_t start, Compare& compare) {
    uint32_t found = UINT32_MAX;
    const uint32_t count = array.size;
    uint32_t i = start;
    if (i < count) {
        // Q14: Cache the entry buffer only for a nonempty search range.
        const T* entries = array.buffer();
        do {
            if (found != UINT32_MAX)
                break;
            if (compare(entries[i], key))
                found = i;
        } while (++i < count);
    }
    return found;
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;

namespace ActiveTriggers {

// src: PC_PDB_2019 0x140640c60
bool IsRefInTrigger(RefHandle ahRef, RefHandle ahTrigger) {
    TrapTriggerInfo temp(ahTrigger, ahRef);
    return Find(ActiveTriggers_ActiveTriggersA, temp, 0, CompareTrapTriggerInfo) != UINT32_MAX;
}
}
}   // namespace ns_ActiveTriggers_IsRefInTrigger
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140640db0  shared/havok/TESTrapListener.cpp:618
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActiveTriggers_GetNumRefsInTrigger {
#define BSTARRAY_SPECIAL_MEMBERS

extern uint32_t BSUntypedPointerHandle_21_5_hNull;


template <int OffsetBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};


class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        isLocal = 1;
    }
    void* QBuffer() { return isLocal ? inlineData : heapData; }

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heapData;
        char inlineData[Bytes];
    };
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(const BSTArray& other);
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct TrapInfo {
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;

    TrapInfo(const Handle& handle) : trigger(handle), time(BSPrecisionTimer::GetTimer())
    {
        time = BSPrecisionTimer::GetTimer();
    }

    Handle trigger;
    Handle reference;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > bodies;
    __int64 time;
};

struct TrapInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    class iterator {
    public:
        iterator(TrapInfo* ap) : p(ap) {}
        TrapInfo& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        TrapInfo* p;
    };
    iterator begin() { return iterator(size == 0 ? 0 : (TrapInfo*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (TrapInfo*)data + size); }
};

extern TrapInfoArray ActiveTriggers_ActiveTriggersA;

namespace ActiveTriggers {

// src: PC_PDB_2019 0x140640db0
unsigned int GetNumRefsInTrigger(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrigger)
{
    unsigned int count = 0;
    TrapInfo temp(ahTrigger);
    TrapInfoArray::iterator pIter = ActiveTriggers_ActiveTriggersA.begin();
    TrapInfoArray::iterator pEnd = ActiveTriggers_ActiveTriggersA.end();
    for (; pIter != pEnd; ++pIter) {
        TrapInfo curInfo = *pIter;
        if (curInfo.trigger == temp.trigger)
            ++count;
    }
    return count;
}

}
}   // namespace ns_ActiveTriggers_GetNumRefsInTrigger
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140640f80  shared/havok/TESTrapListener.cpp:808
namespace ns_TESTrapListener_GetListener_BSPointerHandle {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;



// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return data[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown_SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown_Array<void*> actorValueSinks;
    Unknown_Array<void*> actorValuePendingRegisters;
    Unknown_Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown_SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class hkTaskQueue;
class hkbnpPhysicsInterface;
class hknpBSWorld;
class hclBSWorld;
class bhkIWorldStepListener;
class bhkCharProxyController;
class bhkCharRigidBodyController;
class bhkWorld;
struct ZoneEntry;

// A Havok reference-counted pointer.  src: PC_PDB_2019 hkRefPtr<T>
template <class T>
class Unknown_RefPtr {
public:
    T* m_pntr;
};


// A BSTHashMap.  src: PC_PDB_2019 (BSTHashMap<K,V,BSTDefaultScatterTable> layout, 0x30 bytes)
struct Unknown_HashMap {
    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

// Gets told before and after each physics step.  src: PC_PDB_2019 bhkIWorldStepListener (16 bytes)
class Unknown_WorldStepListener {
public:
    virtual ~Unknown_WorldStepListener();

    void* pWorld;
};

// src: PC_PDB_2019 bhkCharProxyManager
class bhkCharProxyManager : public Unknown_WorldStepListener {
public:
    Unknown_Array<bhkCharProxyController*> ProxyControllersA;
    Unknown_HashMap mProxyControllerIndex;
    // BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>
    Unknown_Array<void*> DeferredCommandsA;
};

// src: PC_PDB_2019 bhkCharRigidBodyManager
class bhkCharRigidBodyManager : public Unknown_WorldStepListener {
public:
    Unknown_Array<bhkCharRigidBodyController*> RigidBodyControllersA;
    Unknown_HashMap mRigidBodyControllerIndex;
    // BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>
    Unknown_Array<void*> DeferredCommandsA;
};

// The base of every reference-counted scene object.  src: PC_PDB_2019 NiObject (NiRefObject)
// src: PC_PDB_2019 bhkTrapListener
class bhkTrapListener {
public:
    virtual ~bhkTrapListener();

    const bhkWorld* pWorld;
};

// A physics world.  src: PC_PDB_2019 bhkWorld
class bhkWorld : public NiObject {
public:
    Unknown_RefPtr<hkTaskQueue> spTaskQueue;
    Unknown_Array<bhkIWorldStepListener*> StepListenerA;
    Unknown_RefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    __m128 Origin;
    Unknown_RefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    Unknown_RefPtr<hclBSWorld> spClothWorld;
    char* pClothStepBuffer;
    int32_t iClothStepBufferSize;
    int32_t eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// A cell.  src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {
public:
    // src: f4decomp_symbols.json (TESObjectCELL::GetHavokWorld)
    bhkWorld* GetHavokWorld();
};


// Watches trap collisions in a physics world.  src: PC_PDB_2019 TESTrapListener
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    static TESTrapListener* GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap);
    static TESTrapListener* GetListener(TESObjectREFR* apTrap);

    bool bForceUpdateAll;
};

// Returns the trap listener of the physics world the handle's reference is in.
// src: PC_PDB_2019 0x140640f80
TESTrapListener* TESTrapListener::GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap)
{
    NiPointer<TESObjectREFR> sptrap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTrap, sptrap);
    TESTrapListener* pListener = nullptr;
    if (sptrap && sptrap->pParentCell) {
        bhkWorld* pWorld = sptrap->pParentCell->GetHavokWorld();
        if (pWorld && pWorld->pTrapListener) {
            pListener = static_cast<TESTrapListener*>(pWorld->pTrapListener);
        }
    }
    return pListener;
}
}   // namespace ns_TESTrapListener_GetListener_BSPointerHandle

// @f4 0x140641080  shared/havok/TESTrapListener.cpp:848
namespace ns_TESTrapListener_Update {
class bhkWorld;
class TargetEntry;
struct hknpBodyId { uint32_t value; };

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle; // guessed name
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefHandle;

template <class T>
class bhkTTNode {
public:
    virtual ~bhkTTNode();
    uint32_t uiUnknown08; // meaning unknown
    bhkTTNode* next; // guessed name
};
class ZoneEntry : public bhkTTNode<RefHandle> {
public:
    virtual TargetEntry* AddTarget(RefHandle, hknpBodyId, uint32_t, bool&);
    virtual void UnknownVirtual10(bhkWorld*, bool&);
};
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* zones; // guessed name
};
class bhkTrapListener {
public:
    virtual void Update(float);
    bhkWorld* world; // guessed name
};
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    virtual void Update(float);
    bool bForceUpdateAll;
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocalFlag;
    union { void* pHeapBuffer; hknpBodyId localBody; };
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pEntry = rhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t, uint32_t);
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(!size ? 0 : static_cast<T*>(this->data) + size);
    }
    iterator RemoveAt(iterator it) {
        uint32_t index = static_cast<uint32_t>(it.pEntry - static_cast<T*>(this->data));
        Remove(index, 1);
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }
};

class BSPrecisionTimer {
public:
    int64_t start; // guessed name
};
namespace ActiveTriggers {
struct TrapTriggerInfo {
    RefHandle trigger;
    RefHandle ref;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > bodies;
    BSPrecisionTimer timer;
};
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;

// src: PC_PDB_2019 0x140641080
void TESTrapListener::Update(float)
{
    bool bshouldDelete = false;
    for (ZoneEntry* zone = zones; zone; ) {
        ZoneEntry* next = static_cast<ZoneEntry*>(zone->next);
        zone->UnknownVirtual10(world, bshouldDelete);
        zone = next;
    }
    bForceUpdateAll = false;

    BSAutoLock<BSSpinLock> lock(ActiveTriggers_TriggerDataLock);
    auto it = ActiveTriggers_ActiveTriggersA.begin();
    while (it != ActiveTriggers_ActiveTriggersA.end()) {
        if (it->bodies.size == 0) {
            it = ActiveTriggers_ActiveTriggersA.RemoveAt(it);
        } else {
            ++it;
        }
    }
}
}   // namespace ns_TESTrapListener_Update

// @f4 0x140641380  shared/havok/TESTrapListener.cpp:715
namespace ns_TESTrapListener_contactPointRemovedCallback {
class hknpBSWorld;
class ZoneEntry;

// src: PC_PDB_2019 0x140411410 (handle type of TESObjectREFR::GetHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 0x140411410 (user copy constructor: passed by value through a copy in memory)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};


// src: RTTI (TESForm) and modding-community layout
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class Actor;

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    inline Actor* AsActor();

    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: RTTI (Actor : TESObjectREFR)
class Actor : public TESObjectREFR
{
};

// src: modding-community layout (form type 0x41 is an actor reference)
// The reference as an actor when it is one, else null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 0x140437ae0 (NiPointer<TESObjectREFR> parameters of SendTrapHit)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: modding-community layout (scoped owner of a reference looked up by handle; releases it at scope end)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};


// src: PC_PDB_2019 0x140641380 (pdb layout; the two hkVector4f members are written as SSE values)
struct hknpCollisionResult
{
    // src: reasoned layout (Havok hknpCollisionResult::BodyInfo, 0x18 bytes)
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // 00
        uint32_t m_shapeKey;                    // 04
        uint16_t m_shapeMaterialId;             // 08
        uint32_t m_shapeCollisionFilterInfo;    // 0c
        uint64_t m_shapeUserData;               // 10
    };

    __m128 m_position;                          // 00
    __m128 m_normal;                            // 10
    float m_fraction;                           // 20
    BodyInfo m_queryBodyInfo;                   // 28
    BodyInfo m_hitBodyInfo;                     // 40
    uint32_t m_queryType;                       // 58
    uint32_t m_hitResult;                       // 5c
};

// src: reasoned layout (bhkWorld: its Havok world at 60)
class bhkWorld
{
public:
    virtual ~bhkWorld();

    uint32_t m_uiRefCount;                      // 08
    uint64_t unk10, unk18, unk20, unk28;        // 10
    uint64_t unk30, unk38, unk40, unk48;        // 30
    uint64_t unk50, unk58;                      // 50
    hknpBSWorld* m_pWorld;                      // 60
};

// src: PC_PDB_2019 0x140641380 (TESTrapListener base at 10; the world it listens to at 08)
class bhkTrapListener
{
protected:
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& arCollision);

public:
    bhkWorld* m_pWorld;                         // 08
};

// src: PC_PDB_2019 0x14062ffa0 (TESTrapListener base at 00; one pointer at 08, cleared by the constructor)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();

    // src: PC_PDB_2019 0x14062ffa0
    ZoneEntry* RemoveTargetFromZone(hknpBodyId aZoneBodyId, BSPointerHandle<TESObjectREFR> ahTarget);

    ZoneEntry* m_pZones;                             // 08
};

// src: PC_PDB_2019 0x140641380 (pdb layout: BGSZoneTargetListener at 00, bhkTrapListener at 10)
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& arCollision);

public:
    bool bForceUpdateAll;                       // 20
};

// src: reasoned names (the trap hit events of the scripts: OnTrapHitStart, OnTrapHitStop)
struct TESTrapHitEvent
{
    enum TrapHitEventType { TRAP_HIT_START = 0, TRAP_HIT_STOP = 1 };
};

// src: PC_PDB_2019 0x140437ae0 (Havok motion properties preset; 0xffff is the invalid id)
struct hknpMotionPropertiesId
{
    enum Preset { INVALID = 0xffff };
};

namespace TESHavokUtilities {
    // src: PC_PDB_2019 0x14063baf0
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace TESObjectREFR_Events {
    // src: PC_PDB_2019 0x140437ae0
    void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeType, const NiPointer<TESObjectREFR>& arTrap,
        const NiPointer<TESObjectREFR>& arTarget, const hkVector4f& arVelocity, const hkVector4f& arPosition,
        unsigned int auiMaterial, bool abInitialHit, hknpMotionPropertiesId::Preset aeMotionType);
}

// src: PC_PDB_2019 0x140641380
bool TESTrapListener::contactPointRemovedCallback(const hknpCollisionResult& arCollision)
{
    // Q14: the result is declared first, before the world and the two references; declared after the two
    // references the actor test reads the call result register instead of the saved target, and set straight
    // from the removal (no false preset) the function keeps one saved register less.
    bool bRemoved = false;

    // The trap owns the hit body; the target is the body that touched it.
    const hknpBSWorld& rWorld = *m_pWorld->m_pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(rWorld, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(rWorld, arCollision.m_queryBodyInfo.m_bodyId);
    if (pTrap && pTarget && pTarget->AsActor()) {
        // The actor is no longer in the trap's zone.
        bRemoved = RemoveTargetFromZone(arCollision.m_hitBodyInfo.m_bodyId, pTarget->GetHandle()) != 0;
        if (bRemoved) {
            // Q14: hkVector4f is only declared in this unit, so the two vectors, which the stop event does not
            // use, are SSE values of the same size and alignment handed over as hkVector4f references; two
            // hkVector4f locals give the same code.
            __m128 kVelocity;
            __m128 kPosition;

            // Tell the scripts that the trap stopped hitting the actor.
            BSScopedHandleRef<TESObjectREFR> sptarget(pTarget->GetHandle());
            BSScopedHandleRef<TESObjectREFR> sptrap(pTrap->GetHandle());
            TESObjectREFR_Events::SendTrapHit(TESTrapHitEvent::TRAP_HIT_STOP, sptrap, sptarget,
                reinterpret_cast<const hkVector4f&>(kVelocity), reinterpret_cast<const hkVector4f&>(kPosition), 0,
                false, hknpMotionPropertiesId::INVALID);
        }
    }
    return bRemoved;
}
}   // namespace ns_TESTrapListener_contactPointRemovedCallback

// @f4 0x140641c50  shared/havok/TESTrapListener.cpp:450
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActiveTriggers_BodyLeftTrigger {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hknpBody;
class TESObjectREFR;
class Actor;
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(uint32_t id) : value(id) {}
    bool operator==(const hknpBodyId& other) const { return value == other.value; }
    uint32_t value;
};

template <class THandleObject, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : THandleType(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
    bool operator!=(const BSPointerHandle& other) const { return this->iBits != other.iBits; }
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESHandle;

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);

    void* vtable;
    uint64_t unk08;
    NiAVObject* pSceneObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250(), unknown258(), unknown260(), unknown268(), unknown270(), unknown278(), unknown280(), unknown288(), unknown290(), unknown298();
    virtual void unknown2a0(), unknown2a8(), unknown2b0(), unknown2b8(), unknown2c0(), unknown2c8(), unknown2d0(), unknown2d8(), unknown2e0(), unknown2e8();
    virtual void unknown2f0(), unknown2f8(), unknown300(), unknown308(), unknown310(), unknown318(), unknown320(), unknown328(), unknown330(), unknown338();
    virtual void unknown340(), unknown348(), unknown350(), unknown358(), unknown360(), unknown368(), unknown370(), unknown378(), unknown380(), unknown388();
    virtual void unknown390(), unknown398(), unknown3a0(), unknown3a8(), unknown3b0(), unknown3b8(), unknown3c0(), unknown3c8(), unknown3d0(), unknown3d8();
    virtual void unknown3e0(), unknown3e8(), unknown3f0(), unknown3f8(), unknown400(), unknown408(), unknown410(), unknown418(), unknown420(), unknown428();
    virtual void unknown430(), unknown438(), unknown440(), unknown448(), unknown450();
    virtual NiAVObject* Get3D(bool backgroundLoad) const;
    virtual NiAVObject* GetFullyLoaded3D() const;

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESHandle GetHandle();
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldBeRagdolled() const;
};

class hknpShape;
class hknpBody
{
public:
    uint32_t GetCollisionLayer() const { return m_collisionFilterInfo & 0x7f; }

    float m_transform[16];
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint64_t m_aabbMin;
    uint64_t m_aabbMax;
    hknpBodyId m_id;
};


struct BSPrecisionTimeStamp
{
    BSPrecisionTimeStamp() : iTime(BSPrecisionTimer::GetTimer()) {}
    void Reset() { iTime = BSPrecisionTimer::GetTimer(); }
    __int64 iTime;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int ByteCount>
class BSTSmallArrayHeapAllocator;

template <>
class BSTSmallArrayHeapAllocator<4> : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
};

template <class TIteratorItem>
struct BSTArrayIterator
{
    BSTArrayIterator(TIteratorItem* item) : current(item) {}

    TIteratorItem* operator->() const { return current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }

    TIteratorItem* current;
};

template <class TArrayItem, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<TArrayItem> iterator;

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    TArrayItem& operator[](uint32_t index) { return static_cast<TArrayItem*>(this->QBuffer())[index]; }
    const TArrayItem& operator[](uint32_t index) const { return static_cast<const TArrayItem*>(this->QBuffer())[index]; }
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<TArrayItem*>(this->QBuffer())); }
    iterator at(uint32_t index) { if (this->size == 0) return iterator(0); return iterator(static_cast<TArrayItem*>(this->QBuffer()) + index); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<TArrayItem*>(this->QBuffer()) + this->size); }
    uint32_t Find(const TArrayItem& item, uint32_t start = 0) const
    {
        uint32_t result = static_cast<uint32_t>(-1);
        const uint32_t count = this->size;
        for (uint32_t index = start; index < count && result == static_cast<uint32_t>(-1); ++index)
        {
            if ((*this)[index] == item)
                result = index;
        }
        return result;
    }
    uint32_t Add(const TArrayItem& item);
    void RemoveFast(uint32_t index, uint32_t count)
    {
        const uint32_t oldSize = size;
        uint32_t moveCount = count;
        const uint32_t tailCount = oldSize - index - count;
        if (tailCount < moveCount)
            moveCount = tailCount;
        const uint32_t sourceIndex = oldSize - moveCount;
        MoveItems(this->QBuffer(), index, sourceIndex, moveCount, sizeof(TArrayItem));
        size -= count;
    }
    void Remove(uint32_t index, uint32_t count);
};

template <class TArrayItem, class TCompare, class TArrayAllocator, class TItem>
uint32_t Find(const BSTArray<TArrayItem, TArrayAllocator>& array, const TItem& item, uint32_t start, TCompare& compare)
{
    uint32_t result = static_cast<uint32_t>(-1);
    const uint32_t count = array.size;
    for (uint32_t index = start; index < count && result == static_cast<uint32_t>(-1); ++index)
    {
        if (compare(array[index], item))
            result = index;
    }
    return result;
}



template <class TArenaItem, class TArenaAllocator, uint32_t ArenaChunks>
class BSTObjectArena : public TArenaAllocator
{
public:
    BSTObjectArena()
        : unknown008(0), unknown010(&unknown008), unknown018(0), unknown030(0), unknown038(0)
    {
        unknown020.lanes = _mm_setzero_si128();
    }


    ~BSTObjectArena();

    struct ChunkRange
    {
        __m128i lanes;
    };


    uint64_t unknown008;
    void* unknown010;
    uint64_t unknown018;
    ChunkRange unknown020;
    uint64_t unknown030;
    uint32_t unknown038;
    uint32_t unknown03c;
};


template <class THandleObject, class THandleManagerType>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(TESHandle& handle, NiPointer<TESObjectREFR>& smartPointer);
};

namespace TESObjectREFR_Events
{
    void SendTriggerLeave(const NiPointer<TESObjectREFR>& triggerRef, const NiPointer<TESObjectREFR>& leaveRef);
}

struct hknpCollisionResult;

namespace ActiveTriggers
{

struct TrapTriggerInfo
{
    TrapTriggerInfo(TESHandle triggerHandle, TESHandle hitHandle)
        : hTriggerRef(triggerHandle), hHitRef(hitHandle)
    {
        kTriggerEventTimer.Reset();
    }

    TESHandle hTriggerRef;
    TESHandle hHitRef;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > HitBodiesA;
    BSPrecisionTimeStamp kTriggerEventTimer;
};

bool CompareTrapTriggerInfo(const TrapTriggerInfo& first, const TrapTriggerInfo& second)
{
    return first.hHitRef == second.hHitRef && first.hTriggerRef == second.hTriggerRef;
}

namespace
{

struct CollectorQuad
{
    CollectorQuad() : lanes(_mm_setzero_ps()) {}
    CollectorQuad(float lane) : lanes(_mm_set1_ps(lane)) {}
    __m128 lanes;
};

// The Havok query collector bases, as their constructors initialise them.
struct hknpBodyInfo
{
    // Q14: the SDK's inline clear of a body info, as the result's constructor calls it
    void clear()
    {
        m_bodyId = hknpBodyId(0x7fffffff);
        m_materialId = 0xffff;
        m_shapeKey = 0xffffffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }


    hknpBodyId m_bodyId;
    uint16_t m_materialId;
    uint16_t m_pad06;
    uint32_t m_shapeKey;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionResultStandIn
{
    hknpCollisionResultStandIn() : m_fraction(3.402820018375656e38f), m_hitResult(0)
    {
        m_queryBodyInfo.clear();
        m_hitBodyInfo.clear();
    }

    CollectorQuad m_position;
    CollectorQuad m_normal;
    float m_fraction;
    uint32_t m_pad24;
    hknpBodyInfo m_queryBodyInfo;
    hknpBodyInfo m_hitBodyInfo;
    uint64_t m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(1.8446726e+019f) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;

    uint32_t m_hints;
    CollectorQuad m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() : m_hasHit(false) {}

    hknpCollisionResultStandIn m_hit;
    bool m_hasHit;
    uint64_t m_unk88;
};

class hknpBSSpecificBodiesCollector : public hknpClosestHitCollector
{
public:
    hknpBSSpecificBodiesCollector(BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>* bodies)
        : m_pBodies(bodies)
    {
        m_hints = 1;
    }
    virtual void addHit(const hknpCollisionResult& result);
    virtual bool hasHit() const;

    BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>* m_pBodies;
};

}

struct __declspec(align(16)) SpecificBodiesVisitor
{
    SpecificBodiesVisitor(hknpBSSpecificBodiesCollector* collector, Actor* actor) : collector(collector), actor(actor) {}

    hknpBSSpecificBodiesCollector* collector;
    Actor* actor;
};

typedef BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32> BodyArena;

void bhkUtilFunctions_GatherBodies(NiAVObject* object, BodyArena& bodies); // bhkUtilFunctions::GatherNPCollisionObjects
void BSVisit_TraverseScenegraphNPCollision_lambda_aa2890f4(NiAVObject* object, const SpecificBodiesVisitor& visitor); // BSVisit::TraverseScenegraphNPCollision

} // namespace ActiveTriggers

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;
extern __declspec(thread) TESObjectREFR* ActiveTriggers_pIgnoreTriggerExitRefr;

namespace ActiveTriggers
{

// src: PC_PDB_2019 0x140641c50
void BodyLeftTrigger(const hknpBody& arExitBody, NiPointer<TESObjectREFR>& arspTriggerRef)
{
    TESObjectREFR* exitRef = 0;
    bhkNPCollisionObject* collisionObject = bhkNPCollisionObject::Getbhk(arExitBody);
    if (collisionObject)
        exitRef = TESObjectREFR::FindReferenceFor3D(collisionObject->pSceneObject);

    if (exitRef)
    {
        ActiveTriggers_TriggerDataLock.Lock(0);
        TESHandle hexitRef = exitRef->GetHandle();
        {
            TrapTriggerInfo temp(arspTriggerRef->GetHandle(), hexitRef);
            const uint32_t trapIndex = Find(ActiveTriggers_ActiveTriggersA, temp, 0, CompareTrapTriggerInfo);
            if (trapIndex != static_cast<uint32_t>(-1))
            {
                const uint32_t bodyIndex = ActiveTriggers_ActiveTriggersA[trapIndex].HitBodiesA.Find(arExitBody.m_id);
                if (bodyIndex != static_cast<uint32_t>(-1))
                {
                    Actor* actor = exitRef->cFormType == 0x41 ? static_cast<Actor*>(exitRef) : 0; // ACHR
                    if (ActiveTriggers_ActiveTriggersA[trapIndex].HitBodiesA.size == 1 && arExitBody.GetCollisionLayer() == 0x1e && actor && actor->ShouldBeRagdolled())
                    {
                        BodyArena bodyA;
                        bhkUtilFunctions_GatherBodies(actor->Get3D(false), bodyA);
                        if (bodyA.unknown038 != 0)
                        {
                            hknpBSSpecificBodiesCollector collector(&bodyA);
                            BSVisit_TraverseScenegraphNPCollision_lambda_aa2890f4(arspTriggerRef->GetFullyLoaded3D(), SpecificBodiesVisitor(&collector, actor));
                            if (collector.m_hasHit)
                                ActiveTriggers_ActiveTriggersA[trapIndex].HitBodiesA.Add(collector.m_hit.m_hitBodyInfo.m_bodyId);

                        }
                    }
                    ActiveTriggers_ActiveTriggersA[trapIndex].HitBodiesA.RemoveFast(bodyIndex, 1);
                }
                if (ActiveTriggers_ActiveTriggersA[trapIndex].HitBodiesA.size == 0)
                {
                    ActiveTriggers_ActiveTriggersA.Remove(trapIndex, 1);
                    NiPointer<TESObjectREFR> exitSmartPointer;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hexitRef, exitSmartPointer);
                    TESObjectREFR_Events::SendTriggerLeave(arspTriggerRef, exitSmartPointer);
                }
            }
        }
        ActiveTriggers_TriggerDataLock.Unlock();
    }
    else
    {
        TESHandle htrigger = arspTriggerRef->GetHandle();
        ActiveTriggers_TriggerDataLock.Lock(0);
        TESObjectREFR* tlsRef = ActiveTriggers_pIgnoreTriggerExitRefr;
        BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::iterator it(0);
        (&it)[0] = ActiveTriggers_ActiveTriggersA.begin();
        while (it != ActiveTriggers_ActiveTriggersA.end())
        {
            if (it->hTriggerRef == htrigger)
            {
                const uint32_t bodyIndex = it->HitBodiesA.Find(arExitBody.m_id);
                if (bodyIndex != static_cast<uint32_t>(-1))
                {
                    it->HitBodiesA.RemoveFast(bodyIndex, 1);
                    if (it->HitBodiesA.size == 0 && (!tlsRef || tlsRef->GetHandle() != it->hHitRef))
                    {
                        const uint32_t trapIndex = static_cast<uint32_t>(it.current - static_cast<TrapTriggerInfo*>(ActiveTriggers_ActiveTriggersA.QBuffer()));
                        ActiveTriggers_ActiveTriggersA.Remove(trapIndex, 1);
                        it = ActiveTriggers_ActiveTriggersA.at(trapIndex);
                        continue;
                    }
                }
            }
            ++it;
        }
        ActiveTriggers_TriggerDataLock.Unlock();
    }
}

} // namespace ActiveTriggers
}   // namespace ns_ActiveTriggers_BodyLeftTrigger
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1406423b0  shared/havok/TESTrapListener.cpp:773
namespace ns_TESTrapListener_lambda_fcd86065_operator_call {



template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};


template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};


namespace ActiveTriggers {
void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arspTrigger);
}

struct BodyLeftFunctor
{
    const hknpBody* pBody;

    int operator()(BSPointerHandle<TESObjectREFR>& ahTrigger) const;
};

// src: PC_PDB_2019 0x1406423b0
int BodyLeftFunctor::operator()(BSPointerHandle<TESObjectREFR>& ahTrigger) const
{
    NiPointer<TESObjectREFR> spTrigger;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTrigger, spTrigger);
    ActiveTriggers::BodyLeftTrigger(*pBody, spTrigger);
    return 1;
}
}   // namespace ns_TESTrapListener_lambda_fcd86065_operator_call

// @f4 0x140642710  bscore/BSTArray.h:648
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_ActiveTriggers {
#define BSTARRAY_SPECIAL_MEMBERS

// The small-array allocator: a local buffer of N bytes until the array outgrows it.  src: PC_PDB_2019 (class names)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return uiLocal ? cLocalBuffer : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
    }
};

class TESObjectREFR;

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};


// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

template <class T>
inline bool operator==(const BSPointerHandle<T>& arLhs, const BSPointerHandle<T>& arRhs)
{
    return arLhs.uiHandle == arRhs.uiHandle;
}

namespace TESObjectREFR_Events
{
void SendTriggerLeave(const NiPointer<TESObjectREFR>& arspTrigger, const NiPointer<TESObjectREFR>& arspTarget);
}

namespace ActiveTriggers
{
// One trap trigger: the trigger, the reference inside it, and a small array (layout from the game's code; names reasoned).
struct TrapTriggerInfo
{
    BSPointerHandle<TESObjectREFR> hTrigger;                                          // 0x00
    BSPointerHandle<TESObjectREFR> hTarget;                                           // 0x04
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTSmallArrayHeapAllocator<8> > kData;   // 0x08
    void* pUnknown20;                                                                 // 0x20 (not read here)
};

// Removes the entries of one trigger, telling the reference it left.  src: PC_PDB_2019 (RemoveFoundTrigger, hRemoveTrigger)
struct RemoveFoundTrigger
{
    BSContainer::ForEachResult operator()(const TrapTriggerInfo& arInfo, bool& abShouldDelete)
    {
        abShouldDelete = arInfo.hTrigger == hRemoveTrigger;
        if (abShouldDelete == true)
        {
            NiPointer<TESObjectREFR> spTrigger;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arInfo.hTrigger, spTrigger);
            NiPointer<TESObjectREFR> spTarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arInfo.hTarget, spTarget);
            if (spTrigger && spTarget)
                TESObjectREFR_Events::SendTriggerLeave(spTrigger, spTarget);
        }
        return BSContainer::kContinue;
    }

    const BSPointerHandle<TESObjectREFR> hRemoveTrigger;
};
}

// src: PC_PDB_2019 0x140642710
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::ConditionalRemove<ActiveTriggers::RemoveFoundTrigger>(
    ActiveTriggers::RemoveFoundTrigger& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_ActiveTriggers
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1429d9f30  shared/havok/TESTrapListener.cpp:54
namespace ns_init_fTrapHitEventDelayMS {
// src: PC_PDB_2019 0x1429d9f30: fTrapHitEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9f30 and its atexit
// destructor 0x142b70760.
SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
}   // namespace ns_init_fTrapHitEventDelayMS

// @f4 0x1429d9fa0  shared/havok/TESTrapListener.cpp:55
namespace ns_init_fTriggerEventDelayMS {
// src: PC_PDB_2019 0x1429d9fa0: fTriggerEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9fa0 and its atexit
// destructor 0x142b707a0.
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);
}   // namespace ns_init_fTriggerEventDelayMS

// @f4 0x142b70760
namespace ns_atexit_fTrapHitEventDelayMS {
// src: PC_PDB_2019 0x1429d9f30: fTrapHitEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9f30 and its atexit
// destructor 0x142b70760.
SettingT<INISettingCollection> fTrapHitEventDelayMS("fTrapHitEventDelayMS:Havok", 500.0f);
}   // namespace ns_atexit_fTrapHitEventDelayMS

// @f4 0x142b707a0
// src: PC_PDB_2019 0x1429d9fa0: fTriggerEventDelayMS. One definition, two functions: its dynamic initializer 0x1429d9fa0 and its atexit
// destructor 0x142b707a0.
SettingT<INISettingCollection> fTriggerEventDelayMS("fTriggerEventDelayMS:Havok", 500.0f);
