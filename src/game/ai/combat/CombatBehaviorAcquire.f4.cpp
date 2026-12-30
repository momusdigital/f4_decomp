// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSPathingLocation.h"
#include "AITimer.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorContextChild.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatRange.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/NodeData.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "ActorState.h"
#include "shared/CombatInventory.h"
#include "BSTArray_inst.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/CombatAcquireObject.h"
#include "types/CombatBehaviorContextAcquireObject.h"
#include "enums/BSContainer.h"

// @f4 0x1410cc580  game/ai/combat/CombatBehaviorAcquire.cpp:144
namespace ns_CombatAcquireObject_IsValid {

struct BSHandleRefObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long uiRefCount;

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESBoundObject;
struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t uiFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    BSHandleRefObject refObject;
    uint64_t unk30[22];
    TESBoundObject* pObjectReference;

    bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
};

struct RawRefPtr
{
    TESObjectREFR* object;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, RawRefPtr& result);
extern bool TESObjectREFR_HasInventoryItem(const TESObjectREFR* refr, const BGSObjectInstance& item);

struct NiPointerREFR
{
    TESObjectREFR* ptr;
    NiPointerREFR(TESObjectREFR* p) : ptr(p) {}
    ~NiPointerREFR()
    {
        if (ptr)
            ptr->refObject.DecRef();
    }
};

struct RefHandle
{
    uint32_t handle;

    TESObjectREFR* get() const
    {
        RawRefPtr tmp;
        tmp.object = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, tmp);
        return tmp.object;
    }
};

class CombatAcquireObject
{
public:
    bool IsValid() const;

    RefHandle hRef;
    uint32_t pad04;
    BGSObjectInstance Object;
    float fRadius;
    float Location[3];
    float fAngle;
};

// src: PC_PDB_2019 0x1410cc580
bool CombatAcquireObject::IsValid() const
{
    NiPointerREFR spref(hRef.get());
    if (spref.ptr &&
        !spref.ptr->IsDisabled() &&
        !spref.ptr->IsDeleted() &&
        (spref.ptr->pObjectReference == Object.pObject || TESObjectREFR_HasInventoryItem(spref.ptr, Object)))
    {
        return true;
    }
    return false;
}
}   // namespace ns_CombatAcquireObject_IsValid

// @f4 0x1410cc620  game/ai/combat/CombatBehaviorAcquire.cpp:152
namespace ns_CombatAcquireObject_SaveGame {
// src: PC_PDB_2019 0x1410cc620 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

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

// src: PDB 1.10.155 (base, the copy constructor it declares, with its parameter), as the game's own copy of it does
// (0x14000a060)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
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

// src: PDB 1.10.155 (members, the copy constructor and copy assignment it declares, with their parameter)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0, NiPoint3 0x140007c30; SaveSimpleData<float> 0x1400086d0,
// SaveSimpleData<NiPoint3> 0x140007870; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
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

// src: PDB 1.10.155 (the SaveGame overload for a buffer and an owner's handle; the size, 0x10)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer,
                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner) const;

private:
    uint64_t unknown000[0x2];
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x30)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// Saves the reference the handle names (none when the handle is stale), the object with that reference as its owner,
// then the radius, location and angle to acquire it from. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void CombatAcquireObject::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hRef, 0);
    Object.SaveGame(apSaveGameBuffer, hRef);
    apSaveGameBuffer->SaveData(&fRadius, sizeof(fRadius), 0);
    apSaveGameBuffer->SaveData(&Location, sizeof(Location), 0);
    apSaveGameBuffer->SaveData(&fAngle, sizeof(fAngle), 0);
}
}   // namespace ns_CombatAcquireObject_SaveGame

// @f4 0x1410ccd00  game/ai/combat/CombatBehaviorAcquire.cpp:241
namespace ns_CombatBehaviorContextAcquireObject_AcquireObject {
class Actor;
class TESObjectREFR;


template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class ExtraDataList;
extern short ExtraDataList_GetCount(const ExtraDataList *);
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool TestFlag(unsigned bit) const {
    return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0;
  }
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char cellData[0x18];
  ExtraDataList *spExtraList;
  bool ActivateRef(TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
  unsigned GetInventoryObjectCount(const TESBoundObject *) const;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// @f4-second-body 0x140023870
template <>
inline bool
BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
template <>
inline bool
BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor)
      : pDirect(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
};
extern float Actor_GetForwardLength(const Actor *);
extern SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult;
class BGSObjectInstance {
public:
  TESBoundObject *pObject;
  TBO_InstanceData *pInstanceData;
  bool operator==(const BGSObjectInstance &rhs) const {
    return pObject == rhs.pObject && pInstanceData == rhs.pInstanceData;
  }
};
class CombatAcquireObject {
public:
  ObjectRefHandle hRef;
  BGSObjectInstance Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
  void Clear();
};
class CombatPath;
class CombatBehaviorContextAcquireObject {
public:
  CombatAcquireObject Object, SecondaryObject;
  NiPointer<CombatPath> spPath;
  bool AcquireObject(const CombatAcquireObject &arObject);
};

// src: PC_PDB_2019 0x1410ccd00
bool CombatBehaviorContextAcquireObject::AcquireObject(
    const CombatAcquireObject &arObject) {
  bool acquired = false;
  RefSmartPointer spref(arObject.hRef);
  if (spref && !spref->TestFlag(11) && !spref->TestFlag(5)) {
    CombatController *controller = GetCombatController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                    ActorHandle(controller->hAttacker)));
    int count;
    if (spref->pObjectReference != arObject.Object.pObject)
      count = abs((int)spref->GetInventoryObjectCount(arObject.Object.pObject));
    else
      count = ExtraDataList_GetCount(spref->spExtraList);
    acquired = spref->ActivateRef(spattacker, arObject.Object.pObject, count,
                                  false, false, false);
    if (acquired && Object.Object == arObject.Object &&
        !(SecondaryObject.fRadius < 0.0f)) {
      RefSmartPointer spsecondaryRef(SecondaryObject.hRef);
      if (spsecondaryRef) {
        const float extraRadius = SecondaryObject.fRadius;
        const float scale = fCombatAcquireItemSecondaryReachMult.uValue.f;
        float distance = CombatUtilities::CalculateDistanceSquared(
            spattacker, spsecondaryRef);
        float reach = Actor_GetForwardLength(spattacker) * scale;
        float radius = spattacker->GetRadius() + extraRadius + reach;
        if (!(distance > radius * radius))
          acquired = AcquireObject(SecondaryObject);
      }
    }
  }
  if (arObject.Object == Object.Object)
    Object.Clear();
  else if (arObject.Object == SecondaryObject.Object)
    SecondaryObject.Clear();
  return acquired;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_AcquireObject

