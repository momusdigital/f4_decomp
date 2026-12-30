// Functions of game/ai/custompackages/FleePackage in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include "shared/DetectionLevels.h"
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"
#include "shared/TESPackageData.h"
#include "types/BGSIdleCollection.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"

// @f4 0x140f53c40  game/ai/custompackages/FleePackage.cpp:46
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_FleePackage_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    char eLocType;
    unsigned iRad, uiRefCollectionIndex;
    TESForm* pObject;
    void SetLocReference(TESObjectREFR*);
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
extern void PackageLocation_SetLocCell(PackageLocation*, TESForm*);

enum PACK_TARG_TYPE { kReference };
class PackageTarget {
public:
    PackageTarget();
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    unsigned char eTargType;
    TESForm* pObject;
    int iValue;
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);
    void operator delete(void* mem) { MemoryManager::Instance().Deallocate(mem, false); }
};
enum PTYPE { kFlee = 22 };
class TESPackage : public TESForm {
public:
protected:
    TESPackage();
public:
    void SetPackageLocation(const PackageLocation*);
    void SetPackageTarget(PackageTarget*);
    void SetPackType(PTYPE);
    void SetIsCreated(bool);
    struct { unsigned flags; char data[12]; } PackData;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    BGSIdleCollection* pIdleCollection;
    char packSched[16];
    void *packConditions, *pCombatStyle, *pOwnerQuest;
    char OnBegin[24], OnEnd[24], OnChange[24];
    int ePROCEDURE_TYPE;
    unsigned uiRefCount;
};

class FleePackage : public TESPackage {
public:
    FleePackage(TESObjectREFR* apActor, TESObjectCELL* pcell, TESObjectREFR* apRef);
    virtual ~FleePackage();
    struct AvoidRefs : BSTArrayHeapAllocator, BSTArrayBase {} AvoidRefsA;
    NiPoint3 pFleePoint;
    float fFleeTimer;
    unsigned hTeleportDoor, hRefFleeTo;
    bool bEvaluatePoint, bCombatMode, bFleeSucceeded, bknowstarget, busehorse;
};
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x140f53c40
FleePackage::FleePackage(TESObjectREFR* apActor, TESObjectCELL* pcell, TESObjectREFR* apRef)
    : hTeleportDoor(0), hRefFleeTo(0)
{
    SetPackType(kFlee);
    PackData.flags |= 6;
    bEvaluatePoint = true;
    if (apActor) {
        PackageLocation* location = new PackageLocation;
        if (!pcell && !apRef) {
            location->SetLocReference(apActor);
            bEvaluatePoint = true;
        } else {
            if (apRef)
                location->SetLocReference(apRef);
            else
                PackageLocation_SetLocCell(location, pcell);
            bEvaluatePoint = false;
        }
        SetPackageLocation(location);
        delete location;
        PackageTarget* target = new PackageTarget;
        SetPackageTarget(target);
        delete target;
        ePROCEDURE_TYPE = 17;
        pPackTarg->SetTargType(kReference);
        pPackTarg->SetTargReference(apActor);
    }
    SetIsCreated(true);
    pFleePoint.x = NiPoint3_ZERO.x;
    pFleePoint.y = NiPoint3_ZERO.y;
    // Q14: The component subscript preserves the order of the final point store.
    (&pFleePoint.z)[0] = NiPoint3_ZERO.z;
    fFleeTimer = -1.0f;
    bFleeSucceeded = bknowstarget = false;
    hTeleportDoor = hRefFleeTo = 0;
    busehorse = false;
    bCombatMode = true;
}
}   // namespace ns_FleePackage_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f54700  game/ai/custompackages/FleePackage.cpp:499
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FleePackage_UpdateAvoidedRefList {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f54700 (function name, parameter names and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESObjectREFR;
class HandleManager;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference, getPtr and the assignment from a pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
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

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer and its parameters); src: PDB 1.10.155 (class template); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ac90): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, base and the constructor from a handle)
template <class TManager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, the member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abDead) const;

    bool GetDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    unsigned char unknown030[0x90];
    OBJ_REFR data;  // c0
    unsigned char unknown0f0[0x20];
};


// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: QSize, begin, end, operator[], RemoveAt, Remove, Clear and
// the member template ConditionalRemove, private GetIndex)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        Remove(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMove = size - auiIndex - auiCount;
        uiMove = uiMove < auiCount ? uiMove : auiCount;
        MoveItems(this->QBuffer(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        RemoveFast(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            Clear(false);
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> iter = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (iter != end() && eResult == BSContainer::Continue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*iter, bshouldDelete);
            if (bshouldDelete)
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

private:
    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};

// src: PDB 1.10.155 (enumeration DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

class DetectionState;

// src: PDB 1.10.155 (base, RequestDetectionState with its parameters; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    DetectionState* RequestDetectionState(Actor* apActor, DETECTION_PRIORITY aePriority);

    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class, member and the conversion to float)
class AITimeStamp
{
public:
    operator float() const { return fTimeStamp; }

    float fTimeStamp;
};


// src: PDB 1.10.155 (base, the destructor, the constructor, members; the size, 0x58)
class DetectionState : public NiRefObject
{
public:
    DetectionState();

    virtual ~DetectionState();

    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
};

class TESObjectCELL;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 74 to 78, static members; the size, 0xc8, gaps named by their offset)
class TESPackage : public TESForm
{
protected:
    TESPackage();

public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageowner, bool bignoredistance, float afOtherRadius, bool bInfurniture);
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    virtual bool IsPackageOwner(Actor*);

    unsigned char unknown020[0xa8];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, members; the size, 0x100)
class FleePackage : public TESPackage
{
public:
    FleePackage(TESObjectREFR* apActor, TESObjectCELL* pcell, TESObjectREFR* apRef);

    virtual ~FleePackage();

    void UpdateAvoidedRefList(Actor& arActor);

    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;
    NiPoint3 pFleePoint;
    float fFleeTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;
    bool bEvaluatePoint;
    bool bCombatMode;
    bool bFleeSucceeded;
    bool bknowstarget;
    bool busehorse;
};

extern float fFleeIsSafeTimer_uValue_str;
extern float AITimer_fTimer;  // AITimer::fTimer (src: PDB 1.10.155)

// src: PC_PDB_2019 0x140f54700
void FleePackage::UpdateAvoidedRefList(Actor& arActor)
{
    const float fforgetTime = fFleeIsSafeTimer_uValue_str;
    AvoidRefsA.ConditionalRemove(
        [this, &arActor, &fforgetTime](const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& href, bool& abRemove) -> BSContainer::ForEachResult
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
            TESObjectREFR* pRef = spref.getPtr();
            if (!pRef || pRef->IsDead(false) || pRef->GetDeleted())
            {
                abRemove = true;
            }
            else
            {
                abRemove = false;
                if (bCombatMode)
                {
                    Actor* pTargetActor = pRef->cFormType == ACHR_ID ? static_cast<Actor*>(pRef) : 0;  // ACHR_ID
                    if (!pTargetActor)
                    {
                        abRemove = true;
                    }
                    else
                    {
                        DetectionState* pDetectionState = arActor.RequestDetectionState(pTargetActor, DETECTION_PRIORITY_NORMAL);
                        if (pDetectionState)
                            {
                                const AITimeStamp lastDetectedTimeStamp = pDetectionState->fLastDetectedTimeStamp;
                                abRemove = AITimer_fTimer - static_cast<float>(lastDetectedTimeStamp) > fforgetTime;
                            }
                    }
                }
            }
            return BSContainer::Continue;
        },
        false);
}
}   // namespace ns_FleePackage_UpdateAvoidedRefList
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f54900  game/ai/custompackages/FleePackage.cpp:531
namespace ns_FleePackage_ShouldShutDown {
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
struct ActorMethods {
  void *precedingMethods[0xfe];
  bool (*IsInCombat)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
extern Actor *TESObjectREFR_pPlayerRefr;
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
struct AvoidArray : BSTArrayHeapAllocator, BSTArrayBase {};
class FleePackage {
  char packageState[0xc8];
  AvoidArray AvoidRefsA;
  float pFleePoint[3];
  float fFleeTimer;
  RefHandle hTeleportDoor, hRefFleeTo;
  bool bEvaluatePoint, bCombatMode;

public:
  bool ShouldShutDown();
};

// src: PC_PDB_2019 0x140f54900
bool FleePackage::ShouldShutDown() {
  bool shutDown = AvoidRefsA.size == 0;
  if (AvoidRefsA.size == 1) {
    NiPointer<TESObjectREFR> spref;
    RefManager::GetSmartPointer(*static_cast<RefHandle *>(AvoidRefsA.data),
                                spref);
    if (bCombatMode) {
      if (spref.ptr) {
        Actor *actor =
            spref.ptr->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr) : 0;
        shutDown =
            actor == TESObjectREFR_pPlayerRefr &&
            !(*reinterpret_cast<ActorMethods **>(actor))->IsInCombat(actor);
      } else
        shutDown = true;
    } else {
      NiPointer<TESObjectREFR> spfleeTo;
      RefManager::GetSmartPointer(hRefFleeTo, spfleeTo);
      shutDown = spref.ptr == spfleeTo.ptr;
    }
  }
  return shutDown;
}
}   // namespace ns_FleePackage_ShouldShutDown

