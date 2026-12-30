// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "OBJ_REFR.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <float.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/NullPtr_.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/Zero_.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "BSFixedString.h"
#include "shared/CombatState.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "types/ActionInput.h"
#include "types/CombatBehaviorTreeNode.h"
#include "Actor.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/TESObjectWEAP.h"

// @f4 0x141107740  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:78
namespace ns_CombatBehaviorContextFindAttackLocation_Enter {
class HandleManager;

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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteSelf();
    }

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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const NiPoint3& GetPosition() const { return data.Location; }

    uint8_t unk30[0x90];  // the event sink and holder bases, not modelled here
    OBJ_REFR data;        // +0xc0
};
class Actor : public TESObjectREFR {};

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
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N]; // inline element storage
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    entry_type*  pTerminator; // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    typename Traits::entry_type* pTable;  // 20

};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned uiRegisteredEvents;
    unsigned uiModifiedCount;
};

enum COMBAT_STANCE : int;
// The AI clock the timers are stamped from (a static member of AITimer; not in the shared symbol map).
extern float AITimer_fTimer;


// src: PC_PDB_2019 AITimeStamp
class AITimeStamp
{
public:
    AITimeStamp() {}
    explicit AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) {}

    float GetElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

    float fTimeStamp;
};

// src: PC_PDB_2019 CombatBlackboardKey<T>
template <class T>
class CombatBlackboardKey
{
public:
    uint64_t unk00;
};

// src: PC_PDB_2019 CombatBlackboard
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};


// src: reasoned names (the flags this behavior reads); the rest of the layout is unknown
class CombatState
{
public:
    bool CheckTargetEngaged() const;

    uint8_t unk00[0x21];
    bool bTargetUnreachable;   // +0x21
    bool bAttackLocationFound; // +0x22
    bool bTargetReachable;     // +0x23
    uint8_t unk24[3];
    bool bTargetInMelee;       // +0x27
};

// src: PC_PDB_2019 CombatAimController (virtual slots after SaveGame are unnamed in the symbols)
class CombatAimController : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool CheckLocation(const NiPoint3& arLocation);  // +0x48

    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint8_t unk10[0x24];
    unsigned int uiFlags;  // +0x34
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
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
    CombatAimController* pActiveAimController;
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
    NiPointer<Actor> spCachedTarget;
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
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 CombatBehaviorContext<T>
template <class T>
class CombatBehaviorContext
{
public:
    void Fail();
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
class CombatBehaviorContextFindAttackLocation : public CombatBehaviorContext<CombatBehaviorContextFindAttackLocation>
{
public:
    void Enter();
};

// When the attack location was last checked.
extern const CombatBlackboardKey<AITimeStamp> FindAttackLocationFailedTimeStampKey;
// How long to wait between checks, and the distance within which an engaged target is close enough.
extern const float fCombatFindAttackLocationFailedDelayTime_uValue_str;
extern const float fCombatFindAttackLocationNearTargetDistance_uValue_str;

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB);
};

// src: PC_PDB_2019 0x141107740
void CombatBehaviorContextFindAttackLocation::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    CombatController* pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    CombatState* pState = pController->pCombatState;
    CombatAimController* pAimController = pController->pActiveAimController;
    if (!((!pState->bTargetUnreachable || pState->bTargetReachable)
        && pController->pCombatBlackboard->GetValue<AITimeStamp>(FindAttackLocationFailedTimeStampKey).GetElapsedTime() >= fCombatFindAttackLocationFailedDelayTime_uValue_str
        && pAimController && pAimController->QFlag(7))) {
        Fail();
        return;
    }
    if (pState->CheckTargetEngaged() && !pAimController->QFlag(5)) {
        if (pState->bTargetInMelee) {
            Fail();
            return;
        }
        const float fDistance = fCombatFindAttackLocationNearTargetDistance_uValue_str;
        if (CombatUtilities::CalculateDistanceSquared(spattacker, sptarget) > fDistance * fDistance) {
            Fail();
            return;
        }
    }
    if (!pState->bAttackLocationFound && pAimController->CheckLocation(spattacker->GetPosition())) {
        pController->pCombatBlackboard->Set<AITimeStamp>(FindAttackLocationFailedTimeStampKey, AITimeStamp(AITimer_fTimer));
        Fail();
    }
}
}   // namespace ns_CombatBehaviorContextFindAttackLocation_Enter

