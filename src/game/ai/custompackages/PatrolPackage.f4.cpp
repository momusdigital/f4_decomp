// Functions of game/ai/custompackages/PatrolPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESFileContainer.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "stddef.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/LOADED_REF_DATA.h"
#include "types/PackageLocation.h"
#include "types/TESObjectCELL.h"
#include "types/ActorPackageData.h"

// @f4 0x140f57660  game/ai/custompackages/PatrolPackage.cpp:195
namespace ns_PatrolActorPackageData_SetNextReferenceForPatrol {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long iRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&iRefCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0];
    ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->iRefCount);
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->iRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template<class T>
NiPointer<T> Resolve(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle) {
    NiPointer<T> ref;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, ref);
    return ref;
}
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};
class PatrolActorPackageData {
public:
    virtual ~PatrolActorPackageData();
    int eState;
    float fCurrentTimeAtReference;
    ActorHandle hActor;
    BSTArray<RefHandle> References;
    unsigned iLoopAroundIndex;
    bool bCircularArray, bPatrolDirection;
    unsigned iCurrentReference;
    bool SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints);
};
extern bool PatrolActorPackageData_SetCurrentReference(PatrolActorPackageData *self, unsigned int aiRefIndex, bool abWaitForOccupiedPoints);
extern bool ExtraDataList_GetPatrolRefCanBeUsedBy(ExtraDataList *self, const TESObjectREFR *apUser);

// src: PC_PDB_2019 0x140f57660
bool PatrolActorPackageData::SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints)
{
    unsigned inextReference = iCurrentReference;
    bool bkeepPatrolling = true;
    if (bPatrolDirection) {
        if (++inextReference == References.size) {
            if (abRepeatable) {
                if (bCircularArray)
                    inextReference = iLoopAroundIndex;
                else {
                    inextReference = References.size == 1 ? 0 : inextReference - 2;
                    bPatrolDirection = false;
                }
            } else {
                inextReference = iCurrentReference;
                bkeepPatrolling = false;
            }
        }
    } else if (--inextReference == static_cast<unsigned>(-1)) {
        if (abRepeatable) {
            if (bCircularArray)
                bkeepPatrolling = false;
            else {
                inextReference = References.size == 1 ? 0 : 1;
                bPatrolDirection = true;
            }
        } else {
            inextReference = 0;
            bkeepPatrolling = false;
        }
    }
    if (abWaitForOccupiedPoints) {
        if (inextReference != iCurrentReference && !PatrolActorPackageData_SetCurrentReference(this, inextReference, abWaitForOccupiedPoints)) {
            unsigned isize = References.size;
            unsigned iavailable = isize - 1;
            for (unsigned i = 0; i < isize; ++i) {
                NiPointer<TESObjectREFR> spref = Resolve(References[i]);
                if (spref.ptr) {
                    if (i == iCurrentReference)
                        continue;
                    if (!spref.ptr || !ExtraDataList_GetPatrolRefCanBeUsedBy(spref.ptr->extraList, Resolve(hActor).ptr))
                        --iavailable;
                }
            }
            if (!iavailable)
                return SetNextReferenceForPatrol(abRepeatable, false);
        }
    } else
        iCurrentReference = inextReference;
    return bkeepPatrolling;
}
}   // namespace ns_PatrolActorPackageData_SetNextReferenceForPatrol

// @f4 0x140f57e80  game/ai/custompackages/PatrolPackage.cpp:101
namespace ns_PatrolActorPackageData_GetInitialReferenceForSetup {
struct BGSInventoryList;
struct BSStringPool__Entry;
struct BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_;
struct BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_;
struct TESBoundObject;
struct TESFileArray;
static_assert(sizeof(TESFileContainer) == 8, "size of TESFileContainer");
static_assert(offsetof(TESFileContainer, pArray) == 0, "pArray offset");
static_assert(sizeof(BSFixedString) == 8, "size of BSFixedString");
static_assert(offsetof(BSFixedString, pData) == 0, "pData offset");
static_assert(sizeof(BGSKeyword) == 40, "size of BGSKeyword");
static_assert(offsetof(BGSKeyword, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(BGSKeyword, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(BGSKeyword, iFormID) == 20, "iFormID offset");
static_assert(offsetof(BGSKeyword, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(BGSKeyword, cFormType) == 26, "cFormType offset");
static_assert(offsetof(BGSKeyword, cFormEditorID) == 32, "cFormEditorID offset");
struct BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
static_assert(sizeof(BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_) == 24, "size of BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_");
static_assert(offsetof(BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_, base_BSTArrayHeapAllocator) == 0, "base_BSTArrayHeapAllocator offset");
static_assert(offsetof(BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_, base_BSTArrayBase) == 16, "base_BSTArrayBase offset");
struct BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_ {
    ExtraDataList *pPtr;
};
static_assert(sizeof(BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_) == 8, "size of BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_");
static_assert(offsetof(BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_, pPtr) == 0, "pPtr offset");
static_assert(sizeof(NiPoint3A) == 16, "size of NiPoint3A");
static_assert(offsetof(NiPoint3A, x) == 0, "x offset");
static_assert(offsetof(NiPoint3A, y) == 4, "y offset");
static_assert(offsetof(NiPoint3A, z) == 8, "z offset");
static_assert(sizeof(OBJ_REFR) == 48, "size of OBJ_REFR");
static_assert(offsetof(OBJ_REFR, Angle) == 0, "Angle offset");
static_assert(offsetof(OBJ_REFR, Location) == 16, "Location offset");
static_assert(offsetof(OBJ_REFR, pObjectReference) == 32, "pObjectReference offset");
static_assert(sizeof(PackageLocation) == 32, "size of PackageLocation");
static_assert(offsetof(PackageLocation, eLocType) == 8, "eLocType offset");
static_assert(offsetof(PackageLocation, iRad) == 12, "iRad offset");
static_assert(offsetof(PackageLocation, uiRefCollectionIndex) == 16, "uiRefCollectionIndex offset");
static_assert(offsetof(PackageLocation, pObject) == 24, "pObject offset");
static_assert(sizeof(TESObjectREFR) == 272, "size of TESObjectREFR");
static_assert(offsetof(TESObjectREFR, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(TESObjectREFR, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(TESObjectREFR, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESObjectREFR, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(TESObjectREFR, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESObjectREFR, m_uiRefCount) == 40, "m_uiRefCount offset");
static_assert(offsetof(TESObjectREFR, mLock) == 96, "mLock offset");
static_assert(offsetof(TESObjectREFR, pSinksA) == 104, "pSinksA offset");
static_assert(offsetof(TESObjectREFR, pPendingRegistersA) == 128, "pPendingRegistersA offset");
static_assert(offsetof(TESObjectREFR, pPendingUnregistersA) == 152, "pPendingUnregistersA offset");
static_assert(offsetof(TESObjectREFR, cNotifying) == 176, "cNotifying offset");
static_assert(offsetof(TESObjectREFR, pParentCell) == 184, "pParentCell offset");
static_assert(offsetof(TESObjectREFR, data) == 192, "data offset");
static_assert(offsetof(TESObjectREFR, pLoadedData) == 240, "pLoadedData offset");
static_assert(offsetof(TESObjectREFR, pInventoryList) == 248, "pInventoryList offset");
static_assert(offsetof(TESObjectREFR, spExtraList) == 256, "spExtraList offset");
static_assert(offsetof(TESObjectREFR, usRefScale) == 264, "usRefScale offset");
static_assert(offsetof(TESObjectREFR, eModelState) == 266, "eModelState offset");
static_assert(offsetof(TESObjectREFR, bPredestroyed) == 267, "bPredestroyed offset");

struct ScopedRefPtr {
    TESObjectREFR *p;
    ScopedRefPtr() : p(0) {}
    ~ScopedRefPtr() {
        if (p) {
            ((BSHandleRefObject *)((char *)p + 0x20))->DecRefCount();
        }
    }
    ScopedRefPtr &operator=(TESObjectREFR *rhs) {
        if (p != rhs) {
            if (rhs) {
                ((BSHandleRefObject *)((char *)rhs + 0x20))->IncRefCount();
            }
            if (p) {
                ((BSHandleRefObject *)((char *)p + 0x20))->DecRefCount();
            }
            p = rhs;
        }
        return *this;
    }
};

extern uint64_t TESObjectREFR_GetHandle(uint64_t, uint64_t);
extern TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR*, BGSKeyword*);
extern TESObjectREFR* PackageLocation_GetLocReference(PackageLocation*);

uint32_t * PatrolActorPackageData_GetInitialReferenceForSetup(uint32_t *argument1,TESObjectREFR *apActor,int64_t apPack)
{
  ScopedRefPtr ref;
  uint32_t *handle;
  uint8_t buffer8 [8];

  *argument1 = 0;
  if (*(PackageLocation **)(apPack + 0x38) != (PackageLocation *)0x0) {
    ref = PackageLocation_GetLocReference(*(PackageLocation **)(apPack + 0x38));
  }
  if (ref.p == (TESObjectREFR *)0x0) {
    ref = TESObjectREFR_GetLinkedRef(apActor, (BGSKeyword *)0x0);
  }
  if (ref.p != (TESObjectREFR *)0x0) {
    handle = (uint32_t *)TESObjectREFR_GetHandle((uint64_t)(ref.p), (uint64_t)(buffer8));
    *argument1 = *handle;
  }
  return argument1;
}
}   // namespace ns_PatrolActorPackageData_GetInitialReferenceForSetup

// @f4 0x140f58110  game/ai/custompackages/PatrolPackage.cpp:52
namespace ns_PatrolActorPackageData_ClearReservedPatrolRef {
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

class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;



// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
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

// A reference's extra data.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::SetPatrolRefInUse)
    bool SetPatrolRefInUse(TESObjectREFR* apRef);
};



// What a patrol package keeps per actor.  src: PC_PDB_2019 PatrolActorPackageData
class PatrolActorPackageData : public ActorPackageData {
public:
    // The value names are not known.
    enum PATROL_STATE {
        PATROL_STATE_0 = 0
    };

protected:
    void ClearReservedPatrolRef();

public:
    PATROL_STATE eState;
    float fCurrentTimeAtReference;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    Unknown_Array<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > References;
    uint32_t iLoopAroundIndex;
    bool bCircularArray;
    bool bPatrolDirection;
    uint32_t iCurrentReference;
};

// Releases the patrol reference the actor had reserved.
// src: PC_PDB_2019 0x140f58110
void PatrolActorPackageData::ClearReservedPatrolRef()
{
    if (iCurrentReference < References.size) {
        NiPointer<TESObjectREFR> spoldRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(References[iCurrentReference], spoldRef);
        if (spoldRef) {
            spoldRef->spExtraList->SetPatrolRefInUse(nullptr);
        }
    }
}
}   // namespace ns_PatrolActorPackageData_ClearReservedPatrolRef

// @f4 0x140f58190  game/ai/custompackages/PatrolPackage.cpp:332
namespace ns_PatrolActorPackageData_SetCurrentReference {
class PatrolActorPackageData;
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
struct TESObjectREFR {
    char formData[0x20];
    BSHandleRefObject handle;
    char referenceData[0xd0];
    ExtraDataList* extraList;
};
struct Actor : TESObjectREFR {};
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handle.DecRef(); }
};
struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* aHandle, void* spSmartPointerOut);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* aHandle, void* spSmartPointerOut);
extern bool ExtraDataList_SetPatrolRefInUse(ExtraDataList* self, TESObjectREFR* apUser);
extern void PatrolActorPackageData_ClearReservedPatrolRef(PatrolActorPackageData* self);

class PatrolActorPackageData {
    void* vtable;
    int eState;
    float fCurrentTimeAtReference;
    unsigned hActor;
    ReferenceArray References;
    unsigned iLoopAroundIndex;
    bool bCircularArray, bPatrolDirection;
    unsigned iCurrentReference;
protected:
    bool SetCurrentReference(unsigned aiRefIndex, bool abWaitForOccupiedPoints);
};

// src: PC_PDB_2019 0x140f58190
bool PatrolActorPackageData::SetCurrentReference(unsigned aiRefIndex, bool abWaitForOccupiedPoints)
{
    bool success = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hActor, &spactor);
    unsigned last = (References.size > 1 ? References.size : 1) - 1;
    if (aiRefIndex > last)
        aiRefIndex = last;
    if (References.size && bCircularArray) {
        TESObjectREFR* resolved = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(static_cast<unsigned*>(References.data) + aiRefIndex, &resolved);
        NiPointer<TESObjectREFR> spnewRef;
        spnewRef.ptr = resolved;
        if (!abWaitForOccupiedPoints ||
            (spnewRef.ptr && ExtraDataList_SetPatrolRefInUse(spnewRef.ptr->extraList, spactor.ptr))) {
            if (iCurrentReference != aiRefIndex) {
                PatrolActorPackageData_ClearReservedPatrolRef(this);
                iCurrentReference = aiRefIndex;
            }
            success = true;
        }
    } else {
        iCurrentReference = aiRefIndex;
        success = true;
    }
    return success;
}
}   // namespace ns_PatrolActorPackageData_SetCurrentReference