// @f4 0x140f54f10  game/ai/custompackages/FleePackage.cpp:442
struct Reference_FleePackage_EvaluateReferenceforTeleportDoor;
struct Link_TESObjectREFR_GetLock { void* vtable; Reference_FleePackage_EvaluateReferenceforTeleportDoor* destination; unsigned char flags; };
struct RefCount_FleePackage_EvaluateReferenceforTeleportDoor { virtual void slot0(); virtual void Destroy(); long count; void Release() { if(!(_InterlockedDecrement(&count)&0x3ff)) Destroy(); } };
struct Reference_FleePackage_EvaluateReferenceforTeleportDoor {
    char unknown00[16]; unsigned flags; char unknown14[12]; RefCount_FleePackage_EvaluateReferenceforTeleportDoor ref; char unknown30[176]; void* base;
    bool Disabled() const { return (flags>>5)&1; }
    bool Deleted() const { return (flags>>14)&1; }
    bool Persistent() const { return (flags>>11)&1; }
    void* TESObjectREFR_GetTeleport(); bool TESObjectREFR_GetInterior();
    float TESObjectREFR_GetDistanceSqFromReference(Reference_FleePackage_EvaluateReferenceforTeleportDoor*,int,int,bool);
    Link_TESObjectREFR_GetLock* TESObjectREFR_GetLock();
    bool TESObjectREFR_IsAnOwner(Reference_FleePackage_EvaluateReferenceforTeleportDoor*,bool,int);
    bool Actor_HasObjects(Reference_FleePackage_EvaluateReferenceforTeleportDoor*,int,int,int,int*);
    void* TESObjectREFR_GetLinkedDoorTeleportPosition();
};
struct Location_BSPathingLocation_dtor { char data[48]; ~Location_BSPathingLocation_dtor(); };
struct Query_Pathing_MakePathingLocation_Actor {
    void Pathing_MakePathingLocation_Actor(Location_BSPathingLocation_dtor*,Reference_FleePackage_EvaluateReferenceforTeleportDoor*);
    void Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(Location_BSPathingLocation_dtor*,void*,Reference_FleePackage_EvaluateReferenceforTeleportDoor*);
    bool BSPathing_CanCreatePath(Location_BSPathingLocation_dtor*,Location_BSPathingLocation_dtor*,int);
};
extern void* pJailMarker;
extern Reference_FleePackage_EvaluateReferenceforTeleportDoor* pcombatActor_FleePackage;
extern Reference_FleePackage_EvaluateReferenceforTeleportDoor* spstaticTeleportDoor_FleePackage;
extern Query_Pathing_MakePathingLocation_Actor* BSTSingletonSDMBase_pinstanceS_Pathing;
extern const float real_43000000, real_44480000;
bool FleePackage_EvaluateReferenceforTeleportDoor(Reference_FleePackage_EvaluateReferenceforTeleportDoor* reference, Reference_FleePackage_EvaluateReferenceforTeleportDoor* other) {
    if(!reference || reference->Disabled() || reference->Deleted() || reference->Persistent()) return false;
    int status=0;
    if(!other) return false;
    if(reference->base==pJailMarker) return false;
    if(!reference->TESObjectREFR_GetTeleport()) return false;
    float limit=pcombatActor_FleePackage && pcombatActor_FleePackage->TESObjectREFR_GetInterior()?real_43000000:real_44480000;
    float distance=reference->TESObjectREFR_GetDistanceSqFromReference(other,0,0,true);
    float playerDistance=reference->TESObjectREFR_GetDistanceSqFromReference(pcombatActor_FleePackage,0,0,true);
    if(playerDistance>limit*limit || playerDistance>distance) {
        Link_TESObjectREFR_GetLock* link=reference->TESObjectREFR_GetLock();
        if(link && (link->flags&1) && !reference->TESObjectREFR_IsAnOwner(other,true,0)) {
            Reference_FleePackage_EvaluateReferenceforTeleportDoor* destination=link->destination;
            if(!destination) return false;
            if(!other->Actor_HasObjects(destination,POTYPE_NONE,1,0,&status)) return false;
        }
        Location_BSPathingLocation_dtor target;
        BSTSingletonSDMBase_pinstanceS_Pathing->Pathing_MakePathingLocation_Actor(&target,other);
        Location_BSPathingLocation_dtor origin;
        Query_Pathing_MakePathingLocation_Actor* query=BSTSingletonSDMBase_pinstanceS_Pathing;
        void* process=reference->TESObjectREFR_GetLinkedDoorTeleportPosition();
        query->Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(&origin,process,reference);
        if(!BSTSingletonSDMBase_pinstanceS_Pathing->BSPathing_CanCreatePath(&target,&origin,0)) return false;
        Reference_FleePackage_EvaluateReferenceforTeleportDoor* previous=spstaticTeleportDoor_FleePackage;
        if(previous!=reference) {
            _InterlockedIncrement(&reference->ref.count);
            spstaticTeleportDoor_FleePackage=reference;
            if(previous) previous->ref.Release();
        }
        return true;
    }
    return false;
}

// @f4 0x140f55b40  game/ai/custompackages/FleePackage.cpp:358
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_FleePackage_lambda_9205c370_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x140f55b40 (function name, parameter names and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESObjectREFR;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference, getPtr and the assignment from a pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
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

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer and its parameters); src: PDB 1.10.155 (class template); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ac90): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, base and the constructor from a handle)
template <class TManager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, the member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abDead) const;

    bool GetPersistentFlag() const { return ((iFormFlags >> 11) & 1) != 0; }

    unsigned char unknown030[0x90];
    OBJ_REFR data;  // c0
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: QSize, SetSize and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    bool SetSize(unsigned int aiNewSize);
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class, the nested enumeration, the constructors and its parameters, members; the size, 0x24)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_SPHERE = 0,
        AVOID_NODE_CYLINDER = 1,
        AVOID_NODE_SPHERE_ACTOR = 2,
        AVOID_NODE_SPHERE_TARGET = 3,
        AVOID_NODE_SPHERE_THREAT = 4,
        AVOID_NODE_SPHERE_OBSTACLE = 5
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PDB 1.10.155 (class template BSTArrayRefCounted, from its instance over BSPathingAvoidNode; the size, 0x20)
template <class T, class TAllocator>
class BSTArrayRefCounted : public BSTArray<T, TAllocator>
{
public:
    unsigned char unknown018[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x20)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is FleePackage::CreateAvoidNodeArray.
// src: PDB 1.10.155 (the lambda inside FleePackage::CreateAvoidNodeArray: its constructor, its captures in their order and its call operator)
class lambda_9205c370d64fcd64ccb339ac30703676
{
public:
    lambda_9205c370d64fcd64ccb339ac30703676(BSPathingAvoidNodeArray*& apavoidNodeArray, float& afavoidNodeRadius);

    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& href,
                                          bool& abRemove) const;

    BSPathingAvoidNodeArray*& pavoidNodeArray;
    float& favoidNodeRadius;
};

// src: PDB 1.10.155 0x140f55b40 (the lambda's call operator)
BSContainer::ForEachResult lambda_9205c370d64fcd64ccb339ac30703676::operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& href,
                                                                              bool& abRemove) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
    if (!spref || spref->GetPersistentFlag() || spref->IsDead(false))
    {
        abRemove = true;
        return BSContainer::Continue;
    }

    const unsigned int uiIndex = pavoidNodeArray->QSize();  // Q14: index of the new element, kept for the bytes (the PDB lists no such local); re-reading the size after growing the array instead is 340 B against 336 B
    pavoidNodeArray->SetSize(uiIndex + 1);
    (*pavoidNodeArray)[uiIndex] = BSPathingAvoidNode(spref->data.Location, favoidNodeRadius,
                                                   favoidNodeRadius * favoidNodeRadius > 100.0f ? favoidNodeRadius * favoidNodeRadius : 100.0f,
                                                   BSPathingAvoidNode::AVOID_NODE_SPHERE);
    return BSContainer::Continue;
}
}   // namespace ns_FleePackage_lambda_9205c370_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