// @f4 0x141107a40  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:119
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindLateralAttackLocation_Enter {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  T *operator->() const { return m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char referenceState[0xd0 - 0x30];
  NiPoint3 Location;
  char otherState[0x128 - 0xdc];
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual void DoGetCurrentSpeed();
  virtual void DoGetRotationSpeed();
  virtual void DoGetMovementRotation();
  virtual void DoGetCurrentMaxSpeeds();
  virtual void DoGetMovementRadius();
  virtual void DoGetMovementWidth();
  virtual void DoGetMovementLength();
  virtual void DoGetMovementHeight();
  virtual void DoGetMovementPitch();
  virtual float DoGetLookingHeight() const;
};
class Actor : public TESObjectREFR, public IMovementState {
public:
  bool IsMovementAnimationDriven() const;
  bool IsPointInAimCone(const NiPoint3 &arPoint, float afFOV) const;
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) || (rEntry.uiState & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

extern float AITimer_fTimer;
class CombatController;
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kPriority0, kPriority1, kPriority2 };
  CombatAimController(CombatController *apCombatController, PRIORITY aePriority,
                      const NiPoint3 &arAimLocation);
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void CheckExactAim();
  virtual void GetTargetLocation();
  virtual void Update();
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  unsigned char IsFlagClear(unsigned int auiBit) const { return ~(unsigned char)(Flags >> auiBit) & 1; }
  void CheckUpdate() {
    if (AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime && IsFlagClear(1))
      Update();
  }
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned int hTarget;
  PRIORITY ePriority, eCurrentPriority;
  unsigned int uiOwnerID;
  unsigned int Flags;
  AITimer UpdateTimer;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char rangeState[0x1c];
  float fDetectionRange;
  float GetMaxRange() const { return Min(fMaxRange, fDetectionRange); }
};
class CombatController {
public:
  bool ChooseBestMovementDirection(const NiPoint3 &arDirection1, const NiPoint3 &arDirection2,
                                   float afDirectionWeight) const;
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x40];
  CombatAimController *pActiveAimController;
  char controllerState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
};

class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation();
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const float DEG_60_CombatBehaviorFindAttackLocation, CombatPath_SMALL_RADIUS;
extern SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax,
    fCombatFindLateralAttackLocationDistanceMin, fCombatFindAttackLocationCheckLOSInitialTime;

extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(TESObjectREFR const *, NiPoint3 const &);

