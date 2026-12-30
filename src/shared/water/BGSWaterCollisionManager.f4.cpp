// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "NiPoint3A.h"
#include "types/ExtraDataList.h"
#include "types/ImageSpaceManager.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/TESWaterSystem.h"
#include "types/LOADED_REF_DATA.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hknpEventSignal.h"

// @f4 0x1407d7ee0  shared/water/BGSWaterCollisionManager.cpp:961
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ResetAllWaterRefData {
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

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return data[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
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
        spSmartPointerOut = rEntry.spPointer.m_pObject;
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
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

class TESWaterForm;



// A BSTSmallArray<hknpBodyId,1>: one body id inline, more on the heap.  src: PC_PDB_2019 (BSTSmallArray layout)
struct Unknown_SmallArray {
    uint32_t capacity;
    void* data;
    uint32_t size;
};

class bhkNPCollisionObject;

// The water collision of the references in one kind of water.  src: PC_PDB_2019 BGSWaterCollisionManager
class BGSWaterCollisionManager {
public:
    // A reference in the water.  src: PC_PDB_2019 BGSWaterCollisionManager::RefInWater
    struct RefInWater {
        Unknown_SmallArray BodyIdA;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        unsigned int CameraBodyId;
    };

    // src: PC_PDB_2019 BGSWaterCollisionManager::BGSWaterUpdateI
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();

    protected:
        virtual void ResetAllWaterRefData() const;

    public:
        unsigned int uiFlags;
        Unknown_Array<RefInWater*> ObjectA;
        BGSWaterUpdateI* pNext;
        TESWaterForm* pWaterType;
        void* pCurrents;
        NiPointer<bhkNPCollisionObject> spColObj;
    };
};

// Clears the water height and type of every loaded reference in this water.
// src: PC_PDB_2019 0x1407d7ee0
void BGSWaterCollisionManager::BGSWaterUpdateI::ResetAllWaterRefData() const
{
    for (uint32_t i = 0; i < ObjectA.size; ++i) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ObjectA[i]->hRef);
        if (spref) {
            if (spref->pLoadedData) {
                spref->pLoadedData->fRelevantWaterHeight = -FLT_MAX;
                spref->pLoadedData->pCurrentWaterType = nullptr;
            }
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ResetAllWaterRefData

// @f4 0x1407d7f90  shared/water/BGSWaterCollisionManager.cpp:1127
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_Add {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESWaterForm;
class TESObjectREFR;
namespace BSCurrent {
    class ActionArray;
}

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_WATER = 0x22
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// A handle to an object in the handle table (the shared header has no members yet).
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;   // 0x0
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// A reference in the world (only the member used here; the shared header does not declare it yet).
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};



// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0
    };

    unsigned char                    m_transform[0x40];       // 0x00
    hkFlags<FlagsEnum, hkUint8>      m_flags;                 // 0x40
    unsigned char                    unk41[3];
    hkUint32                         m_collisionFilterInfo;   // 0x44: the collision layer in its low 7 bits
    unsigned char                    unk48[0x48];
};


// Holds read access to a physics world for its scope.
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// The engine's physics world (layout from the 2019 PC symbols; only the members used here).
class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aBodyId)
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[aBodyId.value()];
    }

    unsigned char         unk000[0x20];
    hkArray<hknpBody>     m_bodies;              // 0x20
    unsigned char         unk030[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// The collision layers (values from the game's layer table; the names follow the editor's layer list).
enum COL_LAYER
{
    COL_LAYER_CLUTTER = 4,
    COL_LAYER_WEAPON = 5,
    COL_LAYER_PROJECTILE = 6,
    COL_LAYER_BIPED = 8,
    COL_LAYER_PROPS = 10,
    COL_LAYER_TRIGGER = 12,
    COL_LAYER_TERRAIN = 13,
    COL_LAYER_TRAP = 14,
    COL_LAYER_CLUTTER_LARGE = 29,
    COL_LAYER_CHARCONTROLLER = 30,
    COL_LAYER_DEADBIP = 32,
    COL_LAYER_BIPED_NO_CC = 33,
    COL_LAYER_CAMERASPHERE = 36
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

class TESWaterSystem
{
public:
    void SetCurrentWaterType(TESWaterForm* apWaterType);
};

// ImageSpaceManager::SetUnderwaterBaseData (not named in the map).
void ImageSpaceManager_SetUnderwaterBaseData(ImageSpaceManager* apManager, const void* apBaseData);

// A water form (only the member used here).
class TESWaterForm
{
public:
    unsigned char unk000[0x208];
    unsigned char* pImageSpace;   // 0x208: TESImageSpace (its base data starts at +0x20)
};

// The water system.
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
// The image space manager.
extern ImageSpaceManager* ImageSpaceManager_pInstance;
// The player.
extern TESObjectREFR* pPlayer_2;


// Index of the first item the predicate accepts, from auiStart, or -1.
template <class T, class F, class A, class K>
inline unsigned int Find(const BSTArray<T, A>& arArray, const K& arKey, unsigned int auiStart, F* apFunc)
{
    F* pFunc = apFunc;
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (pFunc(static_cast<const T*>(arArray.data)[i], arKey))
            uiIndex = i;
    }
    return uiIndex;
}

// Adds an item at the end of the array (the array's inline Add).
template <class T, class A>
inline unsigned int AddToArray(BSTArray<T, A>& arArray, const T& arItem)
{
    BSTArrayAllocatorFunctor<A> allocator(&arArray);
    const unsigned int uiIndex = arArray.AddUninitialized(allocator, arArray.capacity, sizeof(T));
    if (uiIndex != 0xFFFFFFFF)
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}

class BGSWaterCollisionManager
{
public:
    // A reference with bodies in a water volume (0x20 bytes).
    class RefInWater
    {
    public:
        RefInWater(ObjectRefHandle& arRef, hknpBodyId aBodyId, bool abCamera);
        bool AddIfNew(hknpBodyId aBodyId, bool abCamera);

        BSTArray<hknpBodyId, BSTArrayHeapAllocator> BodyA;   // 0x00: the reference's bodies in the water
        ObjectRefHandle                             hRef;    // 0x18
    };

    // One water volume and the references in it (layout from the 2019 PC symbols).
    class BGSWaterUpdateI : public BSIntrusiveRefCounted
    {
    public:
        virtual ~BGSWaterUpdateI();
        // Slots 1 to 5 are not used here.
        virtual void VirtualSlot1();
        virtual void VirtualSlot2();
        virtual void VirtualSlot3();
        virtual void VirtualSlot4();
        virtual void VirtualSlot5();
        virtual bool AffectsCamera();   // slot 6: whether the camera entering this water goes underwater (name reasoned)

    protected:
        bool Add(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld);

        unsigned int                                  uiFlags;      // 0x0C
        BSTArray<RefInWater*, BSTArrayHeapAllocator>  ObjectA;      // 0x10
        BGSWaterUpdateI*                              pNext;        // 0x28
        TESWaterForm*                                 pWaterType;   // 0x30
        BSCurrent::ActionArray*                       pCurrents;    // 0x38
        bhkNPCollisionObject*                         spColObj;     // 0x40: NiPointer<bhkNPCollisionObject>
        unsigned char                                 RemovePostUpdate[0x30];   // 0x48: BSTSet<hknpBodyId>
    };
};

// BGSWaterCollisionManager::FindByHandle: tells whether the entry is for the reference. Add's code shows that its body
// is known where Add is compiled (the handle stays in a register across the calls), so it is carried here under its
// address.
bool BGSWaterCollisionManager_FindByHandle(const BGSWaterCollisionManager::RefInWater* apRefInWater, ObjectRefHandle ahRef)
{
    return apRefInWater->hRef.iBits == ahRef.iBits;
}

// src: PC_PDB_2019 0x1407d7f90
bool BGSWaterCollisionManager::BGSWaterUpdateI::Add(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld)
{
    AutoMemContext memContext(MEM_CONTEXT_WATER);
    bool bResult = false;
    if (aBodyId.isValid())
    {
        const hknpBody& rBody = apPhysicsWorld->getBody(aBodyId);
        bool bCamera = false;
        bool bTrackBody = false;
        TESObjectREFR* pRef = 0;
        switch (static_cast<COL_LAYER>(rBody.m_collisionFilterInfo & 0x7F))
        {
        case COL_LAYER_CLUTTER:
        case COL_LAYER_WEAPON:
        case COL_LAYER_PROJECTILE:
        case COL_LAYER_BIPED:
        case COL_LAYER_PROPS:
        case COL_LAYER_TRIGGER:
        case COL_LAYER_TERRAIN:
        case COL_LAYER_TRAP:
        case COL_LAYER_CLUTTER_LARGE:
        case COL_LAYER_DEADBIP:
        case COL_LAYER_BIPED_NO_CC:
            bTrackBody = rBody.m_flags.noneIsSet(hknpBody::IS_STATIC);
            break;
        case COL_LAYER_CHARCONTROLLER:
            bTrackBody = true;
            break;
        case COL_LAYER_CAMERASPHERE:
            if (AffectsCamera())
            {
                TESWaterForm* pWater = pWaterType;
                pRef = pPlayer_2;
                bCamera = true;
                BSTSingletonSDMBase_pinstanceS_TESWaterSystem->SetCurrentWaterType(pWater);
                if (pWater->pImageSpace)
                    ImageSpaceManager_SetUnderwaterBaseData(ImageSpaceManager_pInstance, pWater->pImageSpace + 0x20);
                bTrackBody = true;
            }
            break;
        }
        if (bTrackBody)
        {
            if (!pRef)
                pRef = TESHavokUtilities::FindBodyIdRef(*apPhysicsWorld, aBodyId);
            if (pRef)
            {
                ObjectRefHandle htarget = pRef->GetHandle();
                const unsigned int uiIndex = Find(ObjectA, htarget, 0, &BGSWaterCollisionManager_FindByHandle);
                if (uiIndex != 0xFFFFFFFF)
                {
                    bResult = static_cast<RefInWater**>(ObjectA.QBuffer())[uiIndex]->AddIfNew(aBodyId, bCamera);
                }
                else
                {
                    RefInWater* pRefInWater = new RefInWater(htarget, aBodyId, bCamera);
                    AddToArray(ObjectA, pRefInWater);
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_Add
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1407d8760  shared/water/BGSWaterCollisionManager.cpp:1407
namespace ns_BGSWaterCollisionManager_bhkWaterfall_dtor {
struct hknpEventHandlerInput;
struct hknpEvent;
struct bhkWorld;



template <class P0, class P1>
class hkSignal2;

class hknpWorld
{
public:
    hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>* hknpWorld_getEventSignal_hknpBodyId(int32_t eventType, hknpBodyId bodyId);
};

class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId();
    bhkWorld* GetWorld();
    hknpWorld* AccessWorld();
};


class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted
    {
    public:
        virtual ~BGSWaterUpdateI();

        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        bhkNPCollisionObject* collisionObject;
    };

    class bhkWaterfall : public BGSWaterUpdateI
    {
    public:
        virtual ~bhkWaterfall();
        void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
    };
};

template <class P0, class P1>
class hkSignal2
{
public:
    hkBool unsubscribe(BGSWaterCollisionManager::bhkWaterfall* object, void (BGSWaterCollisionManager::BGSWaterUpdateI::*method)(P0, P1));
};

BGSWaterCollisionManager::bhkWaterfall::~bhkWaterfall()  // src: RTTI
{
    if (collisionObject && collisionObject->GetWorld())
    {
        bhkNPCollisionObject* object = collisionObject;
        object->AccessWorld()->hknpWorld_getEventSignal_hknpBodyId(0, object->GetBodyId())
            ->unsubscribe(this, static_cast<void (BGSWaterUpdateI::*)(const hknpEventHandlerInput&, const hknpEvent&)>(&bhkWaterfall::BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent));
    }
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_dtor

// @f4 0x1407d8950  shared/water/BGSWaterCollisionManager.cpp:1460
#pragma push_macro("g_vectorfConstants")
namespace ns_BGSWaterCollisionManager_AutoWater_ctor {
#define g_vectorfConstants g_vectorfConstants_2

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;       // thread is inside a physics step

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);

static inline void* AllocateFromManager(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        char m_massConfig[16];
        hkTransformf *m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
        BuildConfig();
    };
    static hknpConvexShape* createFromAabb(const hkAabb&, float, const BuildConfig&);
};
struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial {
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    char materialState[0x3f];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};


class bhkNPCollisionObject {
public:
    struct VTable {
        void* destructor;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* methods[0x170 / 8 - 2];
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    };
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);
    hknpBodyId GetBodyId() const;

    VTable* vtable;
    long refCount;
    char objectState[0x24];
};

extern hknpEventSignal& hknpWorld_getEventSignal_hknpBodyId(hknpBSWorld*, int, hknpBodyId);

namespace BGSWaterCollisionManager { class BGSWaterUpdateI; }
typedef void (BGSWaterCollisionManager::BGSWaterUpdateI::*WaterHandler)(const hknpEventHandlerInput&,const hknpEvent&);
namespace BGSWaterCollisionManager {
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        BGSWaterUpdateI();
        virtual ~BGSWaterUpdateI();
        void onTriggerEvent(const hknpEventHandlerInput&, const hknpEvent&);
        unsigned uiFlags;
        char ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        bhkNPCollisionObject* spColObj;
        char RemovePostUpdate[48];
    };
    class AutoWater : public BGSWaterUpdateI {
    public:
        AutoWater(const hkAabb&, bhkWorld&);
        virtual ~AutoWater();
        hkAabb Aabb;
    };
}

extern void* hkSignal2_subscribe_AutoWater(hknpEventSignal*, BGSWaterCollisionManager::AutoWater*, WaterHandler, const char*);

// src: PC_PDB_2019 0x1407d8950
BGSWaterCollisionManager::AutoWater::AutoWater(const hkAabb& arAabb, bhkWorld& arPhysicsWorld) : Aabb(arAabb) {
    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 0x2000b;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = hknpConvexShape::createFromAabb(arAabb, 0.01f, hknpConvexShape::BuildConfig());
    body.m_flags.orWith(HKNP_BODY_FLAG_BOUND);
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    hknpMaterial& material = data->m_materials.expandOne();
    material.m_triggerType = 2;
    material.synchronizeFlags();
    data->m_referencedObjects.pushBack(body.m_shape);
    body.m_shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
    data->removeReference();
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0,*system);
    bhkNPCollisionObject* previous = spColObj;
    if (previous != object) {
        if (object) _InterlockedIncrement(&object->refCount);
        spColObj = object;
        if (previous) {
            unsigned count = _InterlockedDecrement(&previous->refCount);
            if (!count) previous->vtable->DeleteThis(previous);
        }
    }
    spColObj->vtable->SetWorld(spColObj, &arPhysicsWorld);
    WorldLock lock(&arPhysicsWorld);
    hknpBSWorld* world = arPhysicsWorld.world;
    hkSignal2_subscribe_AutoWater(&hknpWorld_getEventSignal_hknpBodyId(world,0,spColObj->GetBodyId()),this,&BGSWaterUpdateI::onTriggerEvent,"AutoWater");
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_ctor
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1407d9070  shared/water/BGSWaterCollisionManager.cpp:492
#pragma push_macro("VSLOT")
namespace ns_BGSWaterCollisionManager_ApplyCurrent {
#define VSLOT(n) virtual void VirtualSlot##n();




class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpBody
{
public:
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;          // 00
    hkUint32 m_flags;                  // 40
    hkUint32 m_collisionFilterInfo;    // 44
    hkUint8 m_pad48[0x68 - 0x48];
    hknpMotionId m_motionId;           // 68
    hkUint8 m_pad6c[0x70 - 0x6c];
    hkUint16 m_materialId;             // 70
    hkUint8 m_pad72[0x90 - 0x72];
};


class hknpMaterialLibrary
{
public:
    const hknpMaterial& getEntry(hkUint16 id) const { return m_entries[id]; }

    hkUint8 m_pad00[0x28];
    hknpMaterial* m_entries;           // 28
};

class hknpMotion
{
public:
    __forceinline const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(&m_inverseInertia[0]);
        return invInertia.getComponent<3>();
    }

    hkUint8 m_pad00[0x20];
    hkHalf m_inverseInertia[4];        // 20
    hkUint8 m_pad28[0x80 - 0x28];
};

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& velocityOut) const;

    __forceinline const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                   // 020
    hkUint8 m_pad030[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;                // 0E0
    hkUint8 m_pad0f0[0x5c8 - 0xf0];
    hknpMaterialLibrary* m_materialLibrary;       // 5C8
    hkUint8 m_pad5d0[0x690 - 0x5d0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;   // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    void applyBodyLinearImpulse(hknpBodyId bodyId, const hkVector4f& impulse);   // applyBodyLinearImpulse
    void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& impulse);   // applyBodyAngularImpulse

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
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

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A angle;                   // 00
    NiPoint3A location;                // 10
    TESBoundObject* objectReference;             // 20
};

class TESObjectREFR : public TESForm
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193)
    virtual bool ApplyCurrent(float afDeltaTime, const hkVector4f& arLinVel, const hkVector4f& arAngVel);   // +0x610

    hkUint8 pad020[0xb8 - 0x20];
    TESObjectCELL* pParentCell;        // B8
    OBJ_REFR data;                     // C0
};

namespace BSCurrent
{
    class Point
    {
    public:
        Point(const __m128& arPosition, const __m128& arLinVel, const __m128& arAngVel);

        __m128 kPosition;              // 00
        hkVector4f kLinVel;            // 10
        hkVector4f kAngVel;            // 20
    };

    class ActionArray
    {
    public:
        bool Do(Point& arPoint) const;

        __m128* pBuffer;
        unsigned int uiBufferSize;
        unsigned int uiEffectiveSize;
        unsigned int uiCount;
    };
}

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
    };
    extern const XMVECTORI32 g_XMMask3;
}

extern __m128 vBS2HkScaleSC_BGSWaterCollisionManager;   // vBS2HkScaleSC

namespace BGSWaterCollisionManager
{
    void ApplyCurrent(float afDeltaTime, TESObjectREFR* apRef, hknpBodyId aBodyId, const BSCurrent::ActionArray& arCurrents);
}

// src: PC_PDB_2019 0x1407d9070
void BGSWaterCollisionManager::ApplyCurrent(float afDeltaTime, TESObjectREFR* apRef, hknpBodyId aBodyId, const BSCurrent::ActionArray& arCurrents)
{
    hknpBSWorld* pWorld = apRef->pParentCell->GetHavokWorld()->pWorld;
    const hknpBody& body = pWorld->getBody(aBodyId);
    const hknpMaterialLibrary* pMaterials = pWorld->getMaterialLibrary();
    const bool bCharacter = (body.m_collisionFilterInfo & 0x7f) == 30;

    hkVector4f hkangVel;
    hkVector4f hkpos;
    hkVector4f linVel;
    hkSimdFloat32 mass;
    if (!bCharacter)
    {
        if (pMaterials->getEntry(body.m_materialId).m_triggerType != 0)
            return;
        hkpos = body.getTransform().getTranslation();
        linVel = pWorld->getBodyLinearVelocity(aBodyId);
        pWorld->getBodyAngularVelocity(aBodyId, hkangVel);
        const hknpMotion& motion = pWorld->getMotion(body.m_motionId);
        hkSimdFloat32 motionMass;
        motionMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(motion.getInverseMass());
        mass = hkSimdFloat32(motionMass.getReal());
    }
    else
    {
        linVel = hkVector4f::getZero();
        hkpos.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&apRef->data.location.x), vBS2HkScaleSC_BGSWaterCollisionManager), DirectX::g_XMMask3.v);
        hkangVel = linVel;
        mass = hkSimdFloat32(1.0f);
    }

    hkVector4f hklinPoint;
    hklinPoint.setXYZ_W(linVel, mass);
    const hkVector4f angVel = hkangVel;
    BSCurrent::Point myPoint(hkpos.m_quad, hklinPoint.m_quad, angVel.m_quad);
    if (arCurrents.Do(myPoint))
    {
        const hkVector4f linVel2 = myPoint.kLinVel;
        const hkVector4f hkangPoint = myPoint.kAngVel;
        if (bCharacter)
        {
            apRef->ApplyCurrent(afDeltaTime, linVel2, hkangPoint);
        }
        else
        {
            hknpBSWorld* pImpulseWorld = apRef->pParentCell->GetHavokWorld()->pWorld;
            bhkWorldLock lock(pImpulseWorld, bhkWorldLock::kWrite);
            hkSimdFloat32 dt;
            dt.setFromFloat(afDeltaTime);
            hkVector4f impulse;
            impulse.setMul(dt, linVel2);
            pImpulseWorld->applyBodyLinearImpulse(aBodyId, impulse);
            impulse.setMul(dt, hkangPoint);
            pImpulseWorld->applyBodyAngularImpulse(aBodyId, impulse);
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_ApplyCurrent
#pragma pop_macro("VSLOT")

// @f4 0x1407d9390  shared/water/BGSWaterCollisionManager.cpp:799
namespace ns_BGSWaterCollisionManager_lambda_7caa45bb_operator_call {
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern const float real_7f7fffff;

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void Release() {
        if (((_InterlockedDecrement(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    void SetUnderwater(bool underwater);
    char prefix[0x20];
    NiRefObject handleRef;
};
struct SmartPtr { TESObjectREFR* pointer; SmartPtr() : pointer(nullptr) {} };
bool ResolveHandle(const unsigned int*, SmartPtr&);

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    unsigned int capacityAndFlags;
    union { void* heap; unsigned char local[8]; };
    void* Data() {
        return (capacityAndFlags & 0x80000000u) ? local : heap;
    }
};
void BSTArrayBase_dtor(BSTArrayBase* base);

struct RefInWater {
    BSTSmallArrayHeapAllocatorCore storage;
    BSTArrayBase entries;
    unsigned int padding;
    unsigned int handle;
    int waterState;
    ~RefInWater() {
        if (storage.Data()) { storage.Deallocate(); entries.size = 0; }
        BSTArrayBase_dtor(&entries);
    }
    static void operator delete(void* data);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* Get() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);
};

inline void RefInWater::operator delete(void* data) {
    MemoryManager::Get()->Deallocate(data, false);
}

struct AdoptedRef {
    TESObjectREFR* pointer;
    explicit AdoptedRef(TESObjectREFR* p) : pointer(p) {}
    ~AdoptedRef() { if (pointer) pointer->handleRef.Release(); }
    TESObjectREFR* operator->() const { return pointer; }
};
class WaterCollisionCleanup {
public:
    unsigned int operator()(RefInWater* apRefInWater) const;
};

// src: PC_PDB_2019 0x1407d9390
unsigned int WaterCollisionCleanup::operator()(RefInWater* apRefInWater) const
{
    if (apRefInWater->waterState != 0x7fffffff)
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem->SetUnderwaterVariables(false, real_7f7fffff);
    SmartPtr resolved;
    ResolveHandle(&apRefInWater->handle, resolved);
    AdoptedRef spref(resolved.pointer);
    if (spref.pointer)
        spref->SetUnderwater(false);
    delete apRefInWater;
    return 1;
}
}   // namespace ns_BGSWaterCollisionManager_lambda_7caa45bb_operator_call

// @f4 0x142bbf5b0
// src: PC_PDB_2019 0x142a682f0: fFloatingObjectBobbingForceMultiplier. One definition, two functions: its dynamic initializer 0x142a682f0 and its atexit
// destructor 0x142bbf5b0.
SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier("fFloatingObjectBobbingForceMultiplier:Havok", 0.1f);

// @f4 0x142bbf5f0
// src: PC_PDB_2019 0x142a68360: fFloatingObjectClampOffsetForceDistanceFromCenter. One definition, two functions: its dynamic initializer 0x142a68360 and its atexit
// destructor 0x142bbf5f0.
SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter("fFloatingObjectClampOffsetForceDistanceFromCenter:Havok", 0.1f);

// @f4 0x142bbf630
// src: PC_PDB_2019 0x142a683d0: fFloatingObjectFlattenedPrecisionMod. One definition, two functions: its dynamic initializer 0x142a683d0 and its atexit
// destructor 0x142bbf630.
SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod("fFloatingObjectFlattenedPrecisionMod:Havok", 0.01f);

// @f4 0x142bbf670
// src: PC_PDB_2019 0x142a68440: fFloatingObjectStartBobAtSubmergedPercent. One definition, two functions: its dynamic initializer 0x142a68440 and its atexit
// destructor 0x142bbf670.
SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent("fFloatingObjectStartBobAtSubmergedPercent:Havok", 0.25f);

// @f4 0x142bbf6b0
// src: PC_PDB_2019 0x142a68510: fWaterGravityFactor. One definition, two functions: its dynamic initializer 0x142a68510 and its atexit
// destructor 0x142bbf6b0.
SettingT<INISettingCollection> fWaterGravityFactor("fWaterGravityFactor:Havok", 0.1f);
