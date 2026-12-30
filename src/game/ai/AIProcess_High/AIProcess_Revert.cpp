#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include "NiPointer.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (enumeration, the memory contexts this function sets, with their values)
enum MEM_CONTEXT
{
    MC_AI_HIGH = 0x6d,
    MC_AI_MIDDLEHIGH = 0x6e,
    MC_AI_LOW = 0x6f
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = static_cast<uint32_t>(iOldMemContext); }

private:
    MEM_CONTEXT iOldMemContext;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
void BSSimpleList_TESObjectREFR_RemoveAll(void* apList, void* apCallback, void* apArg);
extern float fAItalktosameNPCtimer_uValue_str;

class Actor;
class ActiveEffect;
class ActorPackageData;
class TESForm;
class TESPackage;
class ActorKnowledge;
class BGSAttackData;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSSoundOutput;
class BSAnimationGraphManager;
class BSAnimationGraphVariableCache;
class BSClothExtraData;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSLightingShaderProperty;
class BSNavmesh;
class Crime;
class DeferredHideLimb;
class DetectionEvent;
class DialogueItem;
class HitData;
class IAIWorldLocation;
class IAnimationStanceData;
class MagicItem;
class NiAVObject;
class NiBillboardNode;
class NiNode;
class PathingRequest;
class QueuedFile;
class QueuedItem;
class SpellItem;
class TESIdleForm;
class TESObjectREFR;
class TESObjectWEAP;
class TESTopicInfo;
class bhkCharacterController;
class bhkNPCollisionObject;
class bhkRagdollPenetrationUtil;
struct AIPerkData;
struct HighProcessData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct CommandedActorData;

struct QueuedDialogueType;
struct SubGraphIdleRootData;
struct SubgraphHandle;
template <class T> class AnimationStanceNodeLocationData;
template <class T> class BSTEventSource;
struct ActorInventoryEvent;
template <class T> class DoNothingUnhandledPolicy;
template <class T0, class T1, class T2, template <class> class T3> class BSResponse;

namespace MagicSystem
{
    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum WardState
    {
        WS_NONE = 0,
        WS_ABSORB = 1,
        WS_BREAK = 2,
        WS_COUNT = 3
    };
}

// src: PDB 1.10.155 (enumeration, the enumerators)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0
};

// src: PDB 1.10.155 (enumeration: unsigned char)
enum ArchetypePendingChangeType : unsigned char
{
};

// src: PDB 1.10.155 (enumeration, size, the enumerators)
enum BUMP_TYPE
{
    BUMP_TYPE_NONE = -1,
    BUMP_TYPE_SMALL = 0,
    BUMP_TYPE_LARGE = 1,
    BUMP_TYPE_COUNT = 2
};

enum COMMAND_TYPE
{
};

enum PLAYER_ACTION
{
};

enum VOICE_STATE
{
};

// src: PDB 1.10.155 (class template, the destructor, the constructor, the assignment, the member; the size, 0x8)
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template, the member; the size, 0x8)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (struct template, the two members; the member names are ours)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PDB 1.10.155 (class, members, the constructor, the destructor, the assignment; the size, 0x8)
struct SubgraphIdentifier
{
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);
    SubgraphIdentifier();
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arIdentifier);

    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155 (class template; the size, 0x58)
template <class T>
class BSTEventSource
{
public:
    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (class, the bitfield, the buffer union, Initialize, QAllocSize, QBuffer and Deallocate, with the
// bodies of the game's own copies where this unit inlines them; the size, 0x10)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    unsigned char unknown004[0x4];
    union
    {
        unsigned char InternalA[0x8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template, the extended buffer union, QAllocSize, QBuffer and Deallocate)
template <int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, Clear with its
// parameter; the element destructors run in Clear's own loop)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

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
};

// src: PDB 1.10.155 (class template over BSTArray with the small array allocator)
template <class T, int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct, the members used; the size, 0x10)
struct IDLE_REPLAY_DELAY
{
    const TESIdleForm* pIdleForm;
    float fDelay;
};

// src: PDB 1.10.155 (class, the size, 0x10)
class BGSObjectInstance
{
public:
    unsigned char unknown000[0x10];
};

class EquippedItemData : public NiRefObject
{
};

// src: PDB 1.10.155 (class, the base, the members; the size, 0x28)
class EquippedItem
{
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned int EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (class, the members; the size, 0x10)
struct CommandedActorData
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandedActor;
    ActiveEffect* pActiveEffect;
};

// src: PDB 1.10.155 (class, Revert with its parameter)
class ActorPackage
{
public:
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags;
    unsigned char ucPreferredSpeed;
};

// src: PDB 1.10.155 (class, Revert)
class CachedValues
{
public:
    void Revert();
};

// src: PDB 1.10.155 (class, GetActor; the size, 0x28)
class BGSLoadFormData
{
public:
    Actor* GetActor();
    bool GetRevertOnly() { return ((usFlags >> 2) & 1) != 0; }

    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    unsigned int iChangeFlags;
    unsigned int iOldChangeFlags;
    unsigned short usFlags;
    unsigned char FormInfo_cData;
    unsigned char cVersion;
};

// src: PDB 1.10.155 (class, the bases; the size, 0x50)
class BGSLoadGameBuffer
{
public:
    unsigned char unknown000[0x28];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PDB 1.10.155 (class, Revert with its parameter, the members; the size, 0x20)
class ActiveEffectList
{
public:
    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
};

// src: PDB 1.10.155 (class, the destructor; the size, 0x40)
class DialogueItem
{
public:
    ~DialogueItem();

    unsigned char unknown000[0x40];
};

// src: PDB 1.10.155 (class, the size, 0x334 and past: the members used)
class bhkCharacterController
{
public:
    unsigned char unknown000[0x334];
    float fPitchAngle;
    float fRollAngle;
};

// src: PDB 1.10.155 (class, DecRefCount through the NiRefObject base)
class BGSAttackData : public NiRefObject
{
};

class NiBillboardNode : public NiRefObject
{
};

// src: PDB 1.10.155 (class, DecRefCount through the NiRefObject base)
class ActorKnowledge : public NiRefObject
{
public:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, the size, 0x38)
class BGSAnimationSequencer
{
public:
    unsigned int uiNumSequences;
    unsigned char unknown004[0x34];
};

// src: PDB 1.10.155 (class TESShout, the nested enumeration)
class TESShout
{
public:
    enum VariationID
    {
    };
};

namespace NonMorphFaceManagement
{
    // src: PDB 1.10.155 (struct, the member, the constructor, the destructor, the assignment; the size, 0x8)
    struct InstanceData
    {
        InstanceData(InstanceData& arData);
        InstanceData();
        ~InstanceData();
        InstanceData& operator=(InstanceData& arData);

        void* pInstanceData;
    };
}

namespace AnimationSpeedInformationTypes
{
    // src: PDB 1.10.155 (struct, the members, the destructor; the size, 0x10)
    struct AnimationStateAdjustment
    {

        BSFixedString AdjustmentName;
        unsigned int AdjustmentVariable;
        bool bUseFloat;
        bool bIsVariable;
    };
}

namespace BSResource
{
    template <class T0> class EntryDB;
    template <class T0, class T1> class EntryDBTraits
    {
    public:
        struct CArgs
        {
        };
    };
    template <class T0, class T1> class Entry
    {
    public:
        T0* pEntry;
    };
    // src: PDB 1.10.155 (class template, the member, operator= with its parameter; the size, 0x8)
    template <class T0, class T1>
    class RHandleType
    {
    public:
        RHandleType& operator=(T0* apRhs);

        T0* pEntry;
    };
}

namespace BSModelDB
{
    struct DBTraits;
}
namespace LipSynchAnimDB
{
    struct DBTraits;
}
class LipSynchAnim;

// src: PDB 1.10.155 (class AITimeStamp, the member and the float constructor; the size, 0x4)
class AITimeStamp
{
public:
    AITimeStamp(float fValue) { fTimeStamp = fValue; }
    float fTimeStamp;
};

namespace
{
    // src: PDB 1.10.155 (struct, the size, 0x18; the float members this function sets are at their offsets)
    struct GunStateData
    {
        unsigned char unknown000[0x8];
        float unknown008;
        float unknown00c;
        AITimeStamp unknown010;
        unsigned char unknown014[0x4];
    };

    // src: PDB 1.10.155 (struct, the size, 0x10; the members this function sets are at their offsets)
    struct ReanimateData
    {
        unsigned int unknown000;
        unsigned char unknown004[0x4];
        void* unknown008;
    };

    struct AvoidAreaStruct;
}

// src: PC_PDB_2019 0x140e61930
namespace
{
    void ClearAvoidAreas(AvoidAreaStruct*& apAvoidAreas);
}

// src: PDB 1.10.155 (class, the members, the nested enumeration; the size, 0xe8)
class AIProcess
{
public:
    enum FADE_STATE
    {
    };

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<struct ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    struct ObjectstoAcquire* pAcquireObject;
    struct ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    class TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation;
    class BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;

    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    void ClearTarget();
    void ClearSubtitleItem();
    void ClearCachedPathingLocation();
    void RemoveAllQueuedItems();
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
    void ClearKnockState(Actor& arActor, const bool abValue);
    bhkCharacterController* GetCharController();

private:
    void ClearData();
};

// src: PDB 1.10.155 (struct, the member; the size, 0x4)
struct MiddleLowProcessData
{
    int iHourPackageEvaluated;
};

// src: PC_PDB_2019 0x140e34170 (Clear for the equipped items array; declared only: the game's instance stands alone)
template <>
void BSTArray<EquippedItem, BSTArrayHeapAllocator>::Clear(bool abFreeMemory);

// src: PDB 1.10.155 (struct, members at their offsets, the static member, the size, 0x4c0; ranges no member names
// are gaps named by their offset)
struct MiddleHighProcessData
{
    static BSSimpleList<TESObjectREFR*> DoorRefListCrime;

    BSTEventSource<ActorInventoryEvent> InventoryEventSource;
    NiPointer<bhkNPCollisionObject> spPoseBound;
    ActorPackage RunOncePackage;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> DeadDetectList;
    BSSimpleList<TESObjectREFR*> RefListChairBed;
    NiPoint3 Rotation;
    NiPoint3 RotationSpeed;
    NiPoint3 ActorMountPosition;
    NiPoint3 FurniturePathPoint;
    NiPoint3 lastSeenPosition;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBleedoutAttacker;
    MagicSystem::WardState eWardState;
    BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount> spAnimResponse;
    BSTArray<CommandedActorData, BSTArrayHeapAllocator> CommandedActorsA;
    NiNode* pDamageRootNode[26];
    NiNode* pWeaponBone;
    NiAVObject* pHeadNode;
    NiAVObject* pTorsoNode;
    NiAVObject* pFaceTargetSourceNode;
    BSFaceGenNiNode* pFaceNodeSkinned;
    NiPointer<BSLightingShaderProperty> pLightingProperty;
    QueuedItem* pListItemstoEquipUnequip;
    HitData* pLastHitData;
    DeferredHideLimb* pHeadDeferredHideLimb;
    ActiveEffectList ActiveEffects;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;
    BSAnimationGraphVariableCache* pAnimationVariableCache;
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootA;
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
    BSTArray<BSClothExtraData*, BSTArrayHeapAllocator> ClothExtraDataCacheA;
    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;
    BSTSmallArray<SubgraphIdentifier, 2> CurrentDefaultSubGraphID;
    BSTSmallArray<SubgraphIdentifier, 2> RequestedDefaultSubGraphID;
    BSTSmallArray<SubgraphIdentifier, 2> CurrentWeaponSubGraphID;
    BSTSmallArray<SubgraphIdentifier, 2> RequestedWeaponSubGraphID;
    BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spStanceData;
    BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> NodeLocationArray;
    float fStanceHeightArray[6][2];
    float fHeadHeightOffset;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture;
    TESIdleForm* pCurrentIdle;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandingActor;
    const TESIdleForm* pFurnitureIdle;
    BSFaceGenAnimationData* pFaceAnimationData;
    MagicItem* pCurrentPackageSpell;
    TESObjectWEAP* pLastBoundWeapon;
    NiPointer<bhkCharacterController> spCharController;
    BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> spPenetrationDetectUtil;
    NiPointer<QueuedFile> spBodyPartPreload;
    TESIdleForm* pLastIdlePlayed;
    AIPerkData* pPerkData;
    NiPoint3 LookAtLocation;
    float fPursueTimer;
    float fFurnitureAngle;
    float fFurnitureEntryFootstepDeltaTarget;
    float fPackageIdleTimer;
    float fEquippedWeight;
    float fDesiredSpeed;
    float fAnimationSpeed;
    float fBleedoutTimer;
    float fBleedoutRate;
    float fBleedoutMaxHealth;
    float fMaxWardPower;
    float fAnimGraphEventTimeout;
    float fTorchEvalTimer;
    float fAlphaMult;
    float fScriptRefractPower;
    float fSleepingTimer;
    float fDeferredKillTimer;
    float fKillMoveTimer;
    float fStaggerTimer;
    float fMountDismountSafetyTimer;
    AITimeStamp RangeWaypointIdleTimer;
    int iPackageIdleNumber;
    int iReservationSlot;
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    unsigned int iCurrentFurnitureMarkerId;
    unsigned int iOccupiedFurnitureMarkerId;
    unsigned __int64 uiNextExtraArrow3DUpdate;
    unsigned int uiDeferredKill;
    unsigned int uiFlareFlags;
    PACKAGE_OBJECT_TYPE eUseItem;
    short iAnimActionSuccess;
    unsigned short usUpdate3DModel;
    unsigned char ucWeaponCullCounter;
    ArchetypePendingChangeType eArchetypeChangeType;
    bool bAnimWeaponCull;
    bool bAimingTarget;
    bool bDoneClothesChange;
    bool bPickPackIdle;
    bool bDoneOnce;
    bool bRefreshFlareFlags;
    bool bPickPocketed;
    bool bSummonedCreature;
    bool bForceNextUpdate;
    bool bPlayedBeginIdles;
    bool bPlayedEndIdles;
    bool bQuickPlacement;
    bool bBeenAttacked;
    bool bAlwaysHit;
    bool bDoNoDamage;
    bool bSoulTrapped;
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};

// src: PDB 1.10.155 (class, the members at their offsets, the static member, the size, 0x5a0; ranges no member names
// are gaps named by their offset; the nested and template member types this function never uses are their stand-in
// types of the same size)
struct HighProcessData
{
    static const unsigned int CRCHISTORYSTORAGESIZE;

    NonMorphFaceManagement::InstanceData NonMorphChannelsInstance;
    GunStateData GunState;
    BSTSmallArray<IDLE_REPLAY_DELAY, 1> replayDelayA;
    VOICE_STATE eVoiceState;
    TESShout* pCurrentShout;
    TESShout::VariationID eCurrentShoutVariation;
    float fVoiceTimeElapsed;
    float fVoiceRecoveryTime;
    float fHealthRegenDelay;
    float fConditionRegenDelay;
    float fStaminaRegenDelay;
    float fAPRegenDelay;
    float fRadsRegenDelay;
    const IAIWorldLocation* pSandBoxLocation;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> LastSpokenToArray;
    BGSAnimationSequencer AnimSequencer;
    unsigned char unknown0c8[0xa8];
    float fMotionFeedbackTimer;
    float fLastBumpDirection;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastExtDoorActivated;
    float fActivationHeight;
    ReanimateData MyReanimateData;
    unsigned int uiCRCA[3];
    unsigned char unknown019c[0x4];
    unsigned char unknown01a0[0x80];
    AIProcess::FADE_STATE eFadeState;
    float fFadeAlpha;
    TESObjectREFR* pTeleportFadeRef;
    float fElevatorFadeTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > HeadTrackingTargets[6];
    bool HeadTrackingTargetFlags[6];
    unsigned char unknown252[0x2];
    float fHeadTrackTargetTimer;
    NiPoint3 HeadTrackTargetOffset;
    float fHeadTrackHoldOffsetHoldTimer;
    float fHeadTrackTargetOffsetTimer;
    unsigned int uiEyeTrackHandle;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPathLookAtTarget;
    unsigned char unknown278[0x30];
    BSNavmesh* pCachedPathingLocationNavmesh;
    BSSpinLock CachedPathingLocationLock;
    float fPrevTailPitchChange;
    float fCachedActorHeight;
    AITimeStamp fBumpTimer;
    AITimeStamp fBumpReactionTimer;
    BUMP_TYPE eBumped;
    float fTakeBackTimer;
    AvoidAreaStruct* pAvoidAreas;
    float fAvoidWaitTimer;
    PLAYER_ACTION ePlayerActionReactionType;
    void* strVoiceSubtitle;
    BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator> KnowledgeArray;
    unsigned char unknown300[0x8];
    BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator> QueueofGreetingsArray;
    NiPointer<BGSAttackData> spAttackData;
    NiPoint3 LocationOffsetByWaterPoint;
    BGSSoundOutput* pOutputModel;
    unsigned int uiActivateTopicID;
    float fDistanceSqFromPlayer;
    NiPoint3 DeathForceDirection;
    float fDeathForce;
    float fStaggerDirection;
    float fStaggerMagnitude;
    float fLastAngleToCamera;
    float fTalkTimer;
    float fDetectListTimer;
    float fIdleChatterTimer;
    float fClearTalkToListTimer;
    float fMaxAlpha;
    float fPackageEvalTimer;
    float fUseItemTimer;
    float fProcedureEvalTimer;
    float fCheckToTalkTimer;
    unsigned int uiRandomEventID;
    NiNode* pNode;
    float fDelayTimer;
    float fDistanceMoved;
    float fTurnTime;
    float fEvaluateAcquireTimer;
    short iLastDetection;
    unsigned char unknown03aa[0x2];
    NiPoint3 LeftWeaponLastPos;
    NiPoint3 RightWeaponLastPos;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGreetActor;
    float fSoundDelay;
    unsigned char SoundHandle[0x10];
    float fGreetingTimer;
    float fExclusiveTimer;
    float fIdleTimer;
    float fDetectGreetTimer;
    float fBreathTimer;
    float fVoiceTimer;
    float fDyingTimer;
    float fAwarePlayerTimer;
    float fHelloTimer;
    TESTopicInfo* pLastGreeting;
    TESTopicInfo* pNextGreeting;
    TESIdleForm* pIdleToPlay;
    TESIdleForm* pTalkIdle;
    BSFixedString LoadingDynamicIdleFilename;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;
    TESPackage* pCommandPackage;
    DialogueItem* pGreetTopic;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDialogTarget;
    void* hFaceGenGeomHandle;
    float fScriptPackageEndTime;
    const struct ActorValueInfo* pLastCrippleValue;
    float fHealthBarAlphaValue;
    NiPointer<NiBillboardNode> spHealthBarNode;
    float fActorHealthPercentage;
    float fHealthBarEmittanceValue;
    int iNumberGuardsPursuing;
    float fReEquipArmorTimer;
    BSSimpleList<SpellItem*>* pLeveledSpellList;
    float fDetectionModifier;
    float fDetectionModifierTimer;
    float fLightLevel;
    float fSceneHeadTrackTimer;
    float fPCapVoiceFailsafeTimer;
    AITimeStamp fLightLevelTimeStamp;
    BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipSynchAnim;
    float fLipTime;
    float fActivateDoorFailedTimer;
    unsigned int iDetectionCounter;
    DetectionEvent* pActorsGeneratedDetectionEvent;
    unsigned char unknown4c0[0x8];
    AITimer UpdateDetectionTimer;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    unsigned char unknown4d8[0x18];
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> QueuedAdjustmentA;
    BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator> LastQueuedAdjustmentA;
    NiPoint3 nipAnimationDelta;
    NiPoint3 AnimationAngleMod;
    float fAnimationUpdateDeltaTime;
    float fAbsorbVisualTimer;
    float fHitReactionTimer;
    float fHoldFaceTimer;
    float fTryTalkIdleTimer;
    unsigned short uiTryTalk;
    unsigned char unknown054e[0x2];
    Crime* pCrimeToReactTo;
    char cLastTurnDir;
    char cLastTurn;
    unsigned char ucTracerCounter;
    COMMAND_TYPE eCommandType;
    TESForm* pRetrieveTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hQueuedDialogueTarget;
    bool bProcessGreetSayTo;
    bool bCheckDeadTalk;
    bool bSkippedUpdate;
    bool bAutomaticFireAtLeastOne;
    bool bGreetingFlag;
    bool bPickNewIdle;
    bool bSkipVoiceEndIdleStop;
    bool bWeaponAlertDrawn;
    bool bDialoguewithPlayer;
    bool bInCommandState;
    bool bInWorkShopCommandState;
    bool bContinuingPackageforPC;
    bool bActivateAnim;
    bool bStop;
    bool bUnequippedArmorToSwim;
    bool bAllowForceReadyWeapon;
    bool bActivateReady;
    bool bDualCasting;
    bool bPlantedExplosive;
    bool bApproachingAutoTeleportDoor;
    bool bAllowDeathForce;
    bool bArrested;
    bool bForceGreeting;
    bool bQueuedActivation;
    bool bIsDoingSayTo;
    bool bHiding;
    bool bStopShoutAudioManually;
    bool bFarGeometry;
    bool bProcedureDoesEquip;
    bool bForceRotate;
    bool bSpeakingDeathLine;
    bool bFistsDrawn;
    bool bFreezeGraphLocomotionChannels;
    bool bFreezeGraphLocomotionEvents;
    bool bLastGraphAllowRotation;
    bool bLastGraphDriven;
    bool bActivateDoor;
    bool bStartedDialogue;
    bool bStartingAggroRadius;
    bool bPlayerActivated;
    bool bItemEquipQueued;
    bool bDoingCommand;
    bool bpCapLineFired;
    bool bUpdateMovmentTypeCacheQueued;
    bool bHasGreetingIdleChatterTicket;
    bool bProcessingForceEquip;
    bool bFaceGenLoadPending;
    bool bDonotInterruptAnimation;
    bool bDialogueInterruptQueued;
    bool bpCapLineFailed;
    bool bPathingRequestQuickTurn;
};

// src: PC_PDB_2019 0x140e85180, 0x140e85250, 0x140e85350 (ClearDeferredHideLimbs, ClearPerks, ClearCommandedActors)
namespace MiddleHighUtil
{
    void ClearDeferredHideLimbs(MiddleHighProcessData& arData);
    void ClearPerks(MiddleHighProcessData& arData);
    void ClearCommandedActors(BSTArray<CommandedActorData, BSTArrayHeapAllocator>& arActors);
}

// src: PC_PDB_2019 0x140e65f50 (the free array clear over an array of blocks)
template <class T, class TAllocator>
void ClearArray(BSTArray<T*, TAllocator>& arArray, bool abFreeMemory);

// src: PC_PDB_2019 0x140e42980
void AIProcess::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    AutoMemContext lowContext(MC_AI_LOW, false, __FILE__, __LINE__);

    fHourLastProcessed = -1.0f;
    iDateLastProcessed = 0;
    CurrentPackage.Revert(apLoadGameBuffer);
    if (pCachedValues)
        pCachedValues->Revert();
    ClearData();
    iNumberItemsActivate = 0;
    ClearTarget();
    fEssentialDownTimer = 0.0f;
    fDeathTime = 0.0f;
    pItemBeingUsed = 0;
    fCombatDelayTimer.fStartTime = -FLT_MAX;
    fCombatDelayTimer.fTargetTime = -FLT_MAX;
    ucLowProcessFlags = 0;
    fTrackedDamage = 0.0f;
    pSavedAcquireObject = 0;
    bIgnoringCombat = false;
    bEndAlarmOnActor = false;
    { BSUntypedPointerHandle<21, 5>& rHandle = hFollowTarget; rHandle.iBits = BSUntypedPointerHandle_21_5_hNull; } // Q14: written through a reference, kept for the bytes (the PDB lists no such local)
    bEscortingPlayer = false;
    bUpdateEditorDeadModel = false;
    bEditorDeadActive = false;
    InitializingPosition = false;
    if (pMiddleLow)
    {
        pMiddleLow->iHourPackageEvaluated = -1;
        if (pMiddleHigh)
        {
            AutoMemContext middleHighContext(MC_AI_MIDDLEHIGH, false, __FILE__, __LINE__);

            pMiddleHigh->EquippedItems.Clear(true);
            pMiddleHigh->RunOncePackage.Revert(apLoadGameBuffer);
            Actor* pActor = apLoadGameBuffer->GetActor();
            if (pActor)
                SetSitSleepState(pActor, SIT_SLEEP_NORMAL);
            pMiddleHigh->hCurrentFurniture.iBits = 0;
            pMiddleHigh->hOccupiedFurniture.iBits = 0;
            pMiddleHigh->CurrentFurnitureSubgraphID.ulIdentifier = 0;
            pMiddleHigh->iCurrentFurnitureMarkerId = 0xffffffff;
            pMiddleHigh->iOccupiedFurnitureMarkerId = 0xffffffff;
            pMiddleHigh->DeadDetectList.Clear(true);
            pMiddleHigh->hCommandingActor.iBits = BSUntypedPointerHandle_21_5_hNull;
            pMiddleHigh->pLastBoundWeapon = 0;
            pMiddleHigh->fPursueTimer = 0.0f;
            pMiddleHigh->bBeenAttacked = false;
            pMiddleHigh->eUseItem = POTYPE_NONE;
            pMiddleHigh->fEquippedWeight = 0.0f;
            pMiddleHigh->fAlphaMult = 1.0f;
            pMiddleHigh->fScriptRefractPower = 0.0f;
            pMiddleHigh->uiFlareFlags = 0;
            pMiddleHigh->bRefreshFlareFlags = false;
            pMiddleHigh->bDoneOnce = false;
            pMiddleHigh->bPickPocketed = false;
            pMiddleHigh->bDoneClothesChange = false;
            MiddleHighProcessData* pMiddleHighData = pMiddleHigh; // Q14: the middle-high data for the chair and bed list clear, kept for the bytes (the PDB lists no such local)
            while (pMiddleHighData->RefListChairBed.m_pkNext)
            {
                BSSimpleList<TESObjectREFR*>* pNextNode = pMiddleHighData->RefListChairBed.m_pkNext->m_pkNext;
                pMiddleHighData->RefListChairBed.m_pkNext->m_pkNext = 0;
                BSSimpleList<TESObjectREFR*>* pNode = pMiddleHighData->RefListChairBed.m_pkNext;
                if (pNode)
                {
                    BSSimpleList_TESObjectREFR_RemoveAll(pNode, 0, 0);
                    MemoryManager::Instance().Deallocate(pNode, false);
                }
                pMiddleHighData->RefListChairBed.m_pkNext = pNextNode;
            }
            pMiddleHighData->RefListChairBed.m_item = 0;
            pMiddleHigh->iAnimActionSuccess = 2;
            pMiddleHigh->iReservationSlot = -1;
            pMiddleHigh->bAimingTarget = false;
            pMiddleHigh->iPackageIdleNumber = -1;
            pMiddleHigh->fPackageIdleTimer = -1.0f;
            pMiddleHigh->bPlayedBeginIdles = false;
            pMiddleHigh->bPlayedEndIdles = false;
            pMiddleHigh->bPickPackIdle = false;
            pMiddleHigh->bRagdollInstant = false;
            pMiddleHigh->pFaceNodeSkinned = 0;
            pMiddleHigh->pFaceAnimationData = 0;
            pMiddleHigh->pLastIdlePlayed = 0;
            pMiddleHigh->pCurrentIdle = 0;
            pMiddleHigh->pFurnitureIdle = 0;
            pMiddleHigh->FurniturePathPoint = NiPoint3::ZERO;
            pMiddleHigh->fFurnitureAngle = 0.0f;
            pMiddleHigh->fFurnitureEntryFootstepDeltaTarget = -1.0f;
            pMiddleHigh->bQuickPlacement = false;
            pMiddleHigh->fAnimGraphEventTimeout = 0.0f;
            pMiddleHigh->fTorchEvalTimer = 0.0f;
            pMiddleHigh->fSleepingTimer = 0.0f;
            pMiddleHigh->fMountDismountSafetyTimer = -FLT_MAX;
            pMiddleHigh->RangeWaypointIdleTimer = -FLT_MAX;
            pMiddleHigh->ActiveEffects.Revert(apLoadGameBuffer);
            MiddleHighUtil::ClearDeferredHideLimbs(*pMiddleHigh);
            RemoveAllQueuedItems();
            if (pActor && apLoadGameBuffer->GetRevertOnly())
                ClearKnockState(*pActor, false);
            pMiddleHigh->fBleedoutRate = 0.0f;
            pMiddleHigh->fBleedoutTimer = 0.0f;
            pMiddleHigh->fBleedoutMaxHealth = 0.0f;
            pMiddleHigh->hBleedoutAttacker.iBits = BSUntypedPointerHandle_21_5_hNull;
            pMiddleHigh->eWardState = MagicSystem::WS_NONE;
            pMiddleHigh->fMaxWardPower = -1.0f;
            pMiddleHigh->bSoulTrapped = false;
            pMiddleHigh->uiDeferredKill = 0;
            pMiddleHigh->bDoNoDamage = false;
            pMiddleHigh->bPreventCombat = false;
            pMiddleHigh->bDyingFromBleedout = false;
            pMiddleHigh->bEating = false;
            pMiddleHigh->bFleeing = false;
            pMiddleHigh->bHostileGuard = false;
            pMiddleHigh->bKillQueued = false;
            pMiddleHigh->bFurnitureAnimationPlayed = false;
            pMiddleHigh->bQueuedInstantInteractionAnimation = false;
            pMiddleHigh->bQueuedModifyInitialAnimationPose = false;
            pMiddleHigh->ucWeaponCullCounter = 1;
            pMiddleHigh->bAnimWeaponCull = false;
            pMiddleHigh->eArchetypeChangeType = (ArchetypePendingChangeType)0;
            pMiddleHigh->bAvoidPlayer = true;
            pMiddleHigh->Rotation = NiPoint3::ZERO;
            pMiddleHigh->RotationSpeed = NiPoint3::ZERO;
            pMiddleHigh->fDesiredSpeed = 0.0f;
            pMiddleHigh->fAnimationSpeed = 0.0f;
            pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
            MiddleHighUtil::ClearPerks(*pMiddleHigh);
            MiddleHighUtil::ClearCommandedActors(pMiddleHigh->CommandedActorsA);
            bhkCharacterController* pCharController = GetCharController();
            if (pCharController)
            {
                pCharController->fPitchAngle = 0.0f;
                pCharController->fRollAngle = 0.0f;
            }
            if (pHigh)
            {
                AutoMemContext highContext(MC_AI_HIGH, false, __FILE__, __LINE__);

                pHigh->bDialoguewithPlayer = false;
                pHigh->fLipTime = 0.0f;
                pHigh->fDelayTimer = 0.0f;
                pHigh->fHelloTimer = 0.0f;
                pHigh->bCheckDeadTalk = false;
                pHigh->fSoundDelay = 0.0f;
                pHigh->bGreetingFlag = false;
                pHigh->fGreetingTimer = 0.0f;
                pHigh->bWeaponAlertDrawn = false;
                pHigh->bFistsDrawn = false;
                pHigh->bContinuingPackageforPC = false;
                pHigh->fAwarePlayerTimer = 0.0f;
                pHigh->fHelloTimer = 0.0f;
                pHigh->fDetectGreetTimer = 0.0f;
                pHigh->fEvaluateAcquireTimer = 0.0f;
                pHigh->fUseItemTimer = 0.0f;
                pHigh->fBreathTimer = 20.0f;
                pHigh->fTalkTimer = 0.0f;
                pHigh->fTurnTime = 0.0f;
                pHigh->fVoiceTimer = 0.0f;
                pHigh->cLastTurnDir = 0;
                pHigh->bActivateAnim = false;
                pHigh->fScriptPackageEndTime = 0.0f;
                pHigh->fHealthBarAlphaValue = 0.0f;
                pHigh->fActorHealthPercentage = 1.0f;
                pHigh->fHealthBarEmittanceValue = 0.0f;
                pHigh->iNumberGuardsPursuing = 0;
                pHigh->bStop = false;
                pHigh->fReEquipArmorTimer = 0.0f;
                pHigh->bUnequippedArmorToSwim = false;
                pHigh->cLastTurn = 0;
                pHigh->hLipSynchAnim = 0;
                pHigh->fTakeBackTimer = -1.0f;
                pHigh->pIdleToPlay = 0;
                pHigh->LoadingDynamicIdleFilename = BSFixedString::QEmptyString();
                pHigh->hIdleTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
                pHigh->bProcessGreetSayTo = false;
                pHigh->fMaxAlpha = 1.0f;
                pHigh->fCheckToTalkTimer = 0.0f;
                pHigh->fHeadTrackTargetTimer = -1.0f;
                pHigh->fPrevTailPitchChange = FLT_MAX;
                pHigh->bPlantedExplosive = false;
                pHigh->bApproachingAutoTeleportDoor = false;
                pHigh->bAllowDeathForce = true;
                pHigh->bArrested = false;
                pHigh->fAvoidWaitTimer = 0.0f;
                pHigh->bHiding = false;
                pHigh->fCachedActorHeight = 0.0f;
                pHigh->fClearTalkToListTimer = fAItalktosameNPCtimer_uValue_str;
                pHigh->fHitReactionTimer = -1.0f;
                pHigh->fHoldFaceTimer = 0.0f;
                pHigh->fTryTalkIdleTimer = -1.0f;
                pHigh->uiTryTalk = 0;
                pHigh->hPathLookAtTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
                pHigh->replayDelayA.Clear(true);
                if (pHigh->pGreetTopic)
                    delete pHigh->pGreetTopic;
                pHigh->pGreetTopic = 0;
                ClearSubtitleItem();
                ClearAvoidAreas(pHigh->pAvoidAreas);
                for (unsigned int uiTarget = 0; uiTarget < 6; ++uiTarget)
                {
                    pHigh->HeadTrackingTargets[uiTarget].iBits = 0;
                    pHigh->HeadTrackingTargetFlags[uiTarget] = false;
                }
                pHigh->hLastTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
                pHigh->bForceRotate = false;
                pHigh->fDetectionModifier = 0.0f;
                pHigh->fDetectionModifierTimer = 0.0f;
                DetectionEvent* pDetectionEvent = pHigh->pActorsGeneratedDetectionEvent; // Q14: the generated detection event being released, kept for the bytes (the PDB lists no such local)
                MemoryManager::Instance().Deallocate(pDetectionEvent, false);
                pHigh->pActorsGeneratedDetectionEvent = 0;
                if (pHigh)
                    pHigh->LastSpokenToArray.Clear(true);
                if (pHigh)
                    ClearArray<QueuedDialogueType>(pHigh->QueueofGreetingsArray, true);
                pHigh->bDualCasting = false;
                pHigh->KnowledgeArray.Clear(true);
                pHigh->fExclusiveTimer = 0.0f;
                pHigh->eBumped = BUMP_TYPE_NONE;
                pHigh->fBumpTimer = -FLT_MAX;
                pHigh->fBumpReactionTimer = -FLT_MAX;
                pHigh->pCommandPackage = 0;
                pHigh->nipAnimationDelta = NiPoint3::ZERO;
                pHigh->AnimationAngleMod = NiPoint3::ZERO;
                pHigh->fAnimationUpdateDeltaTime = 0.0f;
                pHigh->hLastExtDoorActivated.iBits = BSUntypedPointerHandle_21_5_hNull;
                pHigh->spAttackData = 0;
                pHigh->pCrimeToReactTo = 0;
                pHigh->fRadsRegenDelay = 0.0f;
                pHigh->fConditionRegenDelay = 0.0f;
                pHigh->fAPRegenDelay = 0.0f;
                pHigh->fStaminaRegenDelay = 0.0f;
                pHigh->fHealthRegenDelay = 0.0f;
                pHigh->bSpeakingDeathLine = false;
                pHigh->fDyingTimer = 0.0f;
                pHigh->bActivateDoor = false;
                pHigh->uiRandomEventID = 0xffffffff;
                { ReanimateData& rData = pHigh->MyReanimateData; rData.unknown000 = BSUntypedPointerHandle_21_5_hNull; rData.unknown008 = 0; } // Q14: one pointer for both stores, kept for the bytes (the PDB lists no such local)
                pHigh->bStartedDialogue = false;
                ClearCachedPathingLocation();
                pHigh->pSandBoxLocation = 0;
                pMiddleHigh->bStopIdleFailed = false;
                pHigh->uiActivateTopicID = 0;
                pHigh->bForceGreeting = false;
                pHigh->bQueuedActivation = false;
                pHigh->fLightLevel = 0.0f;
                pHigh->fLightLevelTimeStamp = -FLT_MAX;
                pHigh->bStartingAggroRadius = false;
                pHigh->bProcedureDoesEquip = false;
                { GunStateData& rGun = pHigh->GunState; rGun.unknown008 = -FLT_MAX; rGun.unknown00c = -FLT_MAX; } // Q14: one pointer for both stores, kept for the bytes (the PDB lists no such local)
                pHigh->GunState.unknown010 = -FLT_MAX;
                pHigh->ucTracerCounter = 0;
                pHigh->pLastCrippleValue = 0;
                pHigh->pOutputModel = 0;
                pHigh->bItemEquipQueued = false;
                pHigh->bDoingCommand = false;
                pHigh->pRetrieveTarget = 0;
                pHigh->hQueuedDialogueTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
                pHigh->eCommandType = (COMMAND_TYPE)0;
                pHigh->fPCapVoiceFailsafeTimer = FLT_MAX;
                pHigh->bpCapLineFired = true;
                pHigh->bUpdateMovmentTypeCacheQueued = false;
                pHigh->bInWorkShopCommandState = false;
                pHigh->bProcessingForceEquip = false;
                pHigh->bFaceGenLoadPending = false;
                pHigh->bPathingRequestQuickTurn = false;
                pHigh->LastQueuedAdjustmentA.Clear(false);
                pHigh->fTryTalkIdleTimer = -1.0f;
                pHigh->uiTryTalk = 0;
                pHigh->bDialogueInterruptQueued = false;
                pHigh->bpCapLineFailed = false;
                pHigh->fActivateDoorFailedTimer = 0.0f;
            }
        }
    }
}