extern float CombatPath_CalculateSpeed_DIRECTION(Actor *, int, int);
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T flags) : Flags(flags) {}
};
extern bool CombatController_CheckStraightPath(CombatController const *, NiPoint3 &, float, float, CombatFlagsT<int>);
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, NiPoint3 const &, float, CombatFlagsT<__int64>);
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline NiPoint3 operator*(float f, const NiPoint3 &a) { return NiPoint3(f * a.x, f * a.y, f * a.z); }
extern NiPoint3 *NiPoint3_UnitCross(const NiPoint3 *, NiPoint3 *, const NiPoint3 &);
class CombatBehaviorFindLateralAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatAimController> spAimController;
  AITimer CheckLOSTimer;
  void Enter();
};
// src: PC_PDB_2019 0x141107a40
void CombatBehaviorFindLateralAttackLocation::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));
  pController = CurrentController();
  if (pController->pActiveAimController) {
    const NiPoint3 &aim = pController->pActiveAimController->AimLocation;
    if (!spattacker.actor->IsMovementAnimationDriven() &&
        spattacker.actor->IsPointInAimCone(aim, DEG_60_CombatBehaviorFindAttackLocation)) {
      float range = pController->pCombatInventory->GetMaxRange();
      if (!(CombatUtilities_CalculateDistanceSquared_NiPoint3(spattacker.actor, aim) >= range * range)) {
        const NiPoint3 &start = spattacker.actor->Location;
        BSPathingLocation attackerPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spattacker.actor);
        NiPoint3 targetVec;
        targetVec.x = start.x - aim.x;
        targetVec.y = start.y - aim.y;
        targetVec.z = start.z - aim.z;
        NiPoint3 leftVector;
        NiPoint3_UnitCross(&targetVec, &leftVector, NiPoint3_UNIT_Z);
        static const float directionWeight = 0.5f;
        bool left = pController->ChooseBestMovementDirection(leftVector, -leftVector, directionWeight);
        const float distance = fCombatFindLateralAttackLocationDistanceMax.uValue.f;
        const CombatFlagsT<int> &flags = CombatFlagsT<int>(0x8000001b);
        for (int i = 0; i < 2; ++i) {

          NiPoint3 newLocation = start + distance * (left ? leftVector : -leftVector);
          float speed = CombatPath_CalculateSpeed_DIRECTION(spattacker.actor, 2, left ? 2 : 3);
          if (CombatController_CheckStraightPath(pController, newLocation, speed,
                            fCombatFindLateralAttackLocationDistanceMin.uValue.f, flags)) {
            spPath = CombatPathUtilities_CreateStraightPath(spattacker.actor, newLocation, CombatPath_SMALL_RADIUS, 2);
            spPath->Start();
            spAimController = new CombatAimController(
                CurrentController(), CombatAimController::kPriority2,
                NiPoint3(aim.x, aim.y, spattacker.actor->DoGetLookingHeight() + aim.z));
            spAimController->CheckUpdate();
            const float interval = fCombatFindAttackLocationCheckLOSInitialTime.uValue.f;
            CheckLOSTimer.fStartTime = AITimer_fTimer;
            CheckLOSTimer.fTargetTime = interval;
          }
          left = !left;
        }
      }
    }
  }
  if (!spPath.m_pObject) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorFindLateralAttackLocation_Enter
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141108c90  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:410
namespace ns_CombatBehaviorFindAttackLocation_Update {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};


class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	const NiPoint3& GetPosition() const { return data.location; }

	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class CombatInventory
{
public:
	uint8_t pad00[0x1b0];
	float fMaxRange1b0;
	uint8_t pad1b4[0x1dc - 0x1b4];
	float fRange1dc;
};

class CombatState
{
public:
	bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;
};

class CombatController
{
public:
	uint8_t pad00[0x48];
	CombatState* pState;
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;




extern float AITimer_fTimer;
extern const float fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str;

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

class AITimer
{
public:
	void Start(float afInterval) { fStart = AITimer_fTimer; fEnd = afInterval; }
	bool IsExpired() const { return AITimer_fTimer - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

class CombatPath
{
public:
	enum PATH_STATE
	{
		PATH_STATE_FAILED = 6
	};

	virtual ~CombatPath();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Update();

	void Stop();
	bool IsActive() const { return eState >= 1 && eState <= 4; }

	uint8_t pad08[0x14 - 0x8];
	PATH_STATE eState;
};

class CombatBehaviorContextFindAttackLocation
{
public:
	static bool CheckTargetVisible();
};

class CombatBehaviorFindAttackLocation
{
public:
	void Update();

	NiPointer<CombatPath> spPath;
	uint64_t spAimController_m_pObject;
	AITimer Timer;
};

// src: PC_PDB_2019 0x141108c90
void CombatBehaviorFindAttackLocation::Update()
{
	spPath->Update();
	if (spPath->eState == CombatPath::PATH_STATE_FAILED)
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
	else if (!spPath->IsActive())
	{
		CombatBehaviorController_pCurrentThread->Ascend();
	}
	else if (Timer.IsExpired())
	{
		CombatController* pController = CombatBehaviorController_pCurrentThread->pTree->pController;
		NiPoint3 targetLocation;
		if (pController->pState->GetTargetLastSuspectedLocation(targetLocation))
		{
			float fRange = Min(pController->pInventory->fMaxRange1b0, pController->pInventory->fRange1dc);
			Actor* pAttacker = ActorSmartPtr<Actor>(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
			if (!(CombatUtilities::CalculateDistanceSquared(pAttacker, targetLocation) >= fRange * fRange) && CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
				spPath->Stop();
		}
		Timer.Start(fCombatFindAttackLocationCheckLOSUpdateTime_uValue_str);
	}
}
}   // namespace ns_CombatBehaviorFindAttackLocation_Update

// @f4 0x14110a5c0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextFindAttackLocation {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? (stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = (buffer + size);
        size = newSize;
        *slot = value;
    }

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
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
// src: RTTI (class key)
class CombatBehaviorContextFindAttackLocation;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextFindAttackLocation...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(); }
};

// The context CombatBehaviorContextFindAttackLocation behaviors run in.  src: RTTI (name); layout src: reasoned (4 bytes)
class CombatBehaviorContextFindAttackLocation {
public:
    CombatBehaviorContextFindAttackLocation() { CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(); }

    // CombatStaticBlackboard<...FindAttackLocation...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextFindAttackLocation* CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation();

    // CombatBehaviorContextFindAttackLocation::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextFindAttackLocation_Enter();
    void Enter() { CombatBehaviorContextFindAttackLocation_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[4];
};

// Makes room for a CombatBehaviorContextFindAttackLocation and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextFindAttackLocation>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextFindAttackLocation) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextFindAttackLocation();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextFindAttackLocation

// @f4 0x14110aea0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation

// @f4 0x14110af90  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation_2(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFindAttackLocation_2

// @f4 0x14110bf80  bscore/BSTScatterTable.h:438
typedef uint32_t ScatterKey;
struct ScatterVal {
    uint64_t f00;
    uint16_t f08;
    uint8_t pad0a[6];
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t pad1c;
    uint32_t f20;
    uint16_t f24;
    uint8_t f26;
    uint8_t f27;
    __forceinline ScatterVal(const ScatterVal& o)
        : f00(o.f00), f08(o.f08), f10(o.f10), f14(o.f14), f18(o.f18),
          f20(o.f20), f24(o.f24), f26(o.f26), f27(o.f27) {}
    __forceinline ScatterVal& operator=(const ScatterVal& o) {
        f00 = o.f00; f08 = o.f08; f10 = o.f10; f14 = o.f14; f18 = o.f18;
        f20 = o.f20; f24 = o.f24; f26 = o.f26; f27 = o.f27;
        return *this;
    }
};
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_CombatNavmeshSearchNode(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_CombatNavmeshSearchNode(ScatterEntry* dst, ScatterEntry* next, const ScatterKey& key, const ScatterVal& val);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x14110bf80
    bool BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_CombatNavmeshSearchNode_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_CombatNavmeshSearchNode(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_CombatNavmeshSearchNode(spare, slot->next, key, val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_CombatNavmeshSearchNode(slot, sentinel, key, val);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

// @f4 0x14110d2c0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation {
class CombatNavmeshSearch;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void FUN_vf08();
    virtual void FUN_vf10();
    virtual void FUN_vf18();
    virtual void FUN_vf20();
    virtual void FUN_vf28();
    virtual void FUN_vf30();
    virtual void FUN_vf38();
    virtual bool FUN_vf40(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char pad008[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;  // 170
    char pad178[0x50];
    unsigned int eState;  // 1c8
    char pad1cc[4];
};

extern NiPoint3 NiPoint3_ZERO;
extern char BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode;

struct BSTScatterTableBase
{
    BSTScatterTableBase()
    {
        pSentinel = &BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode;
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTable = 0;
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pSentinel;
    void* pAllocator;
    void* pTable;
};

struct CombatPathingTargetData
{
    CombatPathingTargetData()
    {
        pUnk00 = 0;
        pUnk28 = 0;
    }

    void* pUnk00;
    char pad08[0x20];
    void* pUnk28;
    BSTSmartPointer<CombatPathingRequest> spUnk30;
    BSTSmartPointer<CombatPathingRequest> spUnk38;
};

class CombatPathingGoalPolicyFindAttackLocation
{
public:
    CombatPathingGoalPolicyFindAttackLocation()
        : pUnk40(0), pUnk48(0),
          kUnk50(NiPoint3_ZERO), kUnk5c(NiPoint3_ZERO)
    {
    }
    void Setup(CombatNavmeshSearch* apSearch);

    CombatPathingTargetData kTargetData;
    Actor* pUnk40;
    Actor* pUnk48;
    NiPoint3 kUnk50;
    NiPoint3 kUnk5c;
    unsigned int uiUnk68;
    BSTScatterTableBase kMap;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pUnk00(0), pUnk08(0), usUnk10(0), usUnk12(1), bUnk14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pUnk00;
    CombatPathingRequest* pUnk08;
    unsigned short usUnk10;
    unsigned short usUnk12;
    bool bUnk14;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearchT();
};

// src: PC_PDB_2019 0x14110d2c0
template <class GoalPolicy, class SearchPolicy>
CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest.pPtr->FUN_vf40(this))
    {
        eState = 2;
    }
    GoalPolicy::Setup(this);
    SearchPolicy::Setup(this);
}

template CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x14110da50  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_8 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};



template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric();
    char data[0xb8];
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};



template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14110da50
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFindAttackLocation_8

// @f4 0x141110d50  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class BSPathingRequest {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(BSPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    BSPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct BSPathingSolution {
    uint32_t uiRefCount;                 // 0x00  reference count
};

BSPathingSolution* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(BSPathingSolution* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(BSPathingSolution* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->uiRefCount));
    }
    ~RequestRef()
    {
        BSPathingSolution* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    BSPathingSolution* request;
};

// The object whose first field the request is made for.
struct Source {
    BSPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141110ec0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindAttackLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct BSPathingSolution {
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(BSPathingSolution* object);

inline void BSPathingSolution::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    BSPathingSolution* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindAttackLocation(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindAttackLocation()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141111e30  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextFindAttackLocation {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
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
// src: RTTI (class key)
class CombatBehaviorContextFindAttackLocation;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextFindAttackLocation...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextFindAttackLocation(); }
};

// The context CombatBehaviorContextFindAttackLocation behaviors run in.  src: RTTI (name); layout src: reasoned (4 bytes)
class CombatBehaviorContextFindAttackLocation {
public:
    CombatBehaviorContextFindAttackLocation() { CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation(); }

    // CombatStaticBlackboard<...FindAttackLocation...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextFindAttackLocation* CombatStaticBlackboard_ctor_CombatBehaviorContextFindAttackLocation();

    // CombatBehaviorContextFindAttackLocation::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextFindAttackLocation_Enter();
    void Enter() { CombatBehaviorContextFindAttackLocation_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t data[4];
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextFindAttackLocation) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextFindAttackLocation();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextFindAttackLocation

// @f4 0x141112230  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Exit {


// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindAttackLocation {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        NiPointer<NiRefObject> object08;
        uint8_t pad10[0x8];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAttackLocation>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFindAttackLocation::Context) + 3) & ~3u;
    CombatBehaviorFindAttackLocation::Context* context = reinterpret_cast<CombatBehaviorFindAttackLocation::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindAttackLocation_Exit

// @f4 0x1411122d0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindLateralAttackLocation {


// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindLateralAttackLocation {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        NiPointer<NiRefObject> object08;
        uint8_t pad10[0x8];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFindLateralAttackLocation::Context) + 3) & ~3u;
    CombatBehaviorFindLateralAttackLocation::Context* context = reinterpret_cast<CombatBehaviorFindLateralAttackLocation::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFindLateralAttackLocation

// @f4 0x141114830  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextFindAttackLocation {


template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};


class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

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
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
struct Obj {
    Obj* InitFields();
};
class CombatBehaviorContextFindAttackLocation : public CombatBehaviorContextBase {
public:
    __forceinline CombatBehaviorContextFindAttackLocation() {
        reinterpret_cast<Obj*>(this)->InitFields();
    }
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        reinterpret_cast<CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFindAttackLocation, CombatBehaviorContextBase> >*>(this)->LoadGame(apBuffer);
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

// src: PC_PDB_2019 0x141114830
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFindAttackLocation>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(1) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextFindAttackLocation();
    reinterpret_cast<CombatBehaviorContextFindAttackLocation*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextFindAttackLocation

// @f4 0x1411148f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindAllyAttackLocation {

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};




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

// A timer of the combat AI; a new timer has not started.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Finds a place to attack from near an ally.  src: PC_PDB_2019 CombatBehaviorFindAllyAttackLocation
class CombatBehaviorFindAllyAttackLocation : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        CheckLOSTimer.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatPath> spPath;
    AITimer CheckLOSTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1411148f0
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorFindAllyAttackLocation>();
    apThread->GetCurrentObject<CombatBehaviorFindAllyAttackLocation>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindAllyAttackLocation

// @f4 0x141114a00  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindHoldPositionAttackLocation {

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};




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

// A timer of the combat AI; a new timer has not started.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Finds a place to attack from while holding a position.  src: PC_PDB_2019 CombatBehaviorFindHoldPositionAttackLocation
class CombatBehaviorFindHoldPositionAttackLocation : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        CheckLOSTimer.LoadGame(apLoadGameBuffer);
    }

    NiPointer<CombatPath> spPath;
    AITimer CheckLOSTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x141114a00
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorFindHoldPositionAttackLocation>();
    apThread->GetCurrentObject<CombatBehaviorFindHoldPositionAttackLocation>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindHoldPositionAttackLocation

// @f4 0x141114b40  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindAttackLocation {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindAttackLocation(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141115bc0  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation {
class BSPathingRequest
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&uiRefCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
			DeletingDestructor(1);
	}

	long uiRefCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	template <class U>
	BSTSmartPointer(const BSTSmartPointer<U>& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	T* ptr;
};

class SavedObject : public BSPathingRequest
{
};

struct BGSSaveGameBuffer;

// Stream that writes pathing objects into a save.  src: RTTI (PathingStreamSaveGame)
class PathingStreamSaveGame
{
public:
	void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* a_buffer) throw();  // construct
	void PathingStreamSaveGame_dtor() throw();  // destruct

	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void DoWriteNumericID();
	virtual void Visit(const BSTSmartPointer<BSPathingRequest>& a_object);  // 60

	BGSSaveGameBuffer* buffer;  // 08
};

// Raw stack space the stream is constructed in: its constructor (0x140f3fe10) and destructor (0x140f3fe30) are not
// in the shared symbol map yet, so they are called by placeholder on this storage.
struct PathingStreamStorage
{
	uint64_t raw[2];
};

struct BGSSaveGameBuffer
{
	void CombatObjectT_Save_CombatObject(void* a_value);
};

struct CombatRange
{
	void CombatRange_SaveGame(BGSSaveGameBuffer* a_buffer);
};

struct CombatPathingSearchPolicyStandard
{
	void CombatPathingSearchPolicyStandard_SaveGame(BGSSaveGameBuffer* a_buffer);
};

// src: reasoned - saves the record: its object through a visitor, then its fields.
struct SavedRecord
{
	void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(BGSSaveGameBuffer* a_buffer);

	BSTSmartPointer<SavedObject> object;  // 00
	uint64_t                     unk08;   // 08
	uint64_t                     unk10;   // 10
	uint64_t                     unk18;   // 18
	uint64_t                     unk20;   // 20
	uint64_t                     unk28;   // 28
	void*                        value;   // 30
	CombatRange                   fieldA;  // 38
	uint8_t                      pad39[7];
	CombatRange                   fieldB;  // 40
	uint8_t                      pad41[0x5F];
	CombatPathingSearchPolicyStandard                   block;   // A0
};

void SavedRecord::CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation(BGSSaveGameBuffer* apSaveGameBuffer)
{
	{
		PathingStreamStorage storage;
		PathingStreamSaveGame* stream = reinterpret_cast<PathingStreamSaveGame*>(&storage);
		stream->PathingStreamSaveGame_ctor(apSaveGameBuffer);
		stream->Visit(object);
		stream->PathingStreamSaveGame_dtor();
	}
	apSaveGameBuffer->CombatObjectT_Save_CombatObject(value);
	fieldA.CombatRange_SaveGame(apSaveGameBuffer);
	fieldB.CombatRange_SaveGame(apSaveGameBuffer);
	block.CombatPathingSearchPolicyStandard_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindAttackLocation

// @f4 0x141116ce0  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation {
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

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


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141116ce0
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyFindAttackLocation
