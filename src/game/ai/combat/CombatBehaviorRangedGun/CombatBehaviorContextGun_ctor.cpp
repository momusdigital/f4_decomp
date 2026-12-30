// src: PC_PDB_2019 0x14088e450
// CombatBehaviorContextGun::CombatBehaviorContextGun
// Unit: Game/AI/Combat/CombatBehaviorRangedGun.cpp (CombatBehaviorRangedGun.obj)
//
// Building a gun context around the item the attacker has equipped.  The context starts with two
// stopped timers, no aim controller, no equip index, takes the item's object instance as its weapon
// and asks the attacker (the combat controller's cached pointer when it has one, otherwise the
// actor its handle resolves to) which equip index the item sits in.  When the weapon fires a
// projectile the context builds a projectile aim controller owned by the weapon's form and equip
// index, primed with the fire time the attacker's fire animation reports, clones it as the
// suppression controller, and finally arms the two update timers from the attacker's gun state and
// intelligence.
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "AITimeStamp.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "shared/ActorStance.h"
#include "shared/BGSSaveGameBuffer.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }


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

    uint64_t SourceFiles_pArray;
    unsigned int uiFormFlags;               // +0x10
    unsigned int uiFormID;                  // +0x14
    uint64_t unk018;
};

// src: PC_PDB_2019 TESObjectWEAP::Data  (shared/tesforms/objects/tesobjectweap.h)
class Data
{
public:
    uint64_t unk000[34];                    // +0x000
    unsigned int uiFlags;                   // +0x110
};

// src: PC_PDB_2019 TESObjectWEAP  (shared/tesforms/objects/tesobjectweap.h)
class TESObjectWEAP : public TESForm
{
public:
    uint64_t unk020[47];                    // +0x020
    Data Data;                        // +0x198
};

// The weapon data an object instance carries: it overrides the form's field by field.
class WeaponInstanceData : public TBO_InstanceData
{
public:
    uint64_t unk010[32];                    // +0x010
    unsigned int uiFlags;                   // +0x110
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


// The time the combat AI is running on.
extern float AITimer_fTimer;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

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

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

// The animation event whose payload carries the weapon's fire time.
extern BSFixedString FixedStrings_strWeaponFire;

class NiAVObject;
class BGSProjectile;
class TESAmmo;
class BGSAction;
class TESIdleForm;
class ScrapHeap;
class BGSLoadGameBuffer;
class CombatController;



// src: PC_PDB_2019 BGSEquipIndex  (shared/tesforms/character/bgsequipindex.h)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) { }

    unsigned int uiIndex;
};

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_DEFAULT = 0
    };

    // src: PC_PDB_2019 ActionInput::Data  (shared/misc/bgsactiondata.h)
    struct Data
    {
        Data(const BGSEquipIndex& arEquipIndex) : uiData(arEquipIndex.uiIndex) { }

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();

    NiPointer<TESObjectREFR> spRef;                                             // +0x08
    NiPointer<TESObjectREFR> spTargetRef;                                       // +0x10
    BGSAction* pAction;                                                         // +0x18
    ACTIONPRIORITY ePriority;                                                   // +0x20
    Data ActionData;                                                            // +0x24
};

// src: PC_PDB_2019 ActionOutput  (shared/misc/bgsactiondata.h)
class ActionOutput
{
public:
    BSFixedString AnimEvent;                                                    // +0x00
    BSFixedString TargetAnimEvent;                                              // +0x08
    int iResult;                                                                // +0x10
    TESIdleForm* pSequence;                                                     // +0x18
    const TESIdleForm* pAnimObjIdle;                                            // +0x20
    unsigned int uiSequenceIndex;                                               // +0x28
};

// src: PC_PDB_2019 BGSActionData  (shared/misc/bgsactiondata.h)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    ~BGSActionData() { }

    unsigned int uiFlags;                                                       // +0x58
};

// src: PC_PDB_2019 TESActionData  (game/ai/tesactiondata.h)
class TESActionData : public BGSActionData
{
};

// src: PC_PDB_2019 BSScrapArrayAllocator  (bscore/bsscraparray.h)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;                                                      // +0x00
    void* pBuffer;                                                              // +0x08
    unsigned int uiAllocSize;                                                   // +0x10
};

// src: PC_PDB_2019 BSScrapArray<T>  (bscore/bsscraparray.h)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        T* pItem = static_cast<T*>(pBuffer);
        if (pItem != 0)
        {
            const unsigned int uiSize = size;
            for (unsigned int ui = 0; ui < uiSize; ui++)
            {
                pItem->~T();
                pItem++;
            }

            Deallocate();
            size = 0;
        }
    }
};

class AnimationSystemUtils
{
public:
    // src: PC_PDB_2019 AnimationSystemUtils::UtilsClipData  (shared/animation/animationsystemutils.h)
    struct UtilsClipData
    {
        ~UtilsClipData();

        const void* pClipData;                                                  // +0x00
        const void* pAnimData;                                                  // +0x08
        float fPlaybackSpeed;                                                   // +0x10
        float fMotionWeight;                                                    // +0x14
        float fCurrentTime;                                                     // +0x18
    };
};

class Actor;

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    // the animation the context asks about; the enumerator value is the one at the call site
    enum ANIM
    {
        ANIM_NONE = 0,
        ANIM_FIRE = 14
    };

    enum STATE
    {
        STATE_NONE = 0
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData);

    bool Check();
    bool GetEventData(const BSFixedString& arEvent, float& arfTime);

    TESActionData ActionData;                                                   // +0x00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;                 // +0x60
    STATE eState;                                                               // +0x80
};

// src: PC_PDB_2019 GUN_STATE  — the enumerator values are the ones at the call sites
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_FIRE = 1,
    GUN_STATE_RELOAD = 6
};

// src: PC_PDB_2019 ACTOR_INTELLIGENCE_LEVEL — the enumerator value is the one at the call site
enum ACTOR_INTELLIGENCE_LEVEL
{
    ACTOR_INTELLIGENCE_LEVEL_LOWEST = 0,
    ACTOR_INTELLIGENCE_LEVEL_AVERAGE = 2
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apEquipSlot) const;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    bool CanUseGunState(GUN_STATE aeGunState) const;
    ACTOR_INTELLIGENCE_LEVEL GetIntelligenceLevel() const;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer: it writes only through
// the smart pointer it is given.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Instance_cbuffer;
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
    void SetBit(unsigned int auiBit, bool abSet)
    {
        if (abSet)
            iFlags |= (T)(1 << auiBit);
        else
            iFlags &= (T)~(1 << auiBit);
    }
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

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
};

class CombatProjectileAimController;

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    // the enumerator values are the ones at the call sites
    enum PRIORITY
    {
        PRIORITY_DEFAULT = 0,
        PRIORITY_SUPPRESS = 3,
        PRIORITY_FIRE = 4
    };

    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation,
                          TESObjectREFR& arTarget);
    virtual void AimAtOffset(void* apFirst, void* apSecond, const NiPoint3& arOffset);
    virtual bool CheckExactAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arFirst, const NiPoint3& arSecond);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(float afDistance);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arFirst,
                               const NiPoint3& arSecond, const NiPoint3& arThird);
    virtual NiPoint3 GetTargetLocation() const;
    virtual void Update();
    virtual void ClearCombatController();

    void ClearAim();

    void SetPriority(PRIORITY aePriority)
    {
        ePriority = aePriority;
        eCurrentPriority = aePriority;
    }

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
                                  const BGSObjectInstance& arItem,
                                  NiAVObject* apFireNode,
                                  float afMaxRange,
                                  CombatAimController::PRIORITY aePriority);

    virtual CombatProjectileAimController* Clone() const;

    void SetMaxRange(float afMaxRange) { Range.fMaxRange = afMaxRange; }

    BGSProjectile* pProjectile;                                             // +0x40
    float fProjectileSpeed;                                                 // +0x48
    float fProjectileRadius;                                                // +0x4c
    float fProjectileDelay;                                                 // +0x50
    NiPoint3 AnticipatedLocation;                                           // +0x54
    NiPoint3 AnticipatedRotation;                                           // +0x60
    NiPoint2 AnticipatedAimAngles;                                          // +0x6c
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

// src: PC_PDB_2019 CombatUtilities  (game/ai/combat/combatutilities.h)
class CombatUtilities
{
public:
    static float GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed);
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
    virtual float GetOptimalRange() const;
    virtual float GetMaxRange() const;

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
    unsigned int eCurrentStance;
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
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    int eStatus;                                                            // +0x148
    int eState;                                                             // +0x14c
    CombatFlagsT<int> Flags;                                                // +0x150
    unsigned int uiThreadID;                                                // +0x154
    CombatBehaviorController* pController;                                  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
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

// The aim variance a gun aim controller starts at.
extern float fCombatRangedGunAimVariance_uValue_str;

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

// src: PC_PDB_2019 CombatBehaviorContextGun  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    CombatBehaviorContextGun(const CombatInventoryItem* apEquippedItem);

    AITimer TargetUpdateTimer;                                              // +0x00
    AITimer GunStateUpdateTimer;                                            // +0x08
    NiPointer<CombatProjectileAimController> spAimController;               // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;    // +0x18
    CombatProjectileAimController* pCurrentAimController;                   // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // +0x28
    BGSEquipIndex EquipIndex;                                               // +0x38
};

// src: PC_PDB_2019 0x14088e450
CombatBehaviorContextGun::CombatBehaviorContextGun(const CombatInventoryItem* apEquippedItem)
    : pCurrentAimController(0)
{
    CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    CombatActorPtr spattacker;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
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
            const BGSEquipIndex kEquipIndex = EquipIndex;
            pAimController = new (pStorage) CombatProjectileAimController(
                CombatBehaviorAccessors::GetCombatController(), pProjectile, Weapon,
                spattacker.pActor->GetFireNode(kEquipIndex), apEquippedItem->GetMaxRange(),
                CombatAimController::PRIORITY_FIRE);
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

        const WeaponInstanceData* const pInstanceData =
            static_cast<const WeaponInstanceData*>(Weapon.spInstanceData.m_pObject);
        bool bSilenced;
        if (pInstanceData != 0)
            bSilenced = ((pInstanceData->uiFlags >> 15) & 1) != 0;
        else
            bSilenced = ((Weapon.QObject()->Data.uiFlags >> 15) & 1) != 0;

        spAimController.m_pObject->Flags.SetBit(10, bSilenced);

        float ffireTime = 0.0f;
        CombatAnimation fireAnim(spattacker.pActor, CombatAnimation::ANIM_FIRE, EquipIndex);

        if (!spAimController.m_pObject->Flags.GetBit(10) && fireAnim.Check()
            && fireAnim.GetEventData(FixedStrings_strWeaponFire, ffireTime))
        {
            spAimController.m_pObject->fFireTime = ffireTime;
        }

        spAimController.m_pObject->fAimVariance = fCombatRangedGunAimVariance_uValue_str;

        CombatProjectileAimController* const pAim = spAimController.m_pObject;
        if (pAim->UpdateTimer.Elapsed() && pAim->Flags.IsBitClear(1))
            pAim->Update();

        spSuppressionAimController = spAimController.m_pObject->Clone();

        spSuppressionAimController.m_pObject->SetPriority(CombatAimController::PRIORITY_SUPPRESS);
        spSuppressionAimController.m_pObject->Flags.SetMask(0x2000);
        CombatProjectileAimController* const pRangeOwner = spSuppressionAimController.m_pObject;
        pRangeOwner->SetMaxRange(
            CombatUtilities::GetProjectileMaximumRange(pProjectile, 0.0f));
        CombatProjectileAimController* const pSuppression = spSuppressionAimController.m_pObject;
        pSuppression->Flags.SetMask(2);
        pSuppression->ClearAim();

        pCurrentAimController = spAimController.m_pObject;
    }

    GunStateUpdateTimer.Reset(
        spattacker.pActor->CanUseGunState(GUN_STATE_FIRE)
            || spattacker.pActor->CanUseGunState(GUN_STATE_RELOAD) ? 0.0f : -FLT_MAX);
    TargetUpdateTimer.Reset(
        spAimController.m_pObject != 0
            && spattacker.pActor->GetIntelligenceLevel() >= ACTOR_INTELLIGENCE_LEVEL_AVERAGE
            ? 0.0f : -FLT_MAX);
}