// @f4 0x1410cd0b0  game/ai/combat/CombatBehaviorAcquire.cpp:224
namespace ns_CombatBehaviorContextAcquireObject_CheckObject {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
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

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(static_cast<TESObjectREFR*>(entry.m_pObject));
        if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
            arSmartPointer->QHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spObject(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    operator T*() const { return spObject.m_pObject; }
    T* operator->() const { return spObject.m_pObject; }

    NiPointer<T> spObject;
};

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t pCombatGroup; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint64_t field70; uint64_t field78; uint64_t field80; uint64_t field88;
    uint64_t field90; uint64_t field98; uint64_t fielda0; uint64_t fielda8;
    uint64_t pActiveAimController; uint64_t fieldb8; uint64_t fieldc0; uint64_t fieldc8;
    uint64_t fieldd0; uint64_t fieldd8; uint64_t fielde0; uint64_t fielde8;
    uint64_t fieldf0; uint64_t fieldf8; uint64_t field100; uint64_t field108;
    uint64_t field110; uint64_t field118; uint64_t field120; uint64_t field128;
    uint64_t field130; uint64_t field138; uint64_t pPreviousNode; uint64_t field148;
    uint64_t field150; uint64_t field158; uint64_t field160; uint64_t field168;
    uint64_t field170;
    Actor* pAttacker;
    Actor* pTarget;
};

class CombatBehaviorController
{
public:
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60; uint64_t field68; uint64_t field70; uint64_t field78;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98;
    uint64_t fielda0; uint64_t fielda8; uint64_t pActiveAimController; uint64_t fieldb8;
    uint64_t fieldc0; uint64_t fieldc8; uint64_t fieldd0; uint64_t fieldd8;
    uint64_t fielde0; uint64_t fielde8; uint64_t fieldf0; uint64_t fieldf8;
    uint64_t field100; uint64_t field108; uint64_t field110; uint64_t field118;
    uint64_t field120; uint64_t field128; uint64_t field130; uint64_t field138;
    uint64_t pPreviousNode; uint64_t field148; uint64_t field150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck;

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};


class CombatAcquireObject
{
public:
    bool IsValid() const;
    BSPointerHandle<TESObjectREFR> GetRef() const { return hRef; }

    BSPointerHandle<TESObjectREFR> hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatPath;

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
protected:
    bool CheckObject(const CombatAcquireObject& arObject) const;

    CombatAcquireObject Object;
    CombatAcquireObject SecondaryObject;
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1410cd0b0
bool CombatBehaviorContextAcquireObject::CheckObject(const CombatAcquireObject& arObject) const
{
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(arObject.GetRef()));
    if (arObject.fRadius < 0.0f)
        return true;
    if (arObject.IsValid()) {
        float fDistance = fCombatAcquireObjectTargetDistanceCheck.uValue.f;
        Actor* pTarget = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget().GetPointer();
        if (CombatUtilities::CalculateDistanceSquared(spref, pTarget) > fDistance * fDistance)
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_CheckObject

// @f4 0x1410cd210  game/ai/combat/CombatBehaviorAcquire.cpp:427
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindObject_Enter {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
extern SettingT<GameSettingCollection> fCombatAcquireItemReachMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectAvoidTargetRadius;
extern SettingT<GameSettingCollection> fCombatAcquireObjectScoreCostMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectSearchDistanceBuffer;
extern SettingT<GameSettingCollection> fCombatAcquireObjectSearchRadiusBuffer;
extern const float real_7f7fffff;

// GetRadius takes the actor as its only argument.
extern float Actor_GetRadius(const Actor* self);
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer<Actor> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// GetSmartPointer reads a handle and writes the owning actor pointer through its second argument.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut.Set(static_cast<Actor*>(entry.object));
        if (!(entry.state & 0x4000000) ||
            (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
            spSmartPointerOut.Set(0);
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle() { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char combatState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatPathingRequest;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void GetPathRequest();
  virtual CombatPathingRequest *GetPathingRequest();
  void AddAvoidNode(const class BSPathingAvoidNode &);
};
class CombatPathingRequest {
public:
  char pathingData[0x83];
  unsigned char flags;
};
class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &center, float radius)
      : Point1(center), fRadius(radius), fCost(real_7f7fffff), eType(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
template <class First, class Second> struct BSTTuple {
  First first;
  Second second;
  BSTTuple(const First &a, const Second &b) : first(a), second(b) {}
};
// Array insertion copies the handle by value before the buffer can grow.
struct ObjectRefHandle : ReferenceHandle {
    ObjectRefHandle() { iBits = 0; }
    ObjectRefHandle(const ObjectRefHandle& handle) { iBits = handle.iBits; }
};
typedef BSTTuple<ObjectRefHandle, float> ObjectDistance;
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(unsigned reserve) {
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(functor),
                   reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  template <class A, class B>
  void ConstructItems(unsigned index, unsigned count, A first, B second) {
    T *next = static_cast<T *>(data) + index;
    for (unsigned i = 0; i < count; ++i, ++next)
      new (next) T(first, second);
  }
  template <class A, class B> unsigned Add(A first, B second) {
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index =
        AddUninitialized(reinterpret_cast<const IAllocatorFunctor &>(functor),
                         capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      ConstructItems(index, 1, first, second);
    return index;
  }
  void Add(const T &value) {
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
struct CombatAcquireObject {
  ObjectRefHandle hRef;
  struct BGSObjectInstance {
    void *pObject, *spInstanceData;
  } Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
};
class CombatBehaviorFindObject {
public:
  class SearchData {
  public:
    CombatController *pCombatController;
    Actor *pAttacker;
    float fAttackerRadius, fAttackerSpeed;
    char worldLocations[48];
    float fCurrentOffensiveScore, fCurrentDefensiveScore;
    struct {
      float fMinRange, fMaxRange;
    } AcquireRange;
    bool bTargetUnreachable;
    SearchData(CombatController *);
  };
  class ObjectData {
  public:
    CombatAcquireObject Object, SecondaryObject;
    float fScore;
  };
  BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArray;
  CombatPath *spPath;
  void Enter();

protected:
  void FindWeapons(const SearchData &);
  void FindFurniture(const SearchData &);
};
extern float Actor_GetForwardLength(const Actor *);
// QuickSort receives the object array by reference.
template<class T, class A> void QuickSort(BSTArray<T, A>& arArray);
struct CombatPathFlag {
  long long flags;
  CombatPathFlag(long long n) : flags(n) {}
};
template <class Storage> struct CombatFlagsT {
  Storage flags;
  template <class Flags> CombatFlagsT(const Flags &f) : flags(f.flags) {}
};
typedef CombatFlagsT<long long> CombatFlags;
// CreatePath reads pairs with a four-byte handle copy followed by a float.
extern CombatPath *CombatPathUtilities_CreatePath_BSPointerHandle(Actor *, const BSScrapArray<ObjectDistance> &,
                                 BSScrapArray<float> &, CombatFlags);
extern void CombatPath_SetSearchRadius(CombatPath *, float);
extern void CombatPath_SetSearchDistance(CombatPath *, float);
static inline CombatController *GetController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// src: PC_PDB_2019 0x1410cd210
void CombatBehaviorFindObject::Enter() {
  SearchData searchData(GetController());
  FindWeapons(searchData);
  FindFurniture(searchData);
  if (ObjectArray.size) {
    CombatController *controller = GetController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                    ActorHandle(controller->hAttacker)));
    float attackerRadius = Actor_GetRadius(spattacker.actor);
    float forwardLength = Actor_GetForwardLength(spattacker.actor);
    QuickSort<ObjectData, BSTArrayHeapAllocator>(ObjectArray);
    BSScrapArray<ObjectDistance> objectArray(ObjectArray.size);
    BSScrapArray<float> costArray(ObjectArray.size);
    float previous = static_cast<ObjectData*>(ObjectArray.data)[0].fScore;
    float cost = 0.0f;
    for (unsigned i = 0; i < ObjectArray.size; ++i) {
      ObjectData &entry = static_cast<ObjectData*>(ObjectArray.data)[i];
      cost += (1.0f - entry.fScore / previous) *
              fCombatAcquireObjectScoreCostMult.uValue.f;
      previous = entry.fScore;
      float radius = entry.Object.fRadius;
      float reach = fCombatAcquireItemReachMult.Float() * forwardLength;
      objectArray.Add(entry.Object.hRef, (radius + attackerRadius) + reach);
      costArray.Add(cost);
    }
    controller = GetController();
    ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                  ActorHandle(controller->hTarget)));
    CombatPath *path = CombatPathUtilities_CreatePath_BSPointerHandle(spattacker.actor, objectArray, costArray,
                                     CombatPathFlag(0x100005));
    CombatPath *old = spPath;
    if (old != path) {
      if (path)
        path->IncRefCount();
      spPath = path;
      if (old)
        old->DecRefCount();
    }
    CombatPathingRequest *request = spPath->GetPathingRequest();
    request->flags &= ~1;
    request->flags |= 2;
    {
      float maxRange = searchData.AcquireRange.fMaxRange;
      maxRange += fCombatAcquireObjectSearchRadiusBuffer.uValue.f;
      CombatPath_SetSearchRadius(spPath, maxRange);
    }
    {
      float maxRange = searchData.AcquireRange.fMaxRange;
      maxRange += fCombatAcquireObjectSearchDistanceBuffer.uValue.f;
      CombatPath_SetSearchDistance(spPath, maxRange);
    }
    float margin = fCombatAcquireObjectAvoidTargetRadius.uValue.f;
    spPath->AddAvoidNode(BSPathingAvoidNode(
        sptarget.actor->data.Location, Actor_GetRadius(sptarget.actor) + margin));
    spPath->Queue();
  } else {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorFindObject_Enter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1410cd780  game/ai/combat/CombatBehaviorAcquire.cpp:477
namespace ns_CombatBehaviorFindObject_Update {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

// Value names reasoned: the furniture and terminal form types.
enum ENUM_FORM_ID
{
    FORM_TYPE_FURNITURE = 0x2A,
    FORM_TYPE_TERMINAL = 0x37
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A

    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool ReserveFurniture(TESObjectREFR* apFurniture);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? kData.cLocalBuffer : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        template <class T>
        T* QObject() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
        }

        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSLoadGameBuffer;
class NiPoint3;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual void UnknownVirtual48();  // placeholder: not used here
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here

    unsigned int uiUnknown10;  // not used here
    unsigned int eResult;      // +0x14 name is a guess
    unsigned int eState;       // +0x18 name is a guess
};

class CombatPathUtilities
{
public:
    static unsigned int GetGoalIndex(const CombatPath* apPath);
};

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;            // +0x00
    TBO_InstanceData* spInstanceData;  // +0x08 BSTSmartPointer<TBO_InstanceData>
};

// Only the layout is known; the member names are guesses.
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR> hObject;  // +0x00 the reference to pick up
    BGSObjectInstance Object;                // +0x08
    float fUnknown18;                        // +0x18 added to the path radius, meaning unknown
    float fUnknown1C;                        // meaning unknown
    float fUnknown20;                        // meaning unknown
    float fUnknown24;                        // meaning unknown
    float fUnknown28;                        // meaning unknown
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorContextAcquireObject
{
public:
    CombatAcquireObject Object;           // +0x00 names are guesses
    CombatAcquireObject SecondaryObject;  // +0x30
    NiPointer<CombatPath> spPath;         // +0x60
};

class CombatBehaviorFindObject : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    class ObjectData
    {
    public:
        CombatAcquireObject Object;           // names are guesses
        CombatAcquireObject SecondaryObject;
        float fScore;
    };

    void Update();

    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArray;  // +0x00
    NiPointer<CombatPath> spPath;                             // +0x18
};

// src: PC_PDB_2019 0x1410cd780
void CombatBehaviorFindObject::Update()
{
    spPath->Update();
    if (spPath->eState != 1 && spPath->eState != 7)
        return;

    unsigned int eResult = spPath->eResult;
    bool bKeepWaiting = eResult == 1 || eResult == 3 || eResult == 7 || eResult == 9;
    if (bKeepWaiting)
        return;

    if (eResult == 6)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    const ObjectData& Data = static_cast<ObjectData*>(ObjectArray.data)[CombatPathUtilities::GetGoalIndex(spPath)];
    CombatBehaviorContextAcquireObject* pContext = CombatBehaviorController_pCurrentThread->ContextPtr.QObject<CombatBehaviorContextAcquireObject>();
    pContext->Object = Data.Object;
    pContext->SecondaryObject = Data.SecondaryObject;

    TESForm* pForm = pContext->Object.Object.pObject;
    if (pForm)
    {
        switch (pForm->GetFormType())
        {
        case FORM_TYPE_FURNITURE:
        case FORM_TYPE_TERMINAL:
        {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
            NiPointer<TESObjectREFR> spfurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(Data.Object.hObject), spfurniture);
            if (spfurniture && spattacker.pPointer->ReserveFurniture(spfurniture))
            {
                CombatBehaviorController_pCurrentThread->Ascend();
            }
            else
            {
                CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
                pThread->SetFailed(true);
                pThread->Ascend();
            }
            return;
        }
        }
    }

    pContext->spPath = spPath;
    CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace ns_CombatBehaviorFindObject_Update

// @f4 0x1410cdce0  game/ai/combat/CombatBehaviorAcquire.cpp:524
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindObject_FindWeapons {
#define BSTARRAY_SPECIAL_MEMBERS

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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
private:
    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;


struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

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
    TESObjectCELL* pParentCell;          // +B8
    OBJ_REFR data;                       // +C0
    LOADED_REF_DATA* pLoadedData;        // +F0
    BGSInventoryList* pInventoryList;    // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;           // +108
    unsigned char eModelState;           // +10A
    bool bPredestroyed;                  // +10B
};



template <class T, class Owner>
struct NiTFlags { T flags; };  // field name inferred
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    NiTFlags<unsigned int, Actor> m_uFlags;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class TESObjectWEAP;
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};
class CombatController;
class CombatBehaviorFindObject {
protected:
    class SearchData {
    public:
        CombatController* pCombatController;
        Actor* pAttacker;
        float fAttackerRadius, fAttackerSpeed;
        BGSWorldLocation AttackerWorldLocation, TargetWorldLocation;
        float fCurrentOffensiveScore, fCurrentDefensiveScore;
        CombatRange AcquireRange;
    };
    void FindWeapons(const SearchData& arSearchData);
    void EvaluateWeapon(TESObjectREFR*, const BGSObjectInstanceT<TESObjectWEAP>&, float, const SearchData&);
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
    void Deallocate();
};

template<class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    ~BSTArray() {
        T* item = static_cast<T*>(data);
        if (item) {
            const unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

enum ENUM_FORM_ID { kWeapon = 0x2b };
class FindObjectIterator {
public:
    FindObjectIterator(ENUM_FORM_ID, TESObjectREFR*, const NiPoint3&, float);
    // Iterator field names inferred from construction and gathering.
    struct ObjectData {
        BSPointerHandle<TESObjectREFR> handle;
        BGSObjectInstance instance;
        float distance;
    };
    ENUM_FORM_ID formType;
    TESBoundObject* object;
    BSPointerHandle<TESObjectREFR> sourceHandle;
    BSPointerHandle<TESObjectREFR> currentHandle;
    float distance;
    BSTArray<ObjectData, BSScrapArrayAllocator> results;
    NiPoint3 center;
    float radius;
};
class BGSLoadedReferenceCollection {
public:
    void GatherObjects(FindObjectIterator&, unsigned int);
};
extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 0x1410cdce0
void CombatBehaviorFindObject::FindWeapons(const SearchData& arSearchData)
{
    FindObjectIterator weaponIterator(kWeapon, arSearchData.pAttacker,
        arSearchData.AttackerWorldLocation.Point, arSearchData.AcquireRange.fMaxRange);
    const bool includeAdditional = !(arSearchData.pAttacker->m_uFlags.flags & (1u << 26));
    pLoadedReferenceCollection->GatherObjects(weaponIterator, 3u | (includeAdditional << 3));
    for (unsigned int i = 0; i < weaponIterator.results.size; ++i) {
        NiPointer<TESObjectREFR> spweaponRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(weaponIterator.results[i].handle, spweaponRef);
        if (spweaponRef) {
            const FindObjectIterator::ObjectData& entry = weaponIterator.results[i];
            EvaluateWeapon(spweaponRef,
                static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(entry.instance),
                entry.distance, arSearchData);
        }
    }
}
}   // namespace ns_CombatBehaviorFindObject_FindWeapons
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1410cde50  game/ai/combat/CombatBehaviorAcquire.cpp:550
namespace ns_CombatBehaviorFindObject_FindFurniture {
class BGSKeyword;
class TBO_InstanceData;
class TESRace;

class CombatBehaviorFindObject {
public:
    class SearchData {
    public:
        class CombatController* pCombatController;
        Actor* pAttacker;
    };
    void FindFurniture(const SearchData& arSearchData);
};

struct CombatTargetObservation { unsigned char beforeLastSeen[0x48]; AITimeStamp lastSeen; };
struct CombatObservationState { unsigned char beforeObservation[0x48]; CombatTargetObservation* observation; };
struct CombatThreadController { unsigned char beforeState[0x68]; CombatObservationState* state; };
struct CombatThreadContext { unsigned char beforeController[0x158]; CombatThreadController* controller; };

struct FurnitureHandleTable { unsigned char fields[0x28]; };
struct FurnitureSearchCollection {
    BSReadWriteLock lock;
    unsigned char beforeTable[8];
    FurnitureHandleTable table;
};
struct FurnitureRegistry {
    unsigned char beforeCollection[0x188];
    FurnitureSearchCollection collection;
};

struct FurnitureSearch {
    const CombatBehaviorFindObject::SearchData& searchData;
    const bool& findPowerArmor;
    CombatBehaviorFindObject* behavior;
    const bool& targetSeenRecently;
};
struct VisitReferenceHandle {
    const FurnitureSearch& search;
};
struct KeywordMethods {
    void* preceding[1];
    bool (*HasKeyword)(const IKeywordFormBase*,const BGSKeyword*,const TBO_InstanceData*);
};
struct FurnitureReadGuard {
    BSReadWriteLock* lock;
    explicit FurnitureReadGuard(BSReadWriteLock& value);
    ~FurnitureReadGuard();
};

extern __declspec(thread) CombatThreadContext* CombatBehaviorController_pCurrentThread;
extern const float fCombatAcquireObjectTargetSeenRecentlyTime_uValue_str;
extern float AITimer_fTimer;
extern BGSKeyword* KeywordCannotUsePowerArmor_DO_pForm;
extern FurnitureRegistry* pLoadedReferenceCollection;
TESRace* ExtraDataList_GetPowerArmorRace(const ExtraDataList*);
TBO_InstanceData* ExtraDataList_GetInstanceData(const ExtraDataList*);
void BSReadWriteLock_LockForRead(BSReadWriteLock*);
void BSReadWriteLock_UnlockRead(BSReadWriteLock*);
void BSTScatterTableBase_ForEachImpl_lambda_e7075648(const FurnitureHandleTable&, const VisitReferenceHandle&);

inline FurnitureReadGuard::FurnitureReadGuard(BSReadWriteLock& value) : lock(&value)
{
    BSReadWriteLock_LockForRead(lock);
}
inline FurnitureReadGuard::~FurnitureReadGuard()
{
    if (lock) BSReadWriteLock_UnlockRead(lock);
}

static inline float TimeSince(AITimeStamp time) { return AITimer_fTimer-time.fTimeStamp; }

static inline const ExtraDataList& GetExtraList(const Actor& actor) { return *actor.spExtraList.pPtr; }

// src: PC_PDB_2019 0x1410cde50
void CombatBehaviorFindObject::FindFurniture(const SearchData& arSearchData)
{
    if (!ExtraDataList_GetPowerArmorRace(&GetExtraList(*arSearchData.pAttacker))) {
        const AITimeStamp lastSeen = CombatBehaviorController_pCurrentThread->controller->state->observation->lastSeen;
        const bool btargetSeenRecently = fCombatAcquireObjectTargetSeenRecentlyTime_uValue_str > TimeSince(lastSeen);
        const TBO_InstanceData* instanceData = ExtraDataList_GetInstanceData(&GetExtraList(*arSearchData.pAttacker));
        const IKeywordFormBase& keywords = *reinterpret_cast<const IKeywordFormBase*>(
            reinterpret_cast<const char*>(arSearchData.pAttacker) + 0x50);
        const bool bfindPowerArmor = !(*reinterpret_cast<const KeywordMethods* const*>(&keywords))->HasKeyword(
            &keywords,KeywordCannotUsePowerArmor_DO_pForm,instanceData);
        const FurnitureSearch search = {arSearchData, bfindPowerArmor, this, btargetSeenRecently};
        FurnitureSearchCollection& collection = pLoadedReferenceCollection->collection;
        FurnitureReadGuard guard(collection.lock);
        const VisitReferenceHandle visit = {search};
        BSTScatterTableBase_ForEachImpl_lambda_e7075648(collection.table, visit);
    }
}
}   // namespace ns_CombatBehaviorFindObject_FindFurniture

// @f4 0x1410cf710  game/ai/combat/CombatBehaviorAcquire.cpp:913
namespace ns_CombatBehaviorAcquireItem_Enter {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class BSPathingGoal
{
public:
    float fPointToFaceX;         // +0x00 NiPoint3 PointToFace
    float fPointToFaceY;         // +0x04
    float fPointToFaceZ;         // +0x08
    float fAngle;                // +0x0C
    BSPathingLocation Location;  // +0x10
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    unsigned int uiRefCount;  // +0x08 BSIntrusiveRefCounted
    uint64_t uiUnknown10;     // Start, not used here
    uint64_t uiUnknown18;     // Start, not used here
    uint64_t uiUnknown20;     // Start, not used here
    uint64_t uiUnknown28;     // Start, not used here
    uint64_t uiUnknown30;     // Start, not used here
    uint64_t uiUnknown38;     // Start, not used here
    uint64_t uiUnknown40;     // Start, not used here
    BSPathingGoal Goal;       // +0x48
};

class CombatPathingRequest : public BSPathingRequest
{
};

class NiPoint3;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here
    // Returns the pathing request of the path (name is a guess; the derived paths return their request's pointer).
    virtual CombatPathingRequest* GetPathingRequest() = 0;
};

class CombatPathUtilities
{
public:
    // parameter names are guesses
    static CombatPath* CreatePath(Actor* apActor, TESObjectREFR* apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
};

float Actor_GetForwardLength(Actor* apActor);  // Actor::GetForwardLength

extern SettingT<GameSettingCollection> fCombatAcquireItemReachMult;

class TBO_InstanceData;


// Only the layout is known; the member names are guesses.
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR> hObject;  // +0x00 the reference to pick up
    BGSObjectInstance Object;                // +0x08
    float fUnknown18;                        // +0x18 added to the path radius, meaning unknown
    float fUnknown1C;                        // meaning unknown
    float fUnknown20;                        // meaning unknown
    float fUnknown24;                        // meaning unknown
    float fUnknown28;                        // meaning unknown
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorContextAcquireObject
{
};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;  // +0x00
    CombatAcquireObject Item;      // +0x08
    AITimer PickupTimer;           // +0x38
    AITimer WaitTimer;             // +0x40
};

// src: PC_PDB_2019 0x1410cf710
void CombatBehaviorAcquireItem::Enter()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(Item.hObject), spref);
    if (spref)
    {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        float fItem = Item.fUnknown18;
        float fMult = fCombatAcquireItemReachMult.uValue.f;
        float fRadius = spattacker.pPointer->GetRadius() + fItem + Actor_GetForwardLength(spattacker.pPointer) * fMult;
        spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, spref, fRadius, 0x100005);
        CombatPathingRequest* pRequest = spPath->GetPathingRequest();
        pRequest->Goal.Location.uiClientData &= ~1;
        pRequest->Goal.Location.uiClientData |= 2;
        spPath->Start();
    }
    else
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorAcquireItem_Enter

// @f4 0x1410d1ed0  game/ai/combat/CombatBehaviorAcquire.cpp:339
namespace ns_CombatBehaviorFindObject_SearchData_ctor {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BGSWorldLocation;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatState;
class CombatController {
public:
  char controllerState[0x40];
  class CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorRef Attacker() {
    return ActorRef(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  }
  ActorRef Target() {
    return ActorRef(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  }
};

extern const float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct NiPoint3 {
  float x, y, z;
  NiPoint3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BGSWorldLocation {
public:
  NiPoint3 position;
  TESForm* world;
  BGSWorldLocation() : world(0) {}
};
class CombatRange {
public:
  float min, max;
  CombatRange() : min(0), max(0) {}
};
extern float Actor_GetRadius(Actor const *self);
extern float CombatPath_CalculateSpeed_Actor(class Actor *apActor, int aeSpeed);
extern void CombatAIFormulas_CalcAcquireObjectRanges(class Actor *apActor, class Actor *apTarget,
                          class CombatRange &arAcquireRange);
extern float CombatInventory_GetMaximumScore(CombatInventory const *self, int aeCategory);
extern float Actor_GetArmorRating(Actor const *self);
extern float CombatState_GetUnreachableTargetDistance(CombatState const *self, class Actor *apTarget);
class CombatBehaviorFindObject {
public:
  struct SearchData {
    CombatController *pCombatController;
    Actor *pAttacker;
    float fAttackerRadius, fAttackerSpeed;
    BGSWorldLocation AttackerWorldLocation, TargetWorldLocation;
    float fCurrentOffensiveScore, fCurrentDefensiveScore;
    CombatRange AcquireRange;
    bool bTargetUnreachable;
    SearchData(CombatController *);
  };
};
// src: PC_PDB_2019 0x1410d1ed0
CombatBehaviorFindObject::SearchData::SearchData(
    CombatController *apCombatController)
    : pCombatController(apCombatController),
      pAttacker(apCombatController->Attacker().actor) {
  ActorRef sptarget = apCombatController->Target();
  fAttackerRadius = Actor_GetRadius(pAttacker);
  fAttackerSpeed = CombatPath_CalculateSpeed_Actor(pAttacker, 5);
  AttackerWorldLocation = pAttacker->GetWorldLocation();
  TargetWorldLocation = sptarget.actor->GetWorldLocation();
  CombatAIFormulas_CalcAcquireObjectRanges(pAttacker, sptarget.actor, AcquireRange);
  fCurrentOffensiveScore =
      CombatInventory_GetMaximumScore(apCombatController->pCombatInventory, 0);
  fCurrentDefensiveScore = Actor_GetArmorRating(pAttacker);
  bTargetUnreachable = CombatState_GetUnreachableTargetDistance(apCombatController->pCombatState, 0) > 0;
}
}   // namespace ns_CombatBehaviorFindObject_SearchData_ctor

// @f4 0x1410d28f0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_CombatBehaviorAcquire_lambda_e7075648_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, TESObjectREFR*& aspOut);
int CombatBehaviorAcquire_lambda_0a74d5cb_operator_call(void* apOwner, TESObjectREFR* apRef);

int CombatBehaviorAcquire_lambda_e7075648_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return CombatBehaviorAcquire_lambda_0a74d5cb_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_e7075648_operator_call

// @f4 0x1410d2cd0  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_NiPointer_CombatPath_NiPointer_CombatPath {
struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    ObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPathRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

class CombatPath : public CombatPathRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& aPtr)
    {
        T* pObject = aPtr.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* m_pObject;
};

class CombatBehaviorContextAcquireObject
{
public:
    NiPointer<CombatPath> GetPath();
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

// src: PC_PDB_2019 0x1410d2cd0
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>::operator NiPointer<CombatPath>() const;
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_NiPointer_CombatPath_NiPointer_CombatPath

// @f4 0x1410d2d60  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_CombatAcquireObject_CombatAcquireObject {

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;  // +00
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;  // +00
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

// Only the layout is known; the member names and the grouping of the floats are guesses.
class CombatAcquireObject
{
public:
    uint32_t uiUnknown00;        // meaning unknown
    BGSObjectInstance kObject;   // +08
    float fUnknown18;            // meaning unknown
    float fUnknown1C;            // meaning unknown
    NiPoint3 kUnknown20;         // meaning unknown
};


// Capacity at +0, its top bit set while the elements use the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        const T* pData = (this->uiCapacity & 0x80000000) ? (const T*)this->kData.cLocalBuffer : (const T*)this->kData.pHeapBuffer;
        return pData[auiIndex];
    }
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};



class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
        }

        CombatBehaviorThread* pThread;  // name inferred
        uint32_t uiStackPosition;        // name inferred
    };

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;

    template <class T>
    T* GetCurrentContext() const
    {
        ObjectPtr kPtr = ContextPtr;
        return kPtr.Get<T>();
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the behavior thread that runs on this thread

template <class Context, class Func>
class CombatBehaviorMemberFunc;

template <class Context, class R>
class CombatBehaviorMemberFunc<Context, const R& (Context::*)() const>
{
public:
    typedef const R& (Context::*Func)() const;

    R operator()() const
    {
        return (CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>()->*pFunc)();
    }

    Func pFunc;  // +00
};

template <class Expr>
class CombatBehaviorExpression
{
public:
    template <class T>
    operator T() const
    {
        return T(kExpr());
    }

    Expr kExpr;  // +00
};

class CombatBehaviorContextAcquireObject
{
};

// src: PC_PDB_2019 0x1410d2d60
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const> >::operator CombatAcquireObject() const;
}   // namespace ns_CombatBehaviorExpression_operator_cast_CombatAcquireObject_CombatAcquireObject

// @f4 0x1410d3250  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_AIProcess {
// CombatBehaviorTree_AddConditionalSequenceNode_AIProcess: creates a node with CombatBehaviorTree_CreateConditionalNode_AIProcess, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_operator_assign_2(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
Node* CombatBehaviorTree_CreateConditionalNode_AIProcess(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_AIProcess(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_AIProcess(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_AIProcess

// @f4 0x1410d33d0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAcquireObject;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAcquireObject;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject

// @f4 0x1410d3520  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture_CombatAcquireObject {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }
};

class CombatAcquireObject {
public:
    uint32_t uiHandle;
    BGSObjectInstance Object;
    float fData0;
    float fData1;
    float fData2;
    float fData3;
    float fData4;

    CombatAcquireObject(const CombatAcquireObject& arOther)
        : uiHandle(arOther.uiHandle)
        , Object(arOther.Object)
        , fData0(arOther.fData0)
        , fData1(arOther.fData1)
        , fData2(arOther.fData2)
        , fData3(arOther.fData3)
        , fData4(arOther.fData4) {}
};

class CombatBehaviorContextAcquireObject;

template <class TClass, class TFunc>
class CombatBehaviorMemberFunc {};

template <class TExpr>
class CombatBehaviorExpression {
public:
    template <class TRet>
    operator TRet() const;
};

class CombatBehaviorAcquireFurniture {
    CombatBehaviorAcquireFurniture(CombatBehaviorAcquireFurniture&);

public:
    uint64_t pUnknown0;
    uint64_t pUnknown8;
    CombatAcquireObject TargetObject;

    CombatBehaviorAcquireFurniture(const CombatAcquireObject& arTarget)
        : pUnknown0(0), pUnknown8(0), TargetObject(arTarget) {}
};

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        CombatBehaviorStack* pStack;
        unsigned int uiOffset;

        ObjectPtr(CombatBehaviorStack* apStack, unsigned int auiOffset)
            : pStack(apStack), uiOffset(auiOffset) {}
    };

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;

    void CheckBuffer(unsigned int auiNewSize);

    template <class T, class TData1>
    ObjectPtr Allocate(const TData1& arData1);
};

// src: PC_PDB_2019 0x1410d3520
template <class T, class TData1>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1) {
    unsigned int uiNewSize = uiSize + sizeof(T);
    CheckBuffer(uiNewSize);
    unsigned int uiOffset = uiSize;
    uiSize = uiNewSize;
    ObjectPtr ptr(this, uiOffset);
    new (pBuffer + uiOffset) T(arData1);
    return ptr;
}

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<
    CombatBehaviorAcquireFurniture,
    CombatBehaviorExpression<
        CombatBehaviorMemberFunc<
            CombatBehaviorContextAcquireObject,
            CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const
        >
    >
>(
    const CombatBehaviorExpression<
        CombatBehaviorMemberFunc<
            CombatBehaviorContextAcquireObject,
            CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const
        >
    >& arData1
);
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture_CombatAcquireObject

// @f4 0x1410d3660  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem_CombatAcquireObject {
// src: PC_PDB_2019 0x1410d3660
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem,
//     CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
//         CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const> > >
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

class TESForm;
class CombatBehaviorContextAcquireObject;

// src: PC_PDB_2019 BSIntrusiveRefCounted  (bssystem/bstsmartpointer.h)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef()
    {
        return static_cast<unsigned int>(
            _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    // src: PC_PDB_2019 0x140003ed0 (BSIntrusiveRefCounted::DecRef returns the new count)
    unsigned int DecRef()
    {
        return static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)));
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 TBO_InstanceData  (shared/tesforms/objects/tesobject.h)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount  (bssystem/bstsmartpointer.h)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr);

    static void Release(T* apPtr)
    {
        if (apPtr != 0 && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 BSTSmartPointer  (bssystem/bstsmartpointer.h)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) { }

    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr != 0)
            RefManager<T>::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

// src: PC_PDB_2019 BGSObjectInstance  (shared/tesforms/objects/bgsobjectinstance.h)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7bf0
    BGSObjectInstance(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BSUntypedPointerHandle  (bsmain/bspointerhandle.h)
template <unsigned int AGE_SHIFT, unsigned int AGE_WIDTH>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};


class TESObjectREFR;

// src: PC_PDB_2019 CombatAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    float fStartTime;
    float fTargetTime;
};


// src: PC_PDB_2019 NiPointer  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
};

// game/ai/combat/combatbehaviorexpression.h
template <class TMemberFunc>
struct CombatBehaviorMemberFuncValue;

template <class TContext, class TValue>
struct CombatBehaviorMemberFuncValue<TValue (TContext::*)(void) const>
{
    typedef TValue ValueType;
};

template <class TContext, class TMemberFunc>
class CombatBehaviorMemberFunc
{
public:
    typedef typename CombatBehaviorMemberFuncValue<TMemberFunc>::ValueType ValueType;

    TMemberFunc pFunc;
};

template <class TExpression>
class CombatBehaviorExpression
{
public:
    typedef typename TExpression::ValueType ValueType;

    template <class T> operator T() const;

    TExpression kExpression;
};


template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// The acquire-item record a behavior stack holds: the path to the object, the
// object the actor picks up and the two timers that pace the pickup.
// src: PC_PDB_2019 CombatBehaviorAcquireItem  (game/ai/combat/combatbehavioracquire.h)
class CombatBehaviorAcquireItem :
    public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject& arItem) : Item(arItem) { }

    void Enter();

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;

private:
    CombatBehaviorAcquireItem(CombatBehaviorAcquireItem&);
    CombatBehaviorAcquireItem& operator=(CombatBehaviorAcquireItem&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TData1>
    ObjectPtr Allocate(const TData1& arData1);

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T, class TData1>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1)
{
    const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
    CheckBuffer(uiNewSize);

    ObjectPtr kPtr(this, uiSize);
    uiSize = uiNewSize;

    new (pBuffer + kPtr.uiPosition) T(arData1);

    return kPtr;
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
    CombatAcquireObject const& (CombatBehaviorContextAcquireObject::*)(void) const> >
    CombatAcquireItemExpression;

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem, CombatAcquireItemExpression>(
    const CombatAcquireItemExpression& arData1);
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem_CombatAcquireObject

// @f4 0x1410d37e0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextAcquireObject {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextAcquireObject;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...AcquireObject...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(); }
};

// The context acquire-object behaviors run in.  src: RTTI (name); layout src: reasoned (0x68 bytes)
class CombatBehaviorContextAcquireObject {
public:
    CombatBehaviorContextAcquireObject() { CombatBehaviorContextAcquireObject_ctor(); }

    // CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextAcquireObject* CombatBehaviorContextAcquireObject_ctor();

    uint8_t data[0x68];
};

// Makes room for a CombatBehaviorContextAcquireObject and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextAcquireObject>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextAcquireObject) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextAcquireObject();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextAcquireObject

// @f4 0x1410d3910  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFollowPath_CombatBehaviorContextAcquireObject {
// src: PC_PDB_2019 0x1410d3910
// CombatBehaviorStack::Allocate<CombatBehaviorFollowPath,
//     CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
//         NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > >
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }



// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
};


// game/ai/combat/combatbehaviorexpression.h
template <class TMemberFunc>
struct CombatBehaviorMemberFuncValue;

template <class TContext, class TValue>
struct CombatBehaviorMemberFuncValue<TValue (TContext::*)(void)>
{
    typedef TValue ValueType;
};

template <class TContext, class TMemberFunc>
class CombatBehaviorMemberFunc
{
public:
    typedef typename CombatBehaviorMemberFuncValue<TMemberFunc>::ValueType ValueType;

    TMemberFunc pFunc;
};

template <class TExpression>
class CombatBehaviorExpression
{
public:
    typedef typename TExpression::ValueType ValueType;

    template <class T> operator T() const;

    TExpression kExpression;
};

class CombatBehaviorFollowPath : public CombatBehaviorAction
{
public:
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& arPath);

    void Enter();

    NiPointer<CombatPath> spPath;

private:
    CombatBehaviorFollowPath(CombatBehaviorFollowPath&);
    CombatBehaviorFollowPath& operator=(CombatBehaviorFollowPath&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TData1>
    ObjectPtr Allocate(const TData1& arData1);

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T, class TData1>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1)
{
    const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
    CheckBuffer(uiNewSize);

    ObjectPtr kPtr(this, uiSize);
    uiSize = uiNewSize;

    new (pBuffer + kPtr.uiPosition) T(arData1);

    return kPtr;
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
    NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > AcquirePathExpression;

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<CombatBehaviorFollowPath, AcquirePathExpression>(
    const AcquirePathExpression& arData1);
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFollowPath_CombatBehaviorContextAcquireObject

// @f4 0x1410d3ce0  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_BSPointerHandleSmartPointer_CombatHandlePtrProxy {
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

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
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
// src: PC_PDB_2019 0x140023870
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
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

template <class T>
class CombatHandlePtr;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    operator T*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pObject;
}

// Combat helpers.  src: PC_PDB_2019 CombatUtilities
class CombatUtilities {
public:
    // A squared distance to compare with ranges.  src: PC_PDB_2019 CombatUtilities::CheckDistanceProxy (layout)
    class CheckDistanceProxy {
    public:
        CheckDistanceProxy(float afDistanceSquared) : fDistanceSquared(afDistanceSquared), fOffsetDistance(0.0f) {}

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410b6a90 (CombatUtilities::CalculateDistanceSquared)
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);

    template <class T1, class T2>
    static CheckDistanceProxy CheckDistance(const T1& arArg1, const T2& arArg2);
};

// The squared distance between the two objects.
// src: PC_PDB_2019 0x1410d3ce0
template <class T1, class T2>
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance(const T1& arArg1, const T2& arArg2)
{
    return CheckDistanceProxy(CalculateDistanceSquared(arArg1, arArg2));
}

template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >, CombatHandlePtrProxy<Actor> >(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arArg1, const CombatHandlePtrProxy<Actor>& arArg2);
}   // namespace ns_CombatUtilities_CheckDistance_BSPointerHandleSmartPointer_CombatHandlePtrProxy

// @f4 0x1410d3e90  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_CombatBehaviorFindObject {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }
};
class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        void CombatBehaviorFindObject_ObjectData_ctor(const CombatAcquireObject&, const CombatAcquireObject&, float);
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

typedef CombatBehaviorFindObject::ObjectData ObjectData;
template<> template<>
// src: PC_PDB_2019 0x1410d3e90
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructItems<CombatAcquireObject, CombatAcquireObject, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatAcquireObject aP0, CombatAcquireObject aP1, float aP2)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            next->CombatBehaviorFindObject_ObjectData_ctor(aP0, aP1, aP2);
    }
}
}   // namespace ns_BSTArray_ConstructItems_CombatBehaviorFindObject

// @f4 0x1410d4980  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e7075648 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; CombatBehaviorAcquire_lambda_0a74d5cb_operator_call is its operator().
class ReferenceVisitor;
BSContainer::ForEachResult CombatBehaviorAcquire_lambda_0a74d5cb_operator_call(const ReferenceVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_e7075648f8ec183cbb128c26d9bdeaf0>.
struct VisitReferenceHandle
{
    const ReferenceVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? CombatBehaviorAcquire_lambda_0a74d5cb_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x1410d4980
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e7075648

// @f4 0x1410d4a70  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8f0b60fd {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3305ca87(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_3305ca87(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8f0b60fd

// @f4 0x1410d4b00  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_ActorUtils_ArmorRatingVisitor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_ActorUtils(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_0fdc3fe5(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_ActorUtils(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_0fdc3fe5(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_ActorUtils_ArmorRatingVisitor

// @f4 0x1410d74c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatAcquireSearchDebugData {
class BGSObjectInstance;
extern void BGSObjectInstance_ctor_TESForm(BGSObjectInstance*, TESForm*, TBO_InstanceData*);

class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
public:
    CombatAcquireObject() : hRef(0), Object(), fRadius(-1.0f),
                            Location(NiPoint3_ZERO), fAngle(-FLT_MAX) {}
};

enum ACQUIRE_RESULT : int;
class CombatAcquireSearchDebugData {
public:
    struct ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
        ACQUIRE_RESULT eResult;
        ObjectData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef CombatAcquireSearchDebugData::ObjectData ObjectData;
template<>
// src: PC_PDB_2019 0x1410d74c0
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatAcquireSearchDebugData

// @f4 0x1410d75b0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatBehaviorFindObject {
class BGSObjectInstance;
extern void BGSObjectInstance_ctor_TESForm(BGSObjectInstance*, TESForm*, TBO_InstanceData*);

class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    BGSObjectInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
public:
    CombatAcquireObject() : hRef(0), Object(), fRadius(-1.0f),
                            Location(NiPoint3_ZERO), fAngle(-FLT_MAX) {}
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        ObjectData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef CombatBehaviorFindObject::ObjectData ObjectData;
template<>
// src: PC_PDB_2019 0x1410d75b0
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatBehaviorFindObject

// @f4 0x1410d79b0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextAcquireObject {
struct CombatBehaviorThread
{
    char* Stack_pBuffer;         // 0x00
    uint32_t Stack_uiBufferSize;       // 0x08
    uint32_t Stack_uiSize;      // 0x0c
};

struct Info
{
    char pad[0x18];
    uint32_t size;
};

struct Handle
{
    CombatBehaviorThread* buffer;
    uint32_t offset;
};

struct PlacementTag;
inline void* operator new(size_t, PlacementTag* p) { return p; }
inline void operator delete(void*, PlacementTag*) {}

struct Node_CombatBehaviorContextAcquireObject_ctor
{
    Node_CombatBehaviorContextAcquireObject_ctor();
};

struct Owner
{
    virtual void v0();
    virtual void v1();
    virtual void CombatBehaviorTreeCreateContextNode_Enter(CombatBehaviorThread* buf);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(Owner* self) throw();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buf, uint32_t newSize) throw();
void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAcquireObject(Owner* self, CombatBehaviorThread* buf, Handle handle) throw();

void Owner::CombatBehaviorTreeCreateContextNode_Enter(CombatBehaviorThread* apThread)
{
    uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(this)->size + 3) & 0xfffffffc) + 0x68;
    uint32_t total = (size & 0xfffffffc) + apThread->Stack_uiSize;
    CombatBehaviorStack_CheckBuffer(apThread, total);
    Handle pcontextPtr;
    pcontextPtr.buffer = apThread;
    pcontextPtr.offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = total;
    new ((PlacementTag*)(apThread->Stack_pBuffer + pcontextPtr.offset)) Node_CombatBehaviorContextAcquireObject_ctor();
    CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAcquireObject(this, apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextAcquireObject

// @f4 0x1410d7a90  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFollowPath {
// src: PC_PDB_2019 0x1410d7a90
// CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath,
//     CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
//         NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > >::Enter
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }



// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
};

class CombatBehaviorContextAcquireObject;
class CombatBehaviorThread;

// game/ai/combat/combatbehaviorexpression.h
template <class TMemberFunc>
struct CombatBehaviorMemberFuncValue;

template <class TContext, class TValue>
struct CombatBehaviorMemberFuncValue<TValue (TContext::*)(void)>
{
    typedef TValue ValueType;
};

template <class TContext, class TMemberFunc>
class CombatBehaviorMemberFunc
{
public:
    typedef typename CombatBehaviorMemberFuncValue<TMemberFunc>::ValueType ValueType;

    TMemberFunc pFunc;
};

template <class TExpression>
class CombatBehaviorExpression
{
public:
    typedef typename TExpression::ValueType ValueType;

    template <class T> operator T() const;

    TExpression kExpression;
};

class CombatBehaviorFollowPath : public CombatBehaviorAction
{
public:
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& arPath);

    void Enter();

    NiPointer<CombatPath> spPath;

private:
    CombatBehaviorFollowPath(CombatBehaviorFollowPath&);
    CombatBehaviorFollowPath& operator=(CombatBehaviorFollowPath&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TArg1>
    __forceinline
    ObjectPtr Allocate(const TArg1& arArg1)
    {
        const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
        CheckBuffer(uiNewSize);

        ObjectPtr kPtr(this, uiSize);
        uiSize = uiNewSize;

        new (pBuffer + kPtr.uiPosition) T(arArg1);

        return kPtr;
    }

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

// game/ai/combat/combatbehaviortree.h
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Validate() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    unsigned char unk08[0x20];
};

template <class TObject>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    TObject* GetObject(CombatBehaviorThread* apThread) const
    {
        return reinterpret_cast<TObject*>(apThread->Stack.pBuffer + apThread->uiStackPosition);
    }
};

template <class TObject, class TArg1>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeNodeObjectBase<TObject>
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    TArg1 kArg1;
};

template <class TObject, class TArg1>
void CombatBehaviorTreeNodeObject1<TObject, TArg1>::Enter(CombatBehaviorThread* apThread) const
{
    apThread->Stack.Allocate<TObject>(kArg1);

    this->GetObject(apThread)->Enter();
}

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,
    NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)(void)> > AcquirePathExpression;

template void CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath,
    AcquirePathExpression>::Enter(CombatBehaviorThread* apThread) const;
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFollowPath

// @f4 0x1410d8860  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextAcquireObject {



template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};


class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public NiRefObject {};
class CombatSharedObject : public NiRefObject {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
class CombatBehaviorContextAcquireObject : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> > {
public:
    CombatAcquireObject kObj0;
    CombatAcquireObject kObj1;
    CombatSmartPtr<CombatObject> spObj;
    CombatBehaviorContextAcquireObject();
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        kObj0.LoadGame(apBuffer);
        kObj1.LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    }
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1410d8860
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x65) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextAcquireObject();
    reinterpret_cast<CombatBehaviorContextAcquireObject*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d8960  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public NiRefObject {
};

// A reference handle.  src: PC_PDB_2019 BSPointerHandle
class Unknown_Handle {
public:
    uint32_t uiHandle;
};



// An object an actor is trying to reach and use.  src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_Handle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// Walks to a piece of furniture and uses it.  src: PC_PDB_2019 CombatBehaviorAcquireFurniture
class CombatBehaviorAcquireFurniture {
public:
    CombatBehaviorAcquireFurniture();

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        Furniture.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1410d8960
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorAcquireFurniture>();
    apThread->GetCurrentObject<CombatBehaviorAcquireFurniture>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_LoadGame

// @f4 0x1410d89f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};


// A reference handle.  src: PC_PDB_2019 BSPointerHandle
class Unknown_Handle {
public:
    uint32_t uiHandle;
};



// An object an actor is trying to reach and use.  src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_Handle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PC_PDB_2019 (CombatBehaviorContextAcquireObject)

// The action base of a behavior with a context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// A behavior that picks up an item.  src: PC_PDB_2019 CombatBehaviorAcquireItem
class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject> {
public:
    CombatBehaviorAcquireItem();

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        Item.LoadGame(apLoadGameBuffer);
        WaitTimer.LoadGame(apLoadGameBuffer);
        PickupTimer.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1410d89f0
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorAcquireItem>();
    apThread->GetCurrentObject<CombatBehaviorAcquireItem>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_LoadGame

// @f4 0x1410d9180  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_CombatAcquireSearchDebugData {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_CombatAcquireSearchDebugData(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_DestructItems_CombatAcquireSearchDebugData(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    volatile long refCount;
};
struct BSSmartPtr {
    TBO_InstanceData* ptr;
    BSSmartPtr() : ptr(0) {}
    ~BSSmartPtr() {
        TBO_InstanceData* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem {
    uint8_t unk00[0x10];
    BSSmartPtr ptr10;
    uint8_t unk18[0x28];
    BSSmartPtr ptr40;
    uint8_t unk48[0x20];
};

class BSTArraySetSize : public HeapAlloc, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x1410d9180
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            Elem* p = static_cast<Elem*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_CombatAcquireSearchDebugData(this, size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_CombatAcquireSearchDebugData(this, aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_CombatAcquireSearchDebugData(this, size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_CombatAcquireSearchDebugData

// @f4 0x1410d92a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_CombatBehaviorFindObject {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_CombatBehaviorFindObject(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_DestructItems_CombatBehaviorFindObject(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    volatile long refCount;
};
struct BSSmartPtr {
    TBO_InstanceData* ptr;
    BSSmartPtr() : ptr(0) {}
    ~BSSmartPtr() {
        TBO_InstanceData* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem {
    uint8_t unk00[0x10];
    BSSmartPtr ptr10;
    uint8_t unk18[0x28];
    BSSmartPtr ptr40;
    uint8_t unk48[0x20];
};

class BSTArraySetSize : public HeapAlloc, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x1410d92a0
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            Elem* p = static_cast<Elem*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_CombatBehaviorFindObject(this, size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_CombatBehaviorFindObject(this, aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_CombatBehaviorFindObject(this, size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_CombatBehaviorFindObject
