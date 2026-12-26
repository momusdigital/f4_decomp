// src: PC_PDB_2019 0x140899840
// CombatBehaviorContextThrow::CombatBehaviorContextThrow
// Unit: Game/AI/Combat/CombatBehaviorRangedThrow.cpp (CombatBehaviorRangedThrow.obj)
//
// Building a throw context around the item the attacker has equipped.  The context starts with no
// aim controller, no equip index and no throw ever made, takes the item's object instance as the
// weapon it will throw, and asks the attacker (the combat controller's cached pointer when it has
// one, otherwise the actor its handle resolves to) which equip index that item sits in.  When the
// weapon has a projectile the context builds a projectile aim controller for it, owned by the
// weapon's form and equip index, primed with the weapon's fire time and at least the minimum
// range the item allows, and updated at once when its update timer has run out.
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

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

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 BSIntrusiveRefCounted  (bssystem/bstsmartpointer.h)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 BSTSmartPointer<T,Policy>  (bssystem/bstsmartpointer.h)
template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : m_pObject(apObject) { }

    ~BSTSmartPointer()
    {
        T* const pObject = m_pObject;
        if (pObject != 0
            && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
        {
            delete pObject;
        }
    }

    T* m_pObject;

private:
    BSTSmartPointer(const BSTSmartPointer&);
    BSTSmartPointer& operator=(const BSTSmartPointer&);
};

// src: PC_PDB_2019 TBO_InstanceData  (shared/tesforms/objects/tesobject.h)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    unsigned int uiFormFlags;               // +0x10
    unsigned int uiFormID;                  // +0x14
    uint64_t unk018;
};

// The attack data the weapon's data points at: the seconds its attack takes to reach the throw.
class BGSAttackData
{
public:
    uint64_t unk000;
    float fFireSeconds;                     // +0x08
};

// src: PC_PDB_2019 TESObjectWEAP::Data  (shared/tesforms/objects/tesobjectweap.h)
class WeaponData
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BGSAttackData* pAttackData;             // +0x98
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    float fAttackSpeed;                     // +0xc8
};

// src: PC_PDB_2019 TESObjectWEAP  (shared/tesforms/objects/tesobjectweap.h)
class TESObjectWEAP : public TESForm
{
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    WeaponData Data;                        // +0x198
};

// The weapon data an object instance carries: it overrides the form's field by field.
class WeaponInstanceData : public TBO_InstanceData
{
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BGSAttackData* pAttackData;             // +0x98
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    float fAttackSpeed;                     // +0xc8
};

// src: PC_PDB_2019 BGSObjectInstance  (shared/tesforms/objects/bgsobjectinstance.h)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                                           // +0x00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
        spInstanceData;                                                         // +0x08
};

// src: PC_PDB_2019 BGSObjectInstanceT<T>  (shared/tesforms/objects/bgsobjectinstance.h)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) { }
    BGSObjectInstanceT(const BGSObjectInstance& arInstance)
        : BGSObjectInstance(arInstance.pObject, arInstance.spInstanceData.m_pObject) { }

    T* QObject() const { return static_cast<T*>(pObject); }
};

class BGSEquipSlot;

// src: PC_PDB_2019 BGSEquipIndex  (shared/tesforms/character/bgsequipindex.h)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) { }

    unsigned int uiIndex;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) { }

    float fTimeStamp;
};

// The game time the AI timers run on.
extern const float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    bool IsTimeElapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    float fStartTime;
    float fTargetTime;
};

class TESObjectREFR;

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

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apEquipSlot) const;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer: it writes only through
// the smart pointer it is given.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager DAT_1438cc980;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

    return DAT_1438cc980;
}

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    bool GetBit(unsigned int auiBit) const
    {
        return (((unsigned int)iFlags >> auiBit) & 1) != 0;
    }
    bool IsBitClear(unsigned int auiBit) const { return !GetBit(auiBit); }
    void SetMask(T aMask) { iFlags |= aMask; }

    T iFlags;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class NiAVObject;
class BGSProjectile;
class TESAmmo;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatController;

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

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
public:
    virtual void Reset();
    virtual void Clear();
    virtual void Begin();
    virtual void End();
    virtual void Setup();
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        PRIORITY_DEFAULT = 0
    };

    virtual void UpdateTarget();
    virtual void UpdateAim();

    CombatController* pCombatController;                                   // +0x10
    NiPoint3 AimLocation;                                                   // +0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget; // +0x24
    PRIORITY ePriority;                                                     // +0x28
    PRIORITY eCurrentPriority;                                              // +0x2c
    unsigned int uiOwnerID;                                                 // +0x30
    CombatFlagsT<int> Flags;                                                // +0x34
    AITimer UpdateTimer;                                                    // +0x38
};

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController(CombatController* apCombatController,
                                  BGSProjectile* apProjectile,
                                  const BGSObjectInstance& arInstance,
                                  NiAVObject* apFireNode,
                                  float afAimVariance,
                                  CombatAimController::PRIORITY aePriority);

    BGSProjectile* pProjectile;                                             // +0x40
    float fProjectileSpeed;                                                 // +0x48
    float fProjectileRadius;                                                // +0x4c
    float fProjectileDelay;                                                 // +0x50
    NiPoint3 AnticipatedLocation;                                           // +0x54
    NiPoint3 AnticipatedRotation;                                           // +0x60
    float fAnticipatedAimAngleX;                                            // +0x6c
    float fAnticipatedAimAngleY;                                            // +0x70
    NiPoint3 AnticipatedFireLocation;                                       // +0x74
    NiPoint3 TargetLocation;                                                // +0x80
    NiPoint3 TargetLocationOffset;                                          // +0x8c
    NiPoint3 AimOffset;                                                     // +0x98
    float fImpactTime;                                                      // +0xa4
    float fFireTime;                                                        // +0xa8
    CombatRange Range;                                                      // +0xac
    float fAimVariance;                                                     // +0xb4
    NiPointer<NiAVObject> spFireNode;                                       // +0xb8
    AITimeStamp fBlockedTimeStamp;                                          // +0xc0
    BSFixedString FireNodeName;                                             // +0xc8
};

// src: PC_PDB_2019 CombatInventoryItemSlot  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItemSlot
{
public:
    const BGSEquipSlot* pEquipSlot;                                         // +0x00
    unsigned int eSlot;                                                     // +0x08
    unsigned int uiPad00c;
};

// src: PC_PDB_2019 CombatInventoryItem  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual float QMinRange() const;
    virtual float QAimVariance() const;

    BGSObjectInstance QItem() const { return Item; }

    unsigned int m_uiRefCount;                                              // +0x08
    unsigned int uiPad00c;
    BGSObjectInstance Item;                                                 // +0x10
    float fScore;                                                           // +0x20
    CombatFlagsT<int> Flags;                                                // +0x24
    CombatInventoryItemSlot Slot;                                           // +0x28
};

// src: PC_PDB_2019 CombatInventoryItemComposite  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    TESForm* pSecondaryItem;                                                // +0x38
};

// src: PC_PDB_2019 CombatInventoryItemRanged  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    TESAmmo* QAmmo() const;

    CombatRange Range;                                                      // +0x40
    float fOptimalRange;                                                    // +0x48
};

class CombatBehaviorThread;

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

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000[12];                             // +0x000
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    uint64_t Stack[2];                                                      // +0x000
    uint64_t StackFrameArray[34];                                           // +0x010
    unsigned int uiStackPosition;                                           // +0x120
    unsigned int unk124;
    uint64_t ContextPtr[2];                                                 // +0x128
    uint64_t unk138;
    uint64_t unk140;
    int eStatus;                                                            // +0x148
    int eState;                                                             // +0x14c
    CombatFlagsT<int> Flags;                                                // +0x150
    unsigned int uiThreadID;                                                // +0x154
    CombatBehaviorController* pController;                                  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a construction: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// The weapon's fire time when its attack data names no fire seconds.
extern const float DAT_142c7f024;

// The shortest range a thrown weapon is aimed over.
extern const float DAT_14371e3b0;

// TESObjectWEAP::GetProjectile: the projectile a weapon fires with the given ammunition, the
// instance data's override first and the form's own data as the fallback.
void* ResolveOverrideWithFallbacks(const void* apObject, const void* apAmmo,
                                   const void* apInstanceData);

class CombatBehaviorContextBase
{
};

template <class TContext, class TBase>
class CombatBehaviorStaticBlackboardBase : public TBase
{
};

// src: PC_PDB_2019 CombatStaticBlackboard<T>  (game/ai/combat/combatblackboard.h)
template <class TBlackboardBase>
class CombatStaticBlackboard : public TBlackboardBase
{
public:
    CombatStaticBlackboard();
};

template <class TContext, class TBase>
class CombatBehaviorStaticBlackboard
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<TContext, TBase> >
{
};

// src: PC_PDB_2019 CombatBehaviorContext<T>  (game/ai/combat/combatbehaviorcontext.h)
template <class TContext>
class CombatBehaviorContext
    : public CombatBehaviorStaticBlackboard<TContext, CombatBehaviorContextBase>
{
};

// src: PC_PDB_2019 CombatBehaviorContextThrow  (game/ai/combat/combatbehaviorrangedthrow.h)
class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    CombatBehaviorContextThrow(const CombatInventoryItem* apEquippedItem);

    NiPointer<CombatProjectileAimController> spAimController;               // +0x00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // +0x08
    BGSEquipIndex EquipIndex;                                               // +0x18
    AITimeStamp fLastThrowTimeStamp;                                        // +0x1c
};

// src: PC_PDB_2019 0x140899840
CombatBehaviorContextThrow::CombatBehaviorContextThrow(const CombatInventoryItem* apEquippedItem)
{
    CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
    CombatActorPtr spattacker;
    if (kRef.hActor.iBits)
    {
        FUN_140023870(kRef.hActor, spattacker.spActor);
        spattacker.pActor = spattacker.spActor.m_pObject;
    }
    else
    {
        spattacker.pActor = kRef.pActor;
    }

    Weapon = apEquippedItem->QItem();
    EquipIndex = spattacker.pActor->GetEquipIndex(apEquippedItem->Slot.pEquipSlot);

    TESAmmo* const pAmmo =
        static_cast<const CombatInventoryItemRanged*>(apEquippedItem)->QAmmo();
    BGSProjectile* const pProjectile = static_cast<BGSProjectile*>(ResolveOverrideWithFallbacks(
        Weapon.pObject, pAmmo, Weapon.spInstanceData.m_pObject));

    if (pProjectile != 0)
    {
        void* const pStorage = MemoryManager::GetSingleton().Allocate(
            sizeof(CombatProjectileAimController), 0, false);

        CombatProjectileAimController* pAimController;
        if (pStorage != 0)
        {
            CombatController* const pAimCombatController =
                CombatBehaviorAccessors::GetCombatController();
            pAimController = new (pStorage) CombatProjectileAimController(pAimCombatController,
                pProjectile, Weapon, 0, apEquippedItem->QAimVariance(),
                CombatAimController::PRIORITY_DEFAULT);
        }
        else
        {
            pAimController = 0;
        }

        spAimController = pAimController;

        CombatProjectileAimController* const pAimOwner = spAimController.m_pObject;
        const BGSEquipIndex kOwnerIndex = EquipIndex;
        unsigned int uiOwnerID;
        if (Weapon.pObject != 0)
            uiOwnerID = Weapon.pObject->uiFormID << 8;
        else
            uiOwnerID = 0;
        pAimOwner->uiOwnerID = uiOwnerID | kOwnerIndex.uiIndex;
        if ((reinterpret_cast<uintptr_t>(&Weapon) & 1) != 0)
            spAimController.m_pObject->Flags.SetMask(0x1000);
        else
            spAimController.m_pObject->Flags.SetMask(0x1000);

        WeaponInstanceData* const pInstanceData =
            static_cast<WeaponInstanceData*>(Weapon.spInstanceData.m_pObject);
        TESObjectWEAP* const pWeapon = Weapon.QObject();

        float fFireSeconds = DAT_142c7f024;
        if (pInstanceData != 0 && pInstanceData->pAttackData != 0)
            fFireSeconds = pInstanceData->pAttackData->fFireSeconds;
        else if (pWeapon->Data.pAttackData != 0)
            fFireSeconds = pWeapon->Data.pAttackData->fFireSeconds;

        const float fAttackSpeed =
            pInstanceData != 0 ? pInstanceData->fAttackSpeed : pWeapon->Data.fAttackSpeed;
        spAimController.m_pObject->fFireTime = fFireSeconds / fAttackSpeed;

        const float fShortestRange = DAT_14371e3b0;
        const float fMinRange = apEquippedItem->QMinRange();
        spAimController.m_pObject->Range.fMinRange =
            fMinRange > fShortestRange ? fMinRange : fShortestRange;

        CombatProjectileAimController* const pAim = spAimController.m_pObject;
        if (pAim->UpdateTimer.IsTimeElapsed() && pAim->Flags.IsBitClear(1))
            pAim->UpdateAim();
    }
}
