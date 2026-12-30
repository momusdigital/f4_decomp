// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include "AITimeStamp.h"
#include "NiPoint2.h"
#include <intrin.h>
#include <float.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "OBJ_REFR.h"
#include "ActorState.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorFunc.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/NodeData.h"
#include "NiPointer.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatBehaviorIdle.h"
#include "shared/OpNot.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BehaviorFrame.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatBehaviorContextRangedMovement.h"
#include "types/CombatBehaviorMovementIdle.h"
#include "types/CombatBehaviorChangeResourcePriority.h"
#include "types/CombatBehaviorSequence.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"
#include "enums/COMBAT_STANCE.h"

// @f4 0x14118b1d0  game/ai/combat/CombatBehaviorRangedMovement.cpp:169
namespace ns_CombatBehaviorContextRangedMovement_Enter {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};



class CombatController;

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    CombatBehaviorThread* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimer {
public:
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }

    float fStartTime;
    float fDuration;
};

class CombatObject : public NiRefObject {
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
};

class CombatAimController : public CombatObject {
public:
    enum PRIORITY {
        PRIORITY_0,
        PRIORITY_1,
        PRIORITY_2
    };

    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool CheckAim(float afTime);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void Update();

    bool QFlag1Clear() const { return ((uiFlags >> 1) & 1) == 0; }

    void Start() {
        if (Timer.IsExpired() && QFlag1Clear()) {
            Update();
        }
    }

    CombatController* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    uint32_t uiUnknown30;
    uint32_t uiFlags;    // +0x34
    AITimer Timer;       // +0x38
};

class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController(CombatController* apController, CombatAimController::PRIORITY aePriority, float afValue,
                                   bool abFlag);

    void* pUnknown40;
};

class CombatBehaviorContextRangedMovement : public CombatBehaviorContext<CombatBehaviorContextRangedMovement> {
public:
    void Enter();

    NiPointer<CombatTrackTargetAimController> spAimController;    // +0x00
};

// src: PC_PDB_2019 0x14118b1d0
void CombatBehaviorContextRangedMovement::Enter()
{
    spAimController = new CombatTrackTargetAimController(CombatBehaviorController::GetCurrentCombatController(),
                                                         CombatAimController::PRIORITY_2, FLT_MAX, true);
    spAimController->Start();
}
}   // namespace ns_CombatBehaviorContextRangedMovement_Enter

// @f4 0x14118c030  game/ai/combat/CombatBehaviorRangedMovement.cpp:356
namespace ns_CombatBehaviorCrouch_Enter {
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
    uint8_t unkF0[0x20];
};
// src: PC_PDB_2019 ActorStance
class ActorStance
{
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;

    ActorStance() {}
    ActorStance(unsigned char aucStance, const ActorStance& arStance) : ucStance(aucStance), ucStanceModifier(arStance.ucStanceModifier), bMirrored(arStance.bMirrored) {}
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool CanSneak() const;
    ActorStance GetFullStance() const;
};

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

class BSFixedString;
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

// src: PC_PDB_2019 AITimer
class AITimer
{
public:
    AITimer() {}
    AITimer(float afTargetTime) : fStartTime(AITimer_fTimer), fTargetTime(afTargetTime) {}

    bool IsDone() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};


// src: reasoned names (the flags this behavior reads); the rest of the layout is unknown
class CombatState
{
public:
    uint8_t unk00[0x21];
    uint8_t unk21[6];
    bool bUnk27;               // +0x27, meaning unknown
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
    virtual bool CheckStance(const ActorStance& arStance, const NiPoint3& arLocation);  // +0x38 (reasoned name)
    virtual void Unk08();
    virtual void Unk09();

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

    void SetFailed(bool abFailed);
    void Ascend();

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

// CombatController's stance change, under the placeholder name the pack resolves by address.
void CombatController_ChangeStance(CombatController* apController, int aiStance);

class CombatUtilities
{
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB);
};

struct CheckDistanceProxy
{
    CheckDistanceProxy(float afDistSq, float afExtents) : fDistSq(afDistSq), fExtents(afExtents) {}
    bool operator>(float afDist) const { float f = fExtents + afDist; return fDistSq > f * f; }
    float fDistSq;
    float fExtents;
};
inline CheckDistanceProxy CheckDist(const TESObjectREFR* a, const TESObjectREFR* b)
{
    return CheckDistanceProxy(
        CombatUtilities::CalculateDistanceSquared(a, b),
        CombatUtilities::GetAttackerTargetExtents(a, b));
}
extern const float real_ff7fffff;

class CombatAIFormulas
{
public:
    static float CalcCrouchTime(Actor* apActor);
};

class CombatBehaviorContextBase;
template <class TContext, class TBase>
class CombatBehaviorStaticBlackboardBase;

// A value kept in a behavior context's blackboard at a fixed offset.  src: PC_PDB_2019 (class name)
template <class TBase, class T>
class CombatStaticBlackboardMember
{
public:
    template <class TContext>
    T& Get(TContext* apContext) const { return *(uiOffset + reinterpret_cast<char*>(apContext)); }

    unsigned int uiOffset;
};

class CombatBehaviorContextRangedMovement;
// When the actor may crouch again.
extern unsigned int CrouchRestrictionTimer_uiOffset;
class CombatBehaviorCrouch;
extern char* CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement(CombatBehaviorCrouch* apBehavior);

class CombatBehaviorAction;
template <class TContext, class TParent>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

template <class TContext>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// The minimum distance to the target, beyond the pair's extents, for crouching.
extern SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance;

// src: PC_PDB_2019 CombatBehaviorCrouch
class CombatBehaviorCrouch : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();

    AITimer CrouchTimer;  // +0x00
};

// src: PC_PDB_2019 0x14118c030
void CombatBehaviorCrouch::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    if (spattacker->CanSneak()) {
        CombatController* pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        if (pController->pCombatState->bUnk27) {
            if (spattacker->nStance == 1 || reinterpret_cast<AITimer*>(CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement(this) + CrouchRestrictionTimer_uiOffset)->IsDone()) {
                CombatHandlePtr<Actor> sptarget(pController->GetTarget());
                const float fMinDistance = fCombatCrouchMinTargetDistance.uValue.f;
                if (CheckDist(spattacker, sptarget) > fMinDistance) {
                    CombatAimController* pAimController = pController->pActiveAimController;
                    if (pAimController && pAimController->QFlag(7) && !pAimController->QFlag(5)) {
                        ActorStance crouchStance(1, spattacker->GetFullStance());
                        if (pAimController->CheckStance(crouchStance, spattacker->GetPosition())) {
                            CombatController_ChangeStance(pController, COMBAT_STANCE_CROUCH);
                            CrouchTimer.Start(CombatAIFormulas::CalcCrouchTime(spattacker));
                        }
                    }
                }
            }
        }
    }
    if (CrouchTimer.fTargetTime <= real_ff7fffff) {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorCrouch_Enter

// @f4 0x14118c740  game/ai/combat/CombatBehaviorRangedMovement.cpp:498
namespace ns_CombatBehaviorMaintainOptimalRange_Update {
// src: PC_PDB_2019 0x14118c740
// CombatBehaviorMaintainOptimalRange::Update
// Unit: Game/AI/Combat/CombatBehaviorRangedMovement.cpp (CombatBehaviorRangedMovement.obj)
//
// One step of the maintain-optimal-range behaviour: the running path is updated first.  A changed
// target or a failed path ends the step.  A path that is no longer searching or moving is kept only
// while the attacker is inside the optimal range, otherwise the behaviour fails; when it is kept the
// check timer is re-armed.  While the path is searching or moving, and the check timer is up, the
// attacker is checked against the path destination: out of the stop range or off the path angle
// stops the path, a target that has moved far enough has the path rebuilt.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0
    __forceinline void DecRefCount()
    {
        if (static_cast<unsigned int>(
                _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            T* const pOldObject = m_pObject;
            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.  The bound an unarmed
// timer's target time sits at is the same -FLT_MAX the timer's constructor writes.
extern float AITimer_fTimer;
extern const float real_ff7fffff;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)

class AITimer
{
public:
    bool IsRunning() const { return fTargetTime > real_ff7fffff; }
    float ElapsedTime() const { return AITimer_fTimer - fStartTime; }
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    NiPoint3 Position;                   // +0x0d0
    unsigned int unk0dc;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


class IMovementState
{
public:
    virtual ~IMovementState();
};


// The equip index an attack from cover is started with.  Its address is not in the shared symbol
// map, so it keeps its placeholder name.
extern const BGSEquipIndex BGSEquipIndex_INVALID;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afConeAngle) const;    // 0x140dab700
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                     // 0x140e00b50
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
class CombatBehaviorController;
class CombatState;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCombatGroup;
    CombatState* pCombatState;                       // +0x048
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    unsigned char unk000[0x158];
    CombatBehaviorController* pController;                                          // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// The holder of an actor a behaviour step only hands on: the smart pointer that keeps a resolved
// actor alive, and the pointer that is written for the length of the step and never read back.
struct CombatActorPtrHeld
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }

    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }

    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static void GetAttacker(CombatActorPtrHeld& arAttacker, Actor*& arpResolved, Actor*& arpAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        arpResolved = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            Actor* const pResolved = arAttacker.spActor.m_pObject;
            arpResolved = pResolved;
            arpAttacker = pResolved;
            arAttacker.pActor = pResolved;
            return;
        }
        arpAttacker = kRef.pActor;
        arAttacker.pActor = kRef.pActor;
    }

    __forceinline static Actor* GetTarget(CombatActorPtrHeld& arTarget, Actor*& arpResolved)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            pTarget = arpResolved;
            arTarget.pActor = arpResolved;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // The resolve of the attacker the attack timer is armed for: the holder is released by the
    // step's own tail, so this one does not publish it.
    __forceinline static Actor* GetAttackerForAttackTime(CombatActorPtrHeld& arAttacker,
                                                         Actor*& arpResolved)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        Actor* pAttacker = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail();

    static void Ascend() { CombatBehaviorThread::GetCurrentThread()->Ascend(); }
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;    // 0x14108d640
};


// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) { }

    float fMinRange;
    float fMaxRange;
};

float AngleBetween2D(const NiPoint2& arActor, const NiPoint2& arDestination, const NiPoint2& arTarget);   // 0x1410b8640

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);  // 0x1410b6b10
    static bool CheckMovementAngle(float afMovementAngle, float afMaxAngle);                        // 0x1410b8770
};

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation, CombatRange& arRange);  // 0x141241570
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();        // 0x142488da0
    ~BSPathingLocation();       // 0x1424891c0

    NiPoint3 Location;
    unsigned char unk00c[0x24];
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();
    virtual void Unk_008();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;

    void Stop();                                        // 0x1411d9300

    ActorHandle hActor;                                 // +0x10
    unsigned int eState;                                // +0x14
};

enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_FAILED = 6
};

extern const float DEG_1_CombatBehaviorRangedMovement;
extern const float DEG_90_CombatBehaviorRangedMovement;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime;

class CombatBehavior
{
protected:
    bool CheckTargetChanged();      // 0x1410bf000
};

class CombatBehaviorContextRangedMovement;

// src: PC_PDB_2019 CombatBehaviorMaintainOptimalRange  (game/ai/combat/combatbehaviorrangedmovement.h)
class CombatBehaviorMaintainOptimalRange : public CombatBehavior
{
public:
    void Update();

    NiPointer<CombatPath> spPath;       // +0x00
    AITimer CheckPathTimer;             // +0x08
    NiPoint3 TargetLocation;            // +0x10

protected:
    bool CreatePath();                  // 0x14118cd50
};

// The context's base address, and the offset its timer sits at from there.
extern char* CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement(CombatBehaviorMaintainOptimalRange* apBehavior);
extern unsigned int MaintainOptimalRangeRestrictionTimer_uiOffset;

// src: PC_PDB_2019 0x14118c740
void CombatBehaviorMaintainOptimalRange::Update()
{
    spPath->Update();

    if (CheckTargetChanged())
    {
        CombatBehaviorAccessors::Ascend();
    }
    else if (spPath->eState == COMBAT_PATH_STATE_FAILED)
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
    const CombatPath* __restrict pPath = spPath.m_pObject;
    if (pPath->eState - 1 > 3)
    {
        CombatActorPtrHeld spattacker;
        Actor* pResolvedAttacker;
        Actor* pattacker;
        CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker, pattacker);

        NiPoint3 targetLocation;
        CombatRange optimalRange;
        if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(targetLocation))
            CombatAIFormulas::CalcOptimalRanges(pattacker, targetLocation, optimalRange);

        bool bFailed = false;
        if (optimalRange.fMaxRange > 0.0f)
        {
            const float fDistance = CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation);
            if (!(fDistance >= optimalRange.fMinRange * optimalRange.fMinRange) ||
                fDistance > optimalRange.fMaxRange * optimalRange.fMaxRange)
                bFailed = true;
        }

        if (bFailed)
        {
            CombatBehaviorAccessors::Fail();
        }
        else
        {
            AITimer timer;
            timer.fStartTime = AITimer_fTimer;
            timer.fTargetTime = fCombatMaintainOptimalRangeDelayTime.uValue.f;
            *reinterpret_cast<AITimer*>(CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement(this) + MaintainOptimalRangeRestrictionTimer_uiOffset) = timer;
            CombatBehaviorAccessors::Ascend();
        }

        if (pResolvedAttacker)
            pResolvedAttacker->DecRefCount();
    }
    else if (CheckPathTimer.Elapsed())
    {
        CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
        BSPathingLocation destination;
        NiPoint3 targetLocation;

        if (spPath->GetPathDestination(destination) &&
            pCombatController->pCombatState->GetTargetLastSuspectedLocation(targetLocation))
        {
            CombatActorPtrHeld spattacker;
            Actor* pResolvedAttacker;
            Actor* pattacker;
        CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker, pattacker);

            const float fAngle = AngleBetween2D(
                *reinterpret_cast<const NiPoint2*>(&pattacker->Position),
                *reinterpret_cast<const NiPoint2*>(&destination.Location),
                *reinterpret_cast<const NiPoint2*>(&targetLocation));
            const bool bForward = DEG_90_CombatBehaviorRangedMovement >= fAngle;

            CombatRange optimalRange;
            CombatAIFormulas::CalcOptimalRanges(pattacker, targetLocation, optimalRange);

            float fMaxAngle;
            if (bForward)
            {
                const float fStop = (optimalRange.fMaxRange - optimalRange.fMinRange) *
                                        fCombatMaintainOptimalRangeStopMultForward.uValue.f +
                                    optimalRange.fMinRange;
                if (!(CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation) >= fStop * fStop))
                {
                    spPath->Stop();
                    goto release;
                }
                fMaxAngle = fCombatMaintainOptimalRangeMaxForwardAngle.uValue.f;
            }
            else
            {
                const float fStop = (optimalRange.fMaxRange - optimalRange.fMinRange) *
                                        fCombatMaintainOptimalRangeStopMultBackward.uValue.f +
                                    optimalRange.fMinRange;
                if (CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation) > fStop * fStop)
                {
                    spPath->Stop();
                    goto release;
                }
                fMaxAngle = fCombatMaintainOptimalRangeMaxBackwardAngle.uValue.f;
            }

            fMaxAngle *= DEG_1_CombatBehaviorRangedMovement;
            if (!CombatUtilities::CheckMovementAngle(fAngle, fMaxAngle))
            {
                if (!bForward || !CreatePath())
                    spPath->Stop();
            }
            else if (bForward)
            {
                const float fDeltaX = TargetLocation.x - targetLocation.x;
                const float fDeltaY = TargetLocation.y - targetLocation.y;
                const float fDeltaZ = TargetLocation.z - targetLocation.z;
                if (fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ >
                    fCombatMaintainOptimalRangeRepathForwardDistance.uValue.f *
                        fCombatMaintainOptimalRangeRepathForwardDistance.uValue.f)
                {
                    if (AITimer_fTimer - CheckPathTimer.fStartTime >=
                        fCombatMaintainOptimalRangeRepathTime.uValue.f)
                    {
                        CreatePath();
                    }
                    else
                    {
                        const float fMinDistance = fCombatMaintainOptimalRangeRepathMinDistance.uValue.f;
                        if (!(CombatUtilities::CalculateDistanceSquared(pattacker, destination.Location) >=
                              fMinDistance * fMinDistance))
                            CreatePath();
                    }
                }
            }

release:
            if (pResolvedAttacker)
                pResolvedAttacker->DecRefCount();
        }

        CheckPathTimer.fTargetTime = fCombatMaintainOptimalRangeCheckPathTime.uValue.f + AITimer_fTimer -
                                     CheckPathTimer.fStartTime;
    }
    }
}
}   // namespace ns_CombatBehaviorMaintainOptimalRange_Update

// @f4 0x14118f070  game/ai/combat/CombatBehaviorRangedMovement.cpp:110
namespace ns_CombatBehaviorTreeRangedMovement_Initialize {
// CombatBehaviorTreeRangedMovement, virtual function slot 0: builds the ranged movement behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();


class ActorState {
public:
    virtual void Unk00();
    bool ActorState_IsDrawingWeapon() const;
};


class CombatBehaviorResource {
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1 };
};

bool RandomBoolChance(float chance);
float CombatAIFormulas_CalcRangedMovementWaitTime(Actor* actor);
float CombatAIFormulas_CalcCrouchChance(Actor* actor);
float CombatAIFormulas_CalcAdjustRangeChance(Actor* actor);
float CombatAIFormulas_CalcStrafeChance(Actor* attacker, Actor* target);
extern float fCombatRangedMovementInitialDelayTime_uValue_str;
extern BSFixedString CombatMovementResource;

class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

class CombatBehaviorCheckRangedTarget;
class CombatBehaviorCrouch;
class CombatBehaviorForceSuccess;
class CombatBehaviorAdjustRange;
class CombatBehaviorStrafe;
class CombatBehaviorAcquireOptimalRange;
class CombatBehaviorMaintainOptimalRange;
class CombatBehaviorWaitForCondition;
class NextChildSelector;
class RandomChanceChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorChildSelector;
template <class A, class B> class CombatBehaviorComposite;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class F, class A, class B>
class CombatBehaviorFunc2 {
public:
    CombatBehaviorFunc2(F f) : func(f) {}
    F func;
    A arg1;
    B arg2;
};
template <class E, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const E& e) : expr(e) {}
    E expr;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
template <class C>
class CombatBehaviorTreeCreateContextNode : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode() {}
    virtual void Unk00();
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class C>
inline TreeNode* CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<C>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class A, class B>
inline NodeHolder CreateHeld2(const A& arg1, B arg2) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(arg1, arg2));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> AttackerFloatFunc;
typedef CombatBehaviorExpression<AttackerFloatFunc> AttackerFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), AttackerFloat> > AttackerChance;
typedef CombatBehaviorFunc2<float (*)(Actor*, Actor*), CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget> PairFloatFunc;
typedef CombatBehaviorExpression<PairFloatFunc> PairFloat;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()> ContextFunc;
typedef CombatBehaviorExpression<ContextFunc> ContextTest;
typedef CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const> StateFunc;
typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<StateFunc, OpNot> > NotState;
typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget> IdleCheckTarget;
typedef CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget> CrouchCheckTarget;
typedef CombatBehaviorFallbackSelector<NextChildSelector> NextFallback;

inline AttackerFloat AttackerValue(float (*func)(Actor*)) {
    return AttackerFloatFunc(func);
}

inline PairFloat PairValue(float (*func)(Actor*, Actor*)) {
    return PairFloatFunc(func);
}

template <class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), A> > ChanceTest(bool (*func)(float), const A& arg) {
    return CombatBehaviorFunc1<bool (*)(float), A>(func, arg);
}

void CombatBehaviorTreeRangedMovement_Initialize(CombatBehaviorTree* tree) {
    float initialDelay = fCombatRangedMovementInitialDelayTime_uValue_str;
    AttackerFloat waitCheck = AttackerValue(CombatAIFormulas_CalcRangedMovementWaitTime);
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Ranged Movement Context", CreateContext<CombatBehaviorContextRangedMovement>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Ranged Movement Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                CreateValueNode<CombatBehaviorWaitForCondition, unsigned int, NotState>("Wait To Draw Weapon", CombatBehaviorUnaryExpression<StateFunc, OpNot>(StateFunc(&ActorState::ActorState_IsDrawingWeapon)), CreateObject<CombatBehaviorWaitForCondition>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                    TreeBuilder("Initial Ranged Movement Delay", CreateHeld1<CombatBehaviorIdle, float>(initialDelay))).CombatBehaviorTree_TreeBuilder_operator_comma(
                    TreeBuilder("Ranged Movement Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                        TreeBuilder("Ranged Movement Selector", CreateObject<NextFallback>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Use Cover", CombatBehaviorTree_CreateLink("UseCover")).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Find Attack Location", CombatBehaviorTree_CreateLink("FindAttackLocation"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Ranged Movement Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Ranged Movement Primary Selector", CreateObject<NextFallback>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                        CreateConditional<NextFallback, ContextTest>("Maintain Optimal Range Selector", ContextFunc(&CombatBehaviorContextRangedMovement::CheckOutOfRange), true, CreateObject<NextFallback>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                            TreeBuilder("Maintain Optimal Range", CreateObject<CombatBehaviorMaintainOptimalRange>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                TreeBuilder("Acquire Optimal Range", CreateObject<CombatBehaviorAcquireOptimalRange>())))
                                        .CombatBehaviorTree_TreeBuilder_operator_comma(
                                            TreeBuilder("Ranged Movement Secondary Selector", CreateObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                                                CreateValueNode<CombatBehaviorStrafe, float, PairFloat>("Strafe", PairValue(CombatAIFormulas_CalcStrafeChance), CreateObject<CombatBehaviorStrafe>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                    CreateValueNode<CombatBehaviorAdjustRange, float, AttackerFloat>("Adjust Range", AttackerValue(CombatAIFormulas_CalcAdjustRangeChance), CreateObject<CombatBehaviorAdjustRange>()))))
                                        .CombatBehaviorTree_TreeBuilder_operator_comma(
                                            TreeBuilder("Force Success", CreateObject<CombatBehaviorForceSuccess>())))
                                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Change Movement Resource Priority", CreateHeld2<CombatBehaviorChangeResourcePriority, BSFixedString, CombatBehaviorResource::PRIORITY>(CombatMovementResource, CombatBehaviorResource::PRIORITY_1)).CombatBehaviorTree_TreeBuilder_operator_index(
                                            TreeBuilder("Ranged Movement Idle Selector", CreateObject<NextFallback>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                                CreateRandom<CrouchCheckTarget, AttackerChance>("Crouch", ChanceTest(RandomBoolChance, AttackerValue(CombatAIFormulas_CalcCrouchChance)), true, CreateObject<CrouchCheckTarget>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                    TreeBuilder("Wait", new CombatBehaviorTreeNodeObject1<IdleCheckTarget, AttackerFloat>(waitCheck)))))))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeRangedMovement_Initialize

// @f4 0x141190810  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextRangedMovement {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextRangedMovement(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextRangedMovement(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextRangedMovement(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextRangedMovement

// @f4 0x141190ab0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc2_CombatBehaviorTarget {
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
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc2_CombatBehaviorTarget(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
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
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x141194180  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextRangedMovement {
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
class CombatBehaviorContextRangedMovement;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextRangedMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(); }
};


// The context CombatBehaviorContextRangedMovement behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatTrackTargetAimController;
class CombatBehaviorContextRangedMovement : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextRangedMovement() : object(0) {}

    // CombatBehaviorContextRangedMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextRangedMovement_Enter();
    void Enter() { CombatBehaviorContextRangedMovement_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    CombatTrackTargetAimController* object;  // src: reasoned (cleared by the constructor)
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextRangedMovement) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextRangedMovement();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextRangedMovement

// @f4 0x1411951a0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextRangedMovement {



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
class CombatBehaviorContextRangedMovement : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatObject> spObj;
    __forceinline CombatBehaviorContextRangedMovement() : spObj() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase> >::LoadGame(apBuffer);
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

// src: PC_PDB_2019 0x1411951a0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextRangedMovement();
    reinterpret_cast<CombatBehaviorContextRangedMovement*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextRangedMovement

// @f4 0x141195320  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
struct CombatBehaviorStack;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// A timer with two thresholds that start unset.
struct BehaviorTimer {
    BehaviorTimer(float duration) {
        CombatBehaviorIdle_ctor(this, duration);
        first = -3.402823466e+38F;
        second = -3.402823466e+38F;
    }
    static void CombatBehaviorIdle_ctor(BehaviorTimer* timer, float duration);

    uint64_t unk00;
    float first;
    float second;
};

// The byte stack combat behavior nodes keep their state on.
struct CombatBehaviorStack {
    char* data;
    uint32_t capacity;
    uint32_t top;
};

inline uint32_t& FrameOffset(CombatBehaviorStack* stack) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(stack) + 0x120);
}

void CombatBehaviorIdle_LoadGame(BehaviorFrame* frame, void* context);
void AITimer_LoadGame(void* state, void* context);

extern float real_3e800000;

// Pushes a fresh 16-byte timer onto the stack, then starts the current frame with context.
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(void* node, CombatBehaviorStack* apThread, void* apLoadGameBuffer) {
    uint32_t newTop = apThread->top + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newTop);
    uint32_t offset = apThread->top;
    apThread->top = newTop;
    void* memory = apThread->data + offset;
    if (memory) {
        new (memory) BehaviorTimer(real_3e800000);
    }
    BehaviorFrame* frame = reinterpret_cast<BehaviorFrame*>(apThread->data + FrameOffset(apThread));
    CombatBehaviorIdle_LoadGame(frame, apLoadGameBuffer);
    AITimer_LoadGame(reinterpret_cast<char*>(frame) + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget
