// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatBlackboard.h"
#include "types/BGSWorldLocation.h"

// @f4 0x1409b50a0  game/ai/combat/CombatTacticalUtilities.cpp:134
namespace ns_CombatSuppressiveFireBehavior_StartedSuppression {
// src: PC_PDB_2019 0x1409b50a0 (the function name and its locals)
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)




// src: PDB 1.10.155 (class template, member, GetBit with its parameter; the size, 0x4)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return (Flags >> auiBit) & 1; }

    T Flags;    // 0x00
};

// src: PDB 1.10.155 (bases, member m_uFlags at 0x2d0; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x1c0];
    NiTFlags<unsigned int, Actor> m_uFlags;    // 0x2d0
    uint8_t unknown2d4[0x1bc];
};

// src: PDB 1.10.155 (the class template: the member, the constructors, the destructor, the assignment, the conversion, the dereference, Acquire and Release; the bodies as the game's own copies of the reference instance have them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }
    bool operator==(T* pObject) const { return m_pObject == pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, member; the size, 0x4)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, the comparison)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}

    bool operator!=(const BSPointerHandle& other) const
    {
        return this->iBits != other.iBits;
    }
};


// src: PDB 1.10.155 (the handle table entry the carried body reads)
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters; the size, 0x1)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int iBits = ahHandle.iBits;
        if (iBits)
        {
            unsigned int uiIndex = iBits & 0x1fffff;
            unsigned int uiAge = iBits & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.getPtr() != 0;
    }
};

// src: PDB 1.10.155 (class, StartDialogue with its parameters; the size, 0xc)
class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiType,
                       int aiTopic, bool abForce, float afDelay) const;
};

extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern float AITimer_fTimer;
extern const float fCombatSuppressiveFirePathingWaitTime_uValue_str;
extern const float fCombatSuppressiveFireOrderChance_uValue_str;
extern const float fCombatSuppressiveFireOrderChanceFallback_uValue_str;
extern const float real_bf800000;

namespace BSRandom
{
    float Float0To1();
}

// src: PDB 1.10.155 (class template, members, the constructor from a handle and the conversions)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    operator T*() const { return spObject; }
    T* operator->() const { return spObject; }
    T* getPtr() const { return spObject; }

    NiPointer<T> spObject;    // 0x00
    T* pObject;               // 0x08
};

// src: PDB 1.10.155 (class, members; the size, 0x8)
class AITimer
{
public:
    // 578 B with this helper, 576 B storing the two timer fields directly in either order
    void StartFor(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afDuration;
    }

private:
    float fStartTime;    // 0x00
    float fTargetTime;   // 0x04
};

// src: PDB 1.10.155 (base CombatSharedObject; the size, 0x10)
class CombatSharedObject
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class template, member, Check and Set with their parameters; the size, 0x4)
template <class T>
class CombatFlagsT
{
public:
    bool Check(int aiFlag) const { return (static_cast<unsigned int>(Flags) >> aiFlag) & 1; }
    void Set(int aiFlag, bool abSet) { if (abSet) Flags |= (1 << aiFlag); else Flags &= ~(1 << aiFlag); }

    T Flags;    // 0x00
};

// src: PDB 1.10.155 (enumeration: the values the code uses)
enum DIALOGUE_SUBTYPE
{
    DST_COMBAT_ORDER_FALLBACK = 0x25,
    DST_COMBAT_ORDER_ADVANCE = 0x26,
    DST_COMBAT_ORDER_FLANK = 0x27,
    DST_COMBAT_ORDER_TAKE_COVER = 0x28,
    DST_COMBAT_PROVIDE_SUPPORT = 0x2b,
    DST_COUNT = 0x7d
};

// src: PDB 1.10.155 (base CombatSharedObject, members, the nested enumeration TYPE, QFlag, SetFlag and StartedSuppression; the size, 0x38)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    void StartedSuppression();
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

private:
    enum TYPE
    {
        NONE = 0,
        ADVANCE = 1,
        FLANK = 2,
        FALLBACK = 3,
        TAKE_COVER = 4,
        TYPE_COUNT = 5
    };

    NiPoint3 ThreatLocation;                                        // 0x10
    BSPointerHandle<Actor> hSuppressor;                             // 0x1c
    BSPointerHandle<Actor> hRequester;                              // 0x20
    AITimer WaitTimer;                                              // 0x24
    TYPE eType;                                                     // 0x2c
    CombatFlagsT<int> Flags;                                        // 0x30
};

void CombatSuppressiveFireBehavior::StartedSuppression()
{
    WaitTimer.StartFor(fCombatSuppressiveFirePathingWaitTime_uValue_str);

    CombatHandlePtr<Actor> spsuppressor(hSuppressor);
    if (spsuppressor.getPtr())
    {
        if (hSuppressor != hRequester && !spsuppressor.getPtr()->m_uFlags.GetBit(14)
            && eType != NONE && !QFlag(4))
        {
            if (QFlag(3))
            {
                CombatHandlePtr<Actor> spRequester(hRequester);   // Q14: the resolved requester, kept for the bytes (the PDB lists no such local); 578 B with the named handles, 528 B with a temporary handle
                BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(spsuppressor.getPtr(), spRequester.getPtr(), 3, DST_COMBAT_PROVIDE_SUPPORT,
                                             false, real_bf800000);
            }
            else
            {
                if (!(BSRandom::Float0To1() > (eType == FALLBACK ? fCombatSuppressiveFireOrderChanceFallback_uValue_str : fCombatSuppressiveFireOrderChance_uValue_str)))
                {
                    const TYPE eSuppressionType = eType;   // Q14: the suppression type copy used to index the topic array, kept for the bytes (the PDB lists no such local); 578 B with it, 570 B without
                    const DIALOGUE_SUBTYPE edialogueTopicArray[5] = { DST_COUNT, DST_COMBAT_ORDER_ADVANCE, DST_COMBAT_ORDER_FLANK, DST_COMBAT_ORDER_FALLBACK, DST_COMBAT_ORDER_TAKE_COVER };
                    bool bStarted;   // Q14: the dialogue result kept across the requester release, kept for the bytes (the PDB lists no such local); 578 B with the named requester handles and this result local, 528 B with a temporary handle and the result passed straight to the flag setter
                    {
                        CombatHandlePtr<Actor> spRequester(hRequester);   // Q14: the resolved requester, kept for the bytes (the PDB lists no such local); 578 B with the named handles, 528 B with a temporary handle
                        bStarted = BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(spsuppressor.getPtr(), spRequester.getPtr(),
                                                                3, edialogueTopicArray[eSuppressionType],
                                                                false, real_bf800000);
                    }
                    SetFlag(1, bStarted);
                }
            }
            SetFlag(4, true);
        }
    }
}
}   // namespace ns_CombatSuppressiveFireBehavior_StartedSuppression

// @f4 0x1409b52f0  game/ai/combat/CombatTacticalUtilities.cpp:167
namespace ns_CombatSuppressiveFireBehavior_SaveGame {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), 0);
  }
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}
  NiPoint3 &operator=(const NiPoint3 &aPoint) {
    x = aPoint.x;
    y = aPoint.y;
    z = aPoint.z;
    return *this;
  }
};

class AITimer {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fStartTime;
  float fTargetTime;
};

template <class T> class CombatFlagsT {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  T iFlags;
};

class CombatSharedObject {
public:
  virtual ~CombatSharedObject();
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  unsigned int uiRefCount;
};

extern void CombatObjectT_SaveGame_CombatSharedObject(const void *self, BGSSaveGameBuffer *apSaveGameBuffer);

class CombatSuppressiveFireBehavior : public CombatSharedObject {
public:
  enum TYPE { TYPE_NONE };
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  NiPoint3 ThreatLocation;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSuppressor;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hRequester;
  AITimer WaitTimer;
  TYPE eType;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b52f0
void CombatSuppressiveFireBehavior::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  CombatObjectT_SaveGame_CombatSharedObject(this, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&ThreatLocation, sizeof(ThreatLocation));
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hSuppressor;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hRequester;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  apSaveGameBuffer->SaveDataEndian(&eType, sizeof(eType), sizeof(eType), 0);
  Flags.SaveGame(apSaveGameBuffer);
  WaitTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatSuppressiveFireBehavior_SaveGame

// @f4 0x1409b6530  game/ai/combat/CombatTacticalUtilities.cpp:538
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatTacticalUtilities_CheckPartnerMovement {
// src: PC_PDB_2019 0x1409b6530 (the function name and its locals)
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

#define BSTARRAYHEAP_SPECIAL_MEMBERS

class CombatBehaviorResource;
class CombatController;
class CombatBehaviorController;
class Actor;


// src: PDB 1.10.155 (the struct template, its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (class over the kit's allocator and base, operator[] and GetLast)
template <class TElement, class TArrayAllocator>
class BSTArray : protected TArrayAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(this->QBuffer())[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
    TElement& GetLast() { return (*this)[this->size - 1]; }
    const TElement& GetLast() const { return (*this)[this->size - 1]; }
};



// src: PDB 1.10.155 (base, member; the size, 0x58)
class CombatBehaviorResource : public NiRefObject
{
public:
    uint8_t unknown010[0x30];
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;    // 0x40
};

// src: PDB 1.10.155 (class, GetResource with its parameters; the size, 0x78)
class CombatBehaviorController
{
public:
    bool GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource);

    uint8_t unknown000[0x78];
};

// src: PDB 1.10.155 (class, members, CheckMovement with its parameters; the size, 0x190)
class CombatController
{
public:
    // CombatController::CheckMovement (src: PDB 1.10.155): the shared map has no name at this address.
    bool CheckMovement(const BGSWorldLocation& arWorldLoc, float afRadius) const;

    uint8_t unknown000[0x58];
    CombatBlackboard* pCombatBlackboard;            // 0x58
    CombatBehaviorController* pBehaviorController;  // 0x60
    uint8_t unknown068[0x128];
};


// src: PDB 1.10.155 (base, members, the methods used; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsMobile() const;
    unsigned char GetTraversalFlags() const;
    unsigned char GetMobilityCrippled() const;

    uint8_t unknown110[0x218];
    CombatController* pCombatController;    // 0x328
    uint8_t unknown330[0x160];
};

// src: PDB 1.10.155 (class; its size)
class CombatTacticalUtilities
{
public:
    static bool CheckPartnerMovement(Actor& arActor, Actor& arPartner);
};

extern unsigned int CombatBlackboardDisableMovementRequestFlag_uiFlag;
extern BSFixedString CombatMovementResource;

bool CombatTacticalUtilities::CheckPartnerMovement(Actor& arActor, Actor& arPartner)
{
    bool bResult = true;  // Q14: the running result, kept for the bytes (the PDB lists no such local); 279 B with it and without it (early returns), but without it the bytes differ from the first instruction
    NiPointer<CombatBehaviorResource> spmovementResource;
    if (arPartner.IsMobile())
    {
        if (arActor.GetTraversalFlags() == arPartner.GetTraversalFlags())
        {
            CombatController* pCombatController = arPartner.pCombatController;  // Q14: the partner's combat controller, kept for the bytes (the PDB lists no such local); 279 B with it, 276 B without
            if (pCombatController->CheckMovement(arActor.GetWorldLocation(), 0.0f))
            {
                if (!arPartner.GetMobilityCrippled())
                {
                    if ((arPartner.pCombatController->pCombatBlackboard->uiFlags & CombatBlackboardDisableMovementRequestFlag_uiFlag) > 0)
                        bResult = false;
                    else if (arPartner.pCombatController->pBehaviorController->GetResource(CombatMovementResource, spmovementResource))
                    {
                        if (spmovementResource->ThreadArray.size != 0)
                        {
                            if (spmovementResource->ThreadArray.GetLast().First >= 1)
                            {
                                if (spmovementResource->ThreadArray.GetLast().First > 2)
                                    bResult = false;
                            }
                            else
                                bResult = false;
                        }
                        else
                            bResult = false;
                    }
                }
                else
                    bResult = false;
            }
            else
                bResult = false;
        }
        else
            bResult = false;
    }
    else
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatTacticalUtilities_CheckPartnerMovement
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1409b7a60  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2 {
// CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatSuppressiveFireRequest_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatSuppressiveFireRequest_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2

// @f4 0x1409b7c40  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatSuppressiveFireRequest_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatSuppressiveFireRequest_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities

// @f4 0x1409b7e30  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2 {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatSuppressiveFireRequest_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatSuppressiveFireRequest_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2
