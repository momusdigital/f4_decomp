#define NIPOINT3_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/BSAudioManager.h"
// src: PC_PDB_2019 0x140e2a2a0. The shared layout lacks the by-value handle copy constructor.
template<class T> class BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() : BSUntypedPointerHandle<21, 5>() {}
    BSPointerHandle(const BSPointerHandle& h) : BSUntypedPointerHandle<21, 5>(h) {}
};
// src: PC_PDB_2019 and the shared Actor layout, with the target member declared.
#include "f4_common.h"
#include "NiPoint3.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "Modifiers.h"
#include "TESObjectREFR.h"

class AIProcess;
struct ActorCPMEvent;
class ActorMagicCaster;
class ActorMover;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class TESForm;
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template<class T0> class BSTEventSink;
template<class T0> class BSTEventSource;
template<class T0, int V1> class BSTSmallArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<int V0, int V1> class BSUntypedPointerHandle;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    float GetEyeLevel() const;              // 0x140d896e0
    bool UseScreenSpaceMovement() const;    // 0x140db0240
    __declspec(align(4)) unsigned char m_uFlags[0x4];   // 0x2d0: NiTFlags<unsigned int,Actor> (bytes: its template argument names a nested type of this class, a definition cycle)
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    ActorMover* pActorMover;   // 0x308
    BGSKeyword* pSpeakingAnimArchType;   // 0x310
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
    TESPackage* pInitialPackage;   // 0x320
    CombatController* pCombatController;   // 0x328
    TESFaction* pVendorFaction;   // 0x330
    ActorValueStorage AVStorage;   // 0x338
    BGSDialogueBranch* pExclusiveBranch;   // 0x370
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 0x378
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;   // 0x37c
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;   // 0x380
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;   // 0x384
    float fCheckMyDeadBodyTimer;   // 0x388
    float fVoiceTimer;   // 0x38c
    float fVoiceLengthTotal;   // 0x390
    float fUnderWaterTimer;   // 0x394
    int iThiefCrimeStamp;   // 0x398
    int iActionValue;   // 0x39c
    float fTimeronAction;   // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer;   // 0x3a4
    unsigned int iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;   // 0x3ac
    BSTSmallArray<SpellItem *,1> AddedSpellsA;   // 0x3b0
    ActorMagicCaster* pMagicCastersA[4];   // 0x3c8
    MagicItem* pSelectedSpell[4];   // 0x3e8
    CastPowerItem* pCastPowerItems;   // 0x408
    TESForm* pSelectedPower;   // 0x410
    TESRace* pRace;   // 0x418
    Perks* pPerks;   // 0x420
    BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> spBiped;   // 0x428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;   // 0x430
    BSReadWriteLock PerkArrayLock;   // 0x434
    unsigned int uiFlags;   // 0x43c
    unsigned int uiMoreFlags;   // 0x440
    Modifiers HealthModifiers;   // 0x444
    Modifiers ActionPointsModifiers;   // 0x450
    Modifiers StaminaModifiers;   // 0x45c
    Modifiers RadsModifiers;   // 0x468
    float fLastUpdate;   // 0x474
    unsigned int iLastSeenTime;   // 0x478
    float fArmorRating;   // 0x47c
    float fArmorBaseFactorSum;   // 0x480
    unsigned int nVisFlags : 4;   // 0x484
    bool bRaceSwitchPending : 1;   // 0x488
    char cSoundCallBackSet;   // 0x489
    bool bTrespassing;   // 0x48a
    unsigned char pad_048b[0x5];
public:
    virtual void Update(float afDelta);
};
#include "AIProcess.h"
#include "ActorPackage.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "ENUM_FORM_ID.h"
#include "NiMatrix3.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

class ActorValueInfo;
class BGSAction;
class BGSInventoryList;
class BGSScene;
class NiNode;
class SpellItem;
class TESActionData;
class TESIdleForm;
class TESObjectCELL;
class TESPackage;
class TESProgress;
class TESRace;
class TESWaterForm;
class HandleManager;
class TBO_InstanceData;
class ExtraDataList;
class BSISoundDescriptor;


class NiAVObject;
class PlayerCharacter;
class SpellItem;

extern "C"
{
extern const __m128 DirectX_g_XMNegateX;   // (-1, 1, 1, 1)
extern const __m128 DirectX_g_XMIdentityR2;   // (0, 0, 1, 0)
extern const __m128 xmm_80000000800000008000000080000000;   // the sign bit of each lane
}
extern const float real_44610000;    // 900.0f


namespace DirectX
{
    void XMScalarSinCos(float* apSin, float* apCos, float afAngle);
}

extern "C" void BSPathingLocation_dtor(BSPathingLocation* apLocation);        // BSPathingLocation::~BSPathingLocation

// The virtual table of an object (the shared headers give the data layout only).
template <class T>
inline void** GetVtable(T* apObject)
{
    return *reinterpret_cast<void***>(apObject);
}

#include "NiPointer.h"

template<class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer (const handle); proven body, kept copy 0x140023870
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<Actor>& result)
{
    const unsigned int bits = handle.iBits;
    if (bits) {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int age = bits & 0x3e00000;
        const HandleManager::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        BSHandleRefObject* object = entry.spPointer;
        result = static_cast<Actor*>(object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
            || (result->m_uiRefCount >> 11) != index)
            result = nullptr;
    } else {
        result = nullptr;
    }
    return result != nullptr;
}

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer (non-const handle: clears a stale one);
// proven body, kept copy 0x14000ab60
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        HandleManager::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        BSHandleRefObject* object = entry.spPointer;
        result = static_cast<TESObjectREFR*>(object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}

// A pointer that drops its intrusive reference when it goes out of scope.
template <class T>
class RefPointer
{
public:
    RefPointer() : pObject(0) {}
    ~RefPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSDefaultObjectManager: its objects from 0x20)
class BGSDefaultObjectManager
{
public:
    enum
    {
        ACTION_INSTANT_INITIALIZE_TO_BASE_STATE_SLOT = 68,
        ACTION_SNEAK_SLOT = 48,
    };

    char cForm[0x20];
    BGSAction* pObjectArray[69];
};

// src: PC_PDB_2019 (ActionInput, 0x28 bytes)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_IMPERATIVE = 0,
        ACTIONPRIORITY_REQUEST = 1,
        ACTIONPRIORITY_TRY = 2,
    };

    struct Data
    {
        Data() {}
        Data(float afData) : fData(afData) {}

        union
        {
            unsigned int uiData;
            float fData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;          // 0x08
    NiPointer<TESObjectREFR> spTargetRef;    // 0x10
    BGSAction* pAction;           // 0x18
    ACTIONPRIORITY ePriority;     // 0x20
    Data ActionData;              // 0x24
};

// BSFixedString's constructor and destructor are out of line in the game (the shared header gives the layout only).
extern "C" void BSFixedString_ctor(BSFixedString* apString);              // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* apString);              // BSFixedString::~BSFixedString

// A string whose lifetime the game's out-of-line BSFixedString constructor and destructor manage.
struct FixedString
{
    FixedString() { BSFixedString_ctor(&value); }
    ~FixedString() { BSFixedString_dtor(&value); }

    BSFixedString value;
};

// src: PC_PDB_2019 (ActionOutput, 0x30 bytes)
class ActionOutput
{
public:
    FixedString AnimEvent;           // 0x00
    FixedString TargetAnimEvent;     // 0x08
    int iResult;                     // 0x10
    TESIdleForm* pSequence;          // 0x18
    TESIdleForm* pAnimObjIdle;       // 0x20
    unsigned int uiSequenceIndex;    // 0x28

    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};

// src: PC_PDB_2019 (BGSActionData, 0x60 bytes)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual bool DoIt();

    unsigned int uiFlags;   // 0x58
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }
    virtual bool DoIt();
};

// src: ActionInput constructor and destructor confirm both owning references.
static_assert(sizeof(ActionInput) == 0x28, "ActionInput");
static_assert(sizeof(ActionOutput) == 0x30, "ActionOutput");
static_assert(sizeof(TESActionData) == 0x60, "TESActionData");

// src: PC_PDB_2019 (BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PC_PDB_2019 (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PC_PDB_2019 (BGSSoundDescriptorForm: a form and a sound descriptor at 0x20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};


// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
};

// src: PC_PDB_2019 (CFilter: a collision filter word, its system group in the high half)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    CFilter(const CFilter& arOther) : uiFilter(arOther.uiFilter) {}

    unsigned int GetSystemGroup() const { return usSystemGroup; }

    union
    {
        unsigned int uiFilter;
        struct
        {
            unsigned short usLayerAndFlags;
            unsigned short usSystemGroup;
        };
    };
};

// src: PC_PDB_2019 (hknpCharacterState, hknpCharacterContext)
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_SWIMMING = 5,
        HK_CHARACTER_USER_STATE_0 = 6,
    };
};

class hknpCharacterContext
{
public:
    char cContext[0x60];
};

// src: PC_PDB_2019 (bhkCharacterController: the fields this update uses)
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30(); virtual void unresolved_vfunc_31(); virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35(); virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37(); virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39(); virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41(); virtual void unresolved_vfunc_42(); virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45(); virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50();
    virtual void GetPositionImpl(NiPoint3A& arPosition, bool abApplyCenterOffset) const;   // slot 51 (+0x198)

    CFilter bhkNPCollisionObject_GetCollisionFilterInfo() const;   // bhkNPCollisionObject::GetCollisionFilterInfo


    // Keeps collisions with one collision group sticky; a new group restarts the count.
    void SetStickyCollisionGroup(unsigned int auiGroup)
    {
        bStickyCollisions = true;
        if (auiGroup != uiStickyCollisionGroup)
            iNumCollisions = 0;
        uiStickyCollisionGroup = auiGroup;
    }
    void ClearStickyCollisions()
    {
        bStickyCollisions = false;
        iNumCollisions = 0;
        uiStickyCollisionGroup = 0;
    }

    char cBody[0x168 - 0x8];
    float fVerticalVelocity;                 // 0x168
    char cBody2[0x1a8 - 0x16c];
    float fCenterOffset;                     // 0x1a8
    char cBody3[0x2a0 - 0x1ac];
    hknpCharacterContext Context;            // 0x2a0
    unsigned int uiFlags;                    // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState;   // 0x304
    float fVelocityTime;                     // 0x308
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;                      // 0x320
    float fJumpHeight;
    float fFallStartHeight;                  // 0x328
    float fFallTime;                         // 0x32c
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;                            // 0x340
    float fSwimFloatHeight;                  // 0x344
    char cBody4[0x434 - 0x348];
    unsigned int iNumCollisions;             // 0x434
    unsigned int uiStickyCollisionGroup;     // 0x438
    bool bAllSurfacesStopped;                // 0x43c
    bool bStickyCollisions;                  // 0x43d
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 24 bytes)
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int uiTraversalFlags;
    unsigned char ucFlags;       // 0x14
    unsigned char ucCoverFlags;
};

// src: PC_PDB_2019 (BSNavmesh: reference counted, its triangles at 0x28)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    const BSNavmeshTriangle* GetTriangle(unsigned short ausIndex) const { return ausIndex < uiTriangleCount ? &pTriangles[ausIndex] : 0; }

    char cVertices[0x18];
    BSNavmeshTriangle* pTriangles;   // 0x28: the triangle array (data, capacity, count)
    unsigned __int64 uiTriangleCapacity;
    unsigned int uiTriangleCount;    // 0x38
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
};

// src: PC_PDB_2019 (TBO_InstanceData: its reference count at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    RefPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESWaterForm: its contact spell at 0x1c8)
class TESWaterForm : public TESForm
{
public:
    char cWater[0x1c8 - 0x20];
    SpellItem* pContactSpell;
};

// src: PC_PDB_2019 (TESObjectCELL: its state at 0x44)
class TESObjectCELL
{
public:
    enum CELL_STATE
    {
        CELL_STATE_ATTACHED = 8,
    };

    char cForm[0x44];
    unsigned char cCellState;
};

// src: PC_PDB_2019 (TES)
class TES
{
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    char cHandles[0x10];
    TESWaterForm* pCurrentWaterType;   // 0x10
    float fRelevantWaterHeight;        // 0x18
};

// src: PC_PDB_2019 (NiAVObject: its world bound radius at 0xbc)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3();
    virtual NiNode* IsNode();   // slot 4 (+0x20)

    char cObject[0xbc - 0x8];
    float fWorldBoundRadius;
};

// src: PC_PDB_2019 (TESRace: the biped slot of its weapon at 0x1c0)
class TESRace
{
public:
    char cRace[0x1c0];
    int eWeaponBipedObject;
};

enum ACTOR_ACTION_TYPE
{
    ACTOR_ACTION_NONE = 0,
    ACTOR_ACTION_UPDATE = 1,
};

// src: PC_PDB_2019 (BGSScene)
class BGSScene
{
public:
    void EvaluateOutsideActorAction(const TESObjectREFR* apActor, ACTOR_ACTION_TYPE aeAction, bool abValue);
};

enum BIPED_OBJECT {};
enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_LEAVE_WATER_BREATH = 0x70,
};
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_HIGH = 7,
};
enum ACTOR_SOUND_HANDLE
{
    ACTOR_SOUND_HANDLE_VOICE = 0,
};
enum RESET_3D_FLAGS
{
    RESET_3D_MODEL = 1,
};
enum ArchetypePendingChangeType : char
{
    ARCHETYPE_CHANGE_NONE = 0,
    ARCHETYPE_CHANGE_ARCHETYPE = 1,
    ARCHETYPE_CHANGE_FLAVOR = 2,
};
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_SLEEPING = 7,
};

// The lambdas this update hands to the equipped-item walks.
struct EnterWaterItemLambda
{
    Actor* pActor;
};
struct LeaveWaterItemLambda
{
    Actor* pActor;
};
struct EquippedWeaponResult
{
    bool bFound;
};
struct EquippedWeaponLambda
{
    EquippedWeaponResult* pResult;
};
struct EquippedWeaponItemLambda
{
    EquippedWeaponLambda* pLambda;
};

// src: PC_PDB_2019 (VATS: its mode at 0x40, its target at 0x90)
class VATS
{
public:
    float GetUpdateMult(const TESObjectREFR* apRef) const;   // VATS::GetUpdateMult

    char cVATS[0x40];
    int eMode;
    char cVATS2[0x90 - 0x44];
    Actor* spVATSTarget;
};

// src: PC_PDB_2019 (UI: the count of menus that pause the game at 0x1e0)
class UI
{
public:
    bool IsMenuMode() const { return uiMenuMode > 0; }

    char cUI[0x1e0];
    unsigned int uiMenuMode;
};

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    bool IsInFurnitureMode() const;
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    float GetTimeScale() const;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueActorTriggerPain(Actor* apActor, bool abValue, bool abForce);
};

// src: PC_PDB_2019 (BGSSynchronizedAnimationManager)
class BGSSynchronizedAnimationManager
{
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReference) const;
};

class BSTempEffectParticle
{
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apModel, const NiMatrix3& arRotation,
                                       const NiPoint3& arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);
};

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActor(Actor& arActor, TESActionData& arActionData, bool abForce);
}
namespace BGSWaterCollisionManager
{
    void PlaySplashEffects(float afSize, const NiPoint3& arPosition);
}
namespace BSRandom
{
    float FloatTwoPi();
}
namespace GamePlayFormulas
{
    float SwimBreathDamage(int aiHealth);
    float SwimBreathTime(TESObjectREFR& arRef);
}
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}
namespace TESObjectREFR_Events
{
    void SendOnPlayerSwimming();
}

extern "C"
{
// The shared classes' members this update calls, by their addresses.
bool Actor_IsSneaking(Actor* apActor);                                  // Actor::IsSneaking
bool Actor_IsMovementAnimationDriven(Actor* apActor);                                  // Actor::IsMovementAnimationDriven
bool Actor_IsInActiveCombat(Actor* apActor);                                  // Actor::IsInActiveCombat
bool Actor_IsStartingMeleeAttack(Actor* apActor);                                  // Actor::IsMidMeleeAttack
bool Actor_IsPassengerOnMount(Actor* apActor);                                  // Actor::IsPassengerOnMount
bool Actor_BreathesUnderwater(Actor* apActor);                                  // Actor::BreathesUnderwater
bool Actor_BreathesAboveWater(Actor* apActor);                                  // Actor::BreathesAboveWater
bool Actor_SwimsOnly(Actor* apActor);                                  // Actor::SwimsOnly
bool Actor_IsSurfacing(Actor* apActor);                                  // Actor::IsSurfacing
bool Actor_ShouldBeRagdolled(Actor* apActor);                                  // Actor::ShouldBeRagdolled
bool Actor_SetSwimming(Actor* apActor, bool abSwimming);                 // Actor::SetSwimming
bool Actor_AddSpell(Actor* apActor, SpellItem* apSpell);              // Actor::AddSpell
bool Actor_RemoveSpell(Actor* apActor, SpellItem* apSpell);              // Actor::RemoveSpell
void Actor_SetTrespassing(Actor* apActor);                                  // Actor::SetTrespassing
void Actor_InitiateSurfacePackage(Actor* apActor);                                  // Actor::InitiateSurfacePackage
void Actor_HeavyBreath(Actor* apActor, DIALOGUE_SUBTYPE aeSubtype, bool abForce);   // Actor::HeavyBreath
void Actor_ClearPath(Actor* apActor);                                  // Actor::ClearPath
void Actor_UpdateCombatData(Actor* apActor);                                  // Actor::UpdateCombatData
void Actor_UpdateWeaponState(Actor* apActor);                                  // Actor::UpdateWeaponState
void Actor_UpdateSprinting(Actor* apActor);                                  // Actor::UpdateSprinting
void Actor_PollItemEquip(Actor* apActor, bool abQueued);                   // Actor::PollItemEquip
void Actor_DoDamage(Actor* apActor, float afDamage, Actor* apAttacker);   // Actor::DoDamage
void TESForm_SetHavokDeath(TESForm* apForm, bool abDeath);                   // TESForm::SetHavokDeath
float Actor_GetWalkSpeed(Actor* apActor);                                 // Actor::GetWalkSpeed
float Actor_IsPointDeepUnderWater(Actor* apActor, const NiPoint3* apPoint, TESObjectCELL* apCell,
                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apWaterRef);     // Actor::IsPointDeepUnderWater
bool ActorState_DoGetMoveModeBits(ActorState* apState, unsigned short ausBits);      // ActorState::DoGetMoveModeBits
float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR* apRefr);                          // TESObjectREFR::GetRelevantWaterHeight
bool TESObjectREFR_HasInteraction(TESObjectREFR* apRefr);                           // TESObjectREFR::HasInteraction
bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(BSPathingLocation* apLocation, BSNavmesh** apNavMesh, unsigned short* apusTriangle);   // BSPathingLocation::GetNavMeshAndTriangle

// AIProcess
void AIProcess_SetForceNextUpdate(AIProcess* apProcess, bool abValue);              // AIProcess::SetIsSummonedCreature
void AIProcess_TryReserveProjectileClones(AIProcess* apProcess);                            // AIProcess::TryReserveProjectileClones
void AIProcess_UpdateDeferredHideDismemberedLimbs(AIProcess* apProcess, Actor* apActor, float afDelta);   // AIProcess::UpdateDeferredHideDismemberedLimbs
void AIProcess_OpenEyes(AIProcess* apProcess, Actor* apActor);            // AIProcess::OpenEyes
void AIProcess_CloseEyes(AIProcess* apProcess, Actor* apActor);            // AIProcess::CloseEyes
void AIProcess_Set3DUpdateFlag(AIProcess* apProcess, RESET_3D_FLAGS aeFlags);              // AIProcess::Set3DUpdateFlag
void AIProcess_UpdateGunState(AIProcess* apProcess, Actor* apActor);            // AIProcess::UpdateGunState
void AIProcess_SetBreathTimer(AIProcess* apProcess, float afTimer);             // AIProcess::SetBreathTimer
void AIProcess_SetGreetingTimer(AIProcess* apProcess, float afTimer);             // AIProcess::SetGreetingTimer
void AIProcess_SetArchetypeChangeType(AIProcess* apProcess, const ArchetypePendingChangeType& aeType);   // AIProcess::SetArchetypeChangeType
void AIProcess_ClearUnusedDefaultAnimationSet(AIProcess* apProcess, Actor* apActor);            // AIProcess::ClearUnusedDefaultAnimationSet
void AIProcess_ForEachEquippedItem_lambda_5ce2c1dc(AIProcess* apProcess, unsigned char aucFormType, EnterWaterItemLambda& arFunctor);   // AIProcess::ForEachEquippedItem
void AIProcess_ForEachEquippedItem_lambda_67fe10fa(AIProcess* apProcess, unsigned char aucFormType, LeaveWaterItemLambda& arFunctor);   // AIProcess::ForEachEquippedItem
void AIProcess_ForEachEquippedItem_lambda_6c638dbb(AIProcess* apProcess, unsigned char aucFormType, EquippedWeaponItemLambda& arFunctor);   // AIProcess::ForEachEquippedItem
float AIProcess_GetBreathTimer(AIProcess* apProcess);                           // AIProcess::GetBreathTimer
float AIProcess_GetGreetingTimer(AIProcess* apProcess);                           // AIProcess::GetGreetingTimer
bool AIProcess_IsItemEquipQueued(AIProcess* apProcess);                            // AIProcess::IsItemEquipQueued
bool AIProcess_GetQueuedModifyInitialAnimationPose(AIProcess* apProcess);                            // whether the default animation set waits for its subgraphs
bool AIProcess_GetArchetypeChangeType(AIProcess* apProcess);                            // AIProcess::GetArchetypeChangeType
bool AIProcess_DidFaceChangeLastUpdate(AIProcess* apProcess, Actor* apActor);            // AIProcess::DidFaceChangeLastUpdate
bool AIProcess_AreInitialSubGraphsLoaded(AIProcess* apProcess, const Actor* apActor, IO_TASK_PRIORITY aePriority);   // AIProcess::AreInitialSubGraphsLoaded
bool AIProcess_IsDefaultSubgraphFinishedLoading(AIProcess* apProcess, const Actor* apActor);      // AIProcess::IsDefaultSubgraphFinishedLoading
bhkCharacterController* AIProcess_GetCharController(AIProcess* apProcess);         // AIProcess::GetCharController
ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* apProcess);                   // AIProcess::GetActorPackageThatIsRunning
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);                     // AIProcess::GetPackageThatIsRunning
BSSoundHandle* AIProcess_GetSoundHandle(AIProcess* apProcess, ACTOR_SOUND_HANDLE aeHandle);   // AIProcess::GetSoundHandle


// These three return class types, so they keep C++ linkage.

// The rest of the game's entry points this update calls.
void ExtraDataList_GetSound(ExtraDataList* apExtra, BSSoundHandle* apHandle);   // ExtraDataList::GetSound
void ExtraDataList_SetSound(ExtraDataList* apExtra, const BSSoundHandle* apHandle);   // ExtraDataList::SetSound
void TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface* apQueue, Actor* apActor, bool abValue, bool abForce);   // TaskQueueInterface::QueueActorTriggerPain
void TESObjectREFR_Events_SendOnPlayerSwimming();                                                // TESObjectREFR_Events::SendOnPlayerSwimming
void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter* apPlayer, Actor* apActor);       // PlayerCharacter::SetActorDoingPlayerCommand
bool BSSoundHandle_IsValid(const BSSoundHandle* apHandle);                   // BSSoundHandle::GetSoundType
BSAudioManager* BSAudioManager_QInstance();                                     // BSAudioManager::QPlatformInstance
BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_char(const char* apEditorID);        // BGSAudio::GetSoundDescriptor
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();                                         // BSTSingletonImplicit<ActorValue>::QInstance
BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();                            // BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance
void TESObjectCELL_GetWaterHeight(TESObjectCELL* apCell, const NiPoint3* apPosition, float* apfHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apWaterRef);   // TESObjectCELL::GetWaterHeight
TESWaterForm* TESObjectCELL_GetWaterType(TESObjectCELL* apCell);                  // TESObjectCELL::GetWaterType
float TES_GetWaterHeight(TES* apTES, const NiPoint3* apPosition);         // TES::GetWaterHeight
void Pathing_MakePathingLocation_Actor(Pathing* apPathing, BSPathingLocation* apLocation, const Actor* apActor);   // Pathing::MakePathingLocation
float powf_2(float afValue, float afPower);                   // powf
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();                                          // for the base state
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype();                                          // for a flavour change
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor();                                          // for an archetype change
void BGSWaterCollisionManager_PlaySplashEffects(float afSize, const NiPoint3* apPosition);        // BGSWaterCollisionManager::PlaySplashEffects
BSTempEffectParticle* BSTempEffectParticle_Spawn_NiMatrix3(TESObjectCELL* apCell, float afLifetime, const char* apModel, const NiMatrix3* arRotation,
                                    const NiPoint3* arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);   // BSTempEffectParticle::Spawn
bool BSSoundHandle_IsPlaying(const BSSoundHandle* apHandle);                   // BSSoundHandle::IsPlaying
void BSSoundHandle_SetPosition(BSSoundHandle* apHandle, const NiPoint3* apPosition);   // BSSoundHandle::SetPosition
bool BSSoundHandle_SetVolume(BSSoundHandle* apHandle, float afVolume);         // BSSoundHandle::SetVolume
bool BSSoundHandle_Play(BSSoundHandle* apHandle);                         // BSSoundHandle::Play
void BSSoundHandle_SetObjectToFollow(BSSoundHandle* apHandle, NiAVObject* apObject);   // BSSoundHandle::SetObjectToFollow
void BSAudioManager_GetSoundHandle(BSAudioManager* apManager, BSSoundHandle* apHandle, const BSISoundDescriptor* apDescriptor, float afDistance,
                   unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);   // BSAudioManager::GetSoundHandle
void BSAudioManager_GetSoundHandleByName(BSAudioManager* apManager, BSSoundHandle* apHandle, const char* apName, float afDistance, unsigned int auiFlags,
                   BSISoundDescriptor::ExtraResolutionData* apExtra);   // BSAudioManager::GetSoundHandleByName
float BSAudioManager_GetListenerDistance(BSAudioManager* apManager, const NiPoint3* apPosition);   // BSAudioManager::GetListenerDistance
float BSRandom_FloatTwoPi();                                               // BSRandom::FloatTwoPi
float GamePlayFormulas_SwimBreathTime(TESObjectREFR* apRefr);                          // GamePlayFormulas::SwimBreathTime
bool PowerArmor_QActorInPowerArmor(const Actor* apActor);                            // PowerArmor::QActorInPowerArmor
bool PlayerCamera_GetCameraPosition(PlayerCamera* apCamera, NiPoint3* apPosition, bool abWorld);   // PlayerCamera::GetCameraPosition
bool PlayerCamera_IsInFurnitureMode(PlayerCamera* apCamera);                          // PlayerCamera::IsInFurnitureMode
float Calendar_GetHour(const Calendar* apCalendar);                           // Calendar::GetHour
int hknpCharacterContext_getState(hknpCharacterContext* apContext);                  // hknpCharacterContext::getState
void bhkCharacterController_UpdateLODDistance(bhkCharacterController* apController, const NiPoint3* apCameraPosition, const NiAVObject* apObject);
void bhkCharacterController_SetVelocityModifier(bhkCharacterController* apController, const NiPoint3* apVelocity, float afTime);   // bhkCharacterController::SetVelocityModifier
void ActionInput_ctor(ActionInput* apInput, ActionInput::ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction,
                   TESObjectREFR* apTargetRef, ActionInput::Data aData);   // ActionInput::ActionInput
void ActionInput_dtor(ActionInput* apInput);                            // ActionInput::~ActionInput


extern const void* const BGSActionData_vftable[];   // the vtable an action keeps while its base part is destroyed
extern const void* const TESActionData_vftable[];   // the vtable of an action data object

}

extern "C"
{
// This one writes its result through the buffer the caller passes in rdx, as the game's members do.
NiPoint3A* Actor_GetUnderWaterLocationOnReference(Actor* apActor, NiPoint3A* apPoint);         // Actor::GetUnderWaterLocationOnReference
}

// The reference's equipped-object lookup, returned by value.
class EquippedReference : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR_GetHandle(); // TESObjectREFR::GetHandle
    BGSObjectInstance TESObjectREFR_GetEquippedObject(BIPED_OBJECT aeObject, ENUM_FORM_ID aeFormType) const;   // TESObjectREFR::GetEquippedObject
};


extern "C"
{
extern float fFeetUnderwaterThreshold_uValue_str;     // fFeetUnderwaterDepth: how deep counts as standing in water
extern float fShouldersUnderwaterThreshold_uValue_str;     // fShouldersUnderwaterDepth: how deep counts as swimming depth
extern float fNecksUnderwaterThreshold_uValue_str;     // fNeckUnderwaterDepth: how deep counts as under water
extern float fActorLeaveWaterBreathTimer_uValue_str;     // fLeaveWaterBreathTime: time under water before surfacing makes the actor gasp
extern const char* sSplashParticles_uValue_str;   // sWaterSplashModel
extern const char str_NPCHumanDrowning[];  // "NPCHumanDrowning"
extern const char str_CWaterHumanoid[];  // "CWaterHumanoid"
extern float fSplashScale1_uValue_str;     // fWaterSplashScale
extern float fheight;     // fheight: the swim float height of land creatures
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;        // Pathing::pinstanceS
extern unsigned tls_index;          // the calling thread's slot in the memory manager's thread data
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;             // UI::pinstanceS
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;       // Calendar::pinstanceS
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;           // VATS::pinstanceS
extern Actor* TESObjectREFR_pPlayerRefr;          // the player reference
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;   // BGSSynchronizedAnimationManager::pinstanceS
extern TES* tes_2;            // TES::pinstanceS
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface::pinstanceS
extern const float fBS2HkScaleSC_Actor;     // fBS2HkScaleSC
extern BSFixedString ManualGraphChange;   // ManualGraphChange
extern float appTimer_fDelta;           // the frame's time delta
extern bool NiBlendTransformInterpolator_bsAlwaysBlend;            // whether the next animation update blends everything
}
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern unsigned __int64 pPlayer_2;

// BGSSynchronizedAnimationManager::QInstance
inline BGSSynchronizedAnimationManager* QSynchronizedAnimationManager()
{
    return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
}

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    bool IsActorFollowingEscortingPlayer(Actor* apActor);
    void SetActorDoingPlayerCommand(Actor* apActor);
};

static_assert(sizeof(Actor) == 0x490, "Actor size");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor process pointer");
static_assert(offsetof(Actor, m_uFlags) == 0x2d0, "Actor flags");
static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "Reference cell");
static_assert(offsetof(TESObjectCELL, cCellState) == 0x44, "Cell state");
static_assert(sizeof(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) == 4, "Reference handle");

inline unsigned int& FlagWord(Actor* apActor)
{
    return *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
}

inline bool TestBit(unsigned int auiFlags, int aiBit)
{
    return (auiFlags >> aiBit) & 1;
}

inline void SetBit(unsigned int& aruiFlags, int aiBit, bool abSet)
{
    if (abSet)
        aruiFlags |= 1u << aiBit;
    else
        aruiFlags &= ~(1u << aiBit);
}

// The character controller's current movement state.
inline hknpCharacterState::hknpCharacterStateType GetState(hknpCharacterContext* apContext)
{
    return static_cast<hknpCharacterState::hknpCharacterStateType>(hknpCharacterContext_getState(apContext));
}

enum
{
    ACTOR_IN_WATER_BIT = 18,                 // m_uFlags
    ACTOR_FOLLOWS_PLAYER_SNEAK_BIT = 26,     // m_uFlags
    FLAG_MOUNTED_BIT = 3,                    // uiFlags
    FLAG_PENDING_BASE_STATE_BIT = 6,         // uiFlags
    FLAG_UNDER_WATER_BIT = 31,               // uiFlags
    MORE_FLAG_IN_DIALOGUE_BIT = 3,           // uiMoreFlags
    MORE_FLAG_ON_WATER_NAVMESH_BIT = 11,     // uiMoreFlags
    MORE_FLAG_SCENE_ACTION_BIT = 14,         // uiMoreFlags
    MOVE_MODE_SWIMMING = 0x400,
    FORM_ID_WATER_ACTIVATOR = 0x1b,
    FORM_ID_WEAPON = 0x1d,
    BIPED_FORM_ARMOR = 0x22,
    BIPED_FORM_WEAPON = 0x2b,
};

struct XMMatrixRows
{
    __m128 r[4];
};

// DirectX::XMMatrixRotationZ
static inline XMMatrixRows MatrixRotationZ(float afAngle)
{
    float fsin;
    float fcos;
    DirectX::XMScalarSinCos(&fsin, &fcos, afAngle);
    XMMatrixRows M;
    __m128 V = _mm_unpacklo_ps(_mm_set_ss(fcos), _mm_set_ss(fsin));
    M.r[0] = V;
    M.r[1] = _mm_mul_ps(_mm_shuffle_ps(V, V, 0xe1), DirectX_g_XMNegateX);
    M.r[2] = DirectX_g_XMIdentityR2;
    return M;
}

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActor(Actor& arActor, TESActionData& arAction, bool abForce);
}

struct PathingMemoryContext
{
    unsigned int previous;
    PathingMemoryContext() : previous(etMemContextS) { etMemContextS = 0x4a; }
    ~PathingMemoryContext() { etMemContextS = previous; }
};

// Runs the per-frame update of a loaded actor: pending animation actions, sneaking, water, breath and drowning, death,
// combat and weapon state, and the pending change of its animation archetype.
// src: PC_PDB_2019 0x140d7b020
void Actor::Update(float afDelta)
{
    AIProcess* pprocess = this->pCurrentProcess;
    NiAVObject* p3d = ((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this);
    TESObjectCELL* pcell = this->pParentCell;
    if (!p3d || !pcell || pcell->cCellState != TESObjectCELL::CELL_STATE_ATTACHED)
        return;
    if (afDelta >= real_44610000)
    {
        if (pprocess)
            AIProcess_SetForceNextUpdate(pprocess, true);
        return;
    }

    if (TestBit(this->uiFlags, FLAG_PENDING_BASE_STATE_BIT))
    {
        if (this->nLifeState == 7 || this->nLifeState == 8)
        {
            BGSDefaultObjectManager* pdefaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            TESActionData actionData(ActionInput::ACTIONPRIORITY_IMPERATIVE, this,
                          pdefaults->pObjectArray[BGSDefaultObjectManager::ACTION_INSTANT_INITIALIZE_TO_BASE_STATE_SLOT],
                          0, 0.0f);
            actionData.DoIt();
        }
        this->uiFlags &= ~(1u << FLAG_PENDING_BASE_STATE_BIT);
    }

    Actor_SetTrespassing(this);
    if (TestBit(this->uiMoreFlags, MORE_FLAG_IN_DIALOGUE_BIT)
        && !((BGSScene* (__fastcall*)(Actor*))GetVtable(this)[0x2e0 / 8])(this))
        ((void (__fastcall*)(Actor*, bool))GetVtable(this)[0x6f0 / 8])(this, false);
    Actor_UpdateSprinting(this);

    bhkCharacterController* pcontroller;
    if (this->pCurrentProcess)
    {
        pcontroller = AIProcess_GetCharController(this->pCurrentProcess);
        if (pcontroller)
        {
            if (this != reinterpret_cast<PlayerCharacter*>(pPlayer_2))
            {
                NiPoint3 cameraPos;
                PlayerCamera_GetCameraPosition(reinterpret_cast<PlayerCamera*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera), &cameraPos, true);
                bhkCharacterController_UpdateLODDistance(pcontroller, &cameraPos, p3d);
            }
            if (Actor_IsStartingMeleeAttack(this) && Actor_IsMovementAnimationDriven(this))
            {
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle = this->hCurrentCombatTarget;
                NiPointer<Actor> sptarget;
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(actorHandle, sptarget);
                unsigned int uigroup;
                if (sptarget)
                {
                    bhkCharacterController* ptargetController = sptarget->pCurrentProcess ? AIProcess_GetCharController(sptarget->pCurrentProcess) : 0;
                    uigroup = (ptargetController ? ptargetController->bhkNPCollisionObject_GetCollisionFilterInfo() : CFilter()).GetSystemGroup();
                }
                else
                {
                    uigroup = 0;
                }
                pcontroller->SetStickyCollisionGroup(uigroup);
            }
            else
            {
                pcontroller->ClearStickyCollisions();
            }
        }
    }
    else
    {
        pcontroller = 0;
    }

    if (this->pCurrentProcess)
    {
        if (TestBit(this->uiMoreFlags, MORE_FLAG_SCENE_ACTION_BIT))
        {
            BGSScene* pscene = ((BGSScene* (__fastcall*)(Actor*))GetVtable(this)[0x2e0 / 8])(this);
            if (pscene)
                pscene->EvaluateOutsideActorAction(this, ACTOR_ACTION_UPDATE, true);
            this->uiMoreFlags &= ~(1u << MORE_FLAG_SCENE_ACTION_BIT);
        }
        AIProcess_TryReserveProjectileClones(this->pCurrentProcess);
        if (((SIT_SLEEP_STATE (__fastcall*)(ActorState*))GetVtable(static_cast<ActorState*>(this))[0x120 / 8])(this)
                != SIT_SLEEP_STATE_SLEEPING
            && this->nLifeState != 3)
        {
            if (!((bool (__fastcall*)(Actor*, bool))GetVtable(this)[0x600 / 8])(this, false))
                AIProcess_OpenEyes(this->pCurrentProcess, this);
        }
        else
        {
            AIProcess_CloseEyes(this->pCurrentProcess, this);
        }

        VATS* pvats = BSTSingletonSDMBase_pinstanceS_VATS;
        if (pvats->eMode == 1 && this == pvats->spVATSTarget)
        {
            float fframeDelta = appTimer_fDelta;
            AIProcess_UpdateDeferredHideDismemberedLimbs(this->pCurrentProcess, this, pvats->GetUpdateMult(this) * fframeDelta);
        }
        else
        {
            AIProcess_UpdateDeferredHideDismemberedLimbs(this->pCurrentProcess, this, appTimer_fDelta);
        }
    }

    if (this != reinterpret_cast<PlayerCharacter*>(pPlayer_2) && !Actor_IsInActiveCombat(this))
    {
        if (this->pCurrentProcess)
            AIProcess_GetPackageThatIsRunning_2(this->pCurrentProcess);
        bool bshouldSneak = false;
        ActorPackage* ppackage = AIProcess_GetActorPackageThatIsRunning(this->pCurrentProcess);
        // The flag is read as a bool, as ActorState's bit getters return it (GetTalkingToPlayer, src: PC_PDB_2019 0x140deb800).
        if (static_cast<bool>(this->bForceSneak) || (ppackage && TestBit(ppackage->iModifiedPackageFlag, 17))
            || (TestBit(FlagWord(this), ACTOR_FOLLOWS_PLAYER_SNEAK_BIT)
                && Actor_IsSneaking(reinterpret_cast<PlayerCharacter*>(pPlayer_2))
                && reinterpret_cast<PlayerCharacter*>(pPlayer_2)->IsActorFollowingEscortingPlayer(this)))
            bshouldSneak = true;
        if (bshouldSneak != Actor_IsSneaking(this))
        {
            BGSDefaultObjectManager* pdefaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, pdefaults->pObjectArray[BGSDefaultObjectManager::ACTION_SNEAK_SLOT], 0, 0.0f);
            actionData.DoIt();
        }
    }

    NiBlendTransformInterpolator_bsAlwaysBlend = false;
    if (pcontroller && !BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->IsMenuMode()
        && !((bool (__fastcall*)(Actor*, bool))GetVtable(this)[0x600 / 8])(this, true)
        && (this != TESObjectREFR_pPlayerRefr || !PlayerCamera_IsInFurnitureMode(reinterpret_cast<PlayerCamera*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera))))
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcollidedWater;
        __declspec(align(16)) NiPoint3A arPoint;   // NiPoint3A is 16-byte aligned in the engine (the shared header omits it)
        float fdepth = Actor_IsPointDeepUnderWater(this, Actor_GetUnderWaterLocationOnReference(this, &arPoint), pcell, &hcollidedWater);
        bool bfeetInWater = fdepth >= fFeetUnderwaterThreshold_uValue_str;
        bool bshouldersInWater = fdepth >= fShouldersUnderwaterThreshold_uValue_str;
        bool bneckInWater = fdepth >= fNecksUnderwaterThreshold_uValue_str;
        float fbreathTime = GamePlayFormulas_SwimBreathTime(this);
        bool benteredWater = !TestBit(FlagWord(this), ACTOR_IN_WATER_BIT) && bfeetInWater;
        bool bleftWater = TestBit(FlagWord(this), ACTOR_IN_WATER_BIT) && !bfeetInWater;
        bool binPowerArmor = PowerArmor_QActorInPowerArmor(this);
        if ((!TESObjectREFR_HasInteraction(this) && !TestBit(this->uiFlags, FLAG_MOUNTED_BIT)) || (TESObjectREFR_HasInteraction(this) && !Actor_IsPassengerOnMount(this)) || bleftWater)
        {
            if (((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this)
                && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_USER_STATE_0)
                pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_USER_STATE_0;
            SetBit(pcontroller->uiFlags, 23, bshouldersInWater);

            bool bwasUnderWater = TestBit(this->uiFlags, FLAG_UNDER_WATER_BIT);
            if (this == TESObjectREFR_pPlayerRefr && !bwasUnderWater && bneckInWater)
            {
                TESObjectREFR_Events_SendOnPlayerSwimming();
                reinterpret_cast<PlayerCharacter*>(pPlayer_2)->SetActorDoingPlayerCommand(0);
            }
            SetBit(FlagWord(this), ACTOR_IN_WATER_BIT, bfeetInWater);
            SetBit(this->uiFlags, FLAG_UNDER_WATER_BIT, bneckInWater);

            bool bonWaterNavmesh = false;

            if (pprocess && pprocess->ucProcessLevel <= 1)
            {
                {
                    // The calling thread's memory context while the pathing location is built and read.
                    PathingMemoryContext context;
                    BSPathingLocation actorLocation;

                    Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &actorLocation, this);
                    {
                        RefPointer<BSNavmesh> spmesh;
                        unsigned short triangle;
                        BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&actorLocation, &spmesh.pObject, &triangle);
                        BSNavmesh* pmesh = spmesh.pObject;
                        if (pmesh)
                        {
                            const BSNavmeshTriangle* ptriangle = pmesh->GetTriangle(triangle);
                            if (ptriangle)
                                bonWaterNavmesh = (ptriangle->ucFlags >> 2) & 1;
                        }
                    }
                    BSPathingLocation_dtor(&actorLocation);


                }
            }
            if (bonWaterNavmesh)
                this->uiMoreFlags |= 1u << MORE_FLAG_ON_WATER_NAVMESH_BIT;
            else
                this->uiMoreFlags &= ~(1u << MORE_FLAG_ON_WATER_NAVMESH_BIT);

            if (benteredWater || bleftWater)
            {
                TESWaterForm* pwaterType = this->pLoadedData ? this->pLoadedData->pCurrentWaterType : 0;
                if (!pwaterType)
                {
                    {
                        NiPointer<TESObjectREFR> spwater;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hcollidedWater, spwater);
                        if (spwater && spwater->IsWater())
                        {
                            TESBoundObject* pbase = spwater->data.pObjectReference;
                            if (pbase && pbase->cFormType == FORM_ID_WATER_ACTIVATOR)
                                pwaterType = ((TESWaterForm* (__fastcall*)(TESBoundObject*))GetVtable(pbase)[0x258 / 8])(pbase);
                        }
                    }
                    if (!pwaterType)
                        pwaterType = TESObjectCELL_GetWaterType(pcell);
                }
                if (pwaterType)
                {
                    if (benteredWater)
                        Actor_AddSpell(this, pwaterType->pContactSpell);
                    else if (bleftWater)
                        Actor_RemoveSpell(this, pwaterType->pContactSpell);
                }
            }

            if (bwasUnderWater)
            {
                if (!bneckInWater)
                {
                    if (fActorLeaveWaterBreathTimer_uValue_str <= this->fUnderWaterTimer && !Actor_BreathesUnderwater(this))
                        Actor_HeavyBreath(this, DIALOGUE_SUBTYPE_LEAVE_WATER_BREATH, true);
                    this->fUnderWaterTimer = 0.0f;
                    this->uiFlags &= ~(1u << FLAG_UNDER_WATER_BIT);
                }
                else
                {
                    this->fUnderWaterTimer = appTimer_fDelta + this->fUnderWaterTimer;
                }
            }
            else
            {
                this->fUnderWaterTimer = 0.0f;
            }

            bool bcanBreathe;
            if (fdepth <= 0.0f)
                bcanBreathe = Actor_BreathesAboveWater(this);
            else
                bcanBreathe = !bneckInWater
                    || ((bool (__fastcall*)(MagicTarget*))GetVtable(static_cast<MagicTarget*>(this))[0x20 / 8])(this)
                    || Actor_BreathesUnderwater(this);
            if (bcanBreathe)
            {
                AIProcess_SetBreathTimer(this->pCurrentProcess, fbreathTime);
            }
            else
            {
                float fbreath = AIProcess_GetBreathTimer(this->pCurrentProcess) - appTimer_fDelta;
                if (fbreath < 0.0f && this == TESObjectREFR_pPlayerRefr)
                {
                    // The player is out of breath: drowning damage, the drowning sound and a pain reaction.
                    ActorValueInfo* phealth = BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH;
                    float fdelta = appTimer_fDelta;
                    float fhealth = this->GetBaseActorValue(*phealth);
                    Actor_DoDamage(this, GamePlayFormulas::SwimBreathDamage(static_cast<int>(fhealth)) * fdelta, 0);
                    BSSoundHandle actorHandle;
                    ExtraDataList_GetSound(this->spExtraList.pPtr, &actorHandle);
                    if (!BSSoundHandle_IsValid(&actorHandle))
                    {
                        BSSoundHandle soundHand;
                        BGSSoundDescriptorForm* pdescriptor = BGSAudio_GetSoundDescriptor_char(str_NPCHumanDrowning);
                        if (pdescriptor)
                        {
                            bool bhas3D;
                            float fdistance;
                            if (((NiAVObject* (__fastcall*)(Actor*, bool))GetVtable(this)[0x458 / 8])(this, false))
                            {
                                bhas3D = true;
                                fdistance = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &this->data.Location);
                            }
                            else
                            {
                                bhas3D = false;
                                fdistance = 0.0f;
                            }
                            BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &soundHand, pdescriptor, fdistance, 0x11, 0);
                            if (bhas3D)
                                BSSoundHandle_SetObjectToFollow(&soundHand, ((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this));
                            BSSoundHandle_Play(&soundHand);
                        }
                        actorHandle = soundHand;
                        ExtraDataList_SetSound(this->spExtraList.pPtr, &actorHandle);
                    }
                    TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface_pInstance, this, false, true);
                    fbreath = 0.0f;
                }
                else
                {
                    if (fbreath < 0.0f)
                        fbreath = 0.0f;
                    else if (fbreath > fbreathTime)
                        fbreath = fbreathTime;
                    // Head for the surface while the breath left still covers the way up.
                    float fwalkSpeed = Actor_GetWalkSpeed(this);
                    if (fbreath < (TESObjectREFR_GetRelevantWaterHeight(this) - this->data.Location.z) / fwalkSpeed * 1.5f + 1.0f
                        && !Actor_SwimsOnly(this) && !Actor_IsSurfacing(this))
                        Actor_InitiateSurfacePackage(this);
                }
                AIProcess_SetBreathTimer(this->pCurrentProcess, fbreath);
            }

            if (((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this))
            {
                pcontroller->fSwimFloatHeight = 0.1f;
                if (GetState(&pcontroller->Context) == hknpCharacterState::HK_CHARACTER_SWIMMING
                    && -FLT_MAX == this->pLoadedData->fRelevantWaterHeight)
                {
                    if (this->pParentCell)
                        TESObjectCELL_GetWaterHeight(this->pParentCell, &this->data.Location, &this->pLoadedData->fRelevantWaterHeight, 0);
                    else
                        this->pLoadedData->fRelevantWaterHeight = TES_GetWaterHeight(tes_2, &this->data.Location);
                }
            }

            bool bcanSwim = false;
            if (!((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this))
            {
                ActorValueInfo* pwaterWalking = BSTSingletonImplicit_ActorValue_QInstance()->pWATER_WALKING;
                bcanSwim = ((float (__fastcall*)(ActorValueOwner*, ActorValueInfo*))GetVtable(static_cast<ActorValueOwner*>(this))[0x8 / 8])(
                    this, pwaterWalking) != 0.0f;
            }
            if (bcanSwim)
            {
                hknpCharacterContext* pcontext = &pcontroller->Context;
                pcontroller->fSwimFloatHeight = 0.1f;
                if (GetState(pcontext) == hknpCharacterState::HK_CHARACTER_SWIMMING && -FLT_MAX == this->pLoadedData->fRelevantWaterHeight)
                {
                    if (this->pParentCell)
                        TESObjectCELL_GetWaterHeight(this->pParentCell, &this->data.Location, &this->pLoadedData->fRelevantWaterHeight, 0);
                    else
                        this->pLoadedData->fRelevantWaterHeight = TES_GetWaterHeight(tes_2, &this->data.Location);
                }
                if (Actor_SetSwimming(this, bshouldersInWater))
                {
                    if (GetState(pcontext) == hknpCharacterState::HK_CHARACTER_SWIMMING && !bfeetInWater)
                    {
                        pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
                        this->pLoadedData->fRelevantWaterHeight = -FLT_MAX;
                    }
                    else if (GetState(pcontext) != hknpCharacterState::HK_CHARACTER_SWIMMING && bfeetInWater
                        && 1.0f > pcontroller->fVerticalVelocity)
                    {
                        if (TESObjectREFR_GetRelevantWaterHeight(this) == -FLT_MAX)
                        {
                            if (this->pParentCell)
                                TESObjectCELL_GetWaterHeight(this->pParentCell, &this->data.Location, &this->pLoadedData->fRelevantWaterHeight, 0);
                            else
                                this->pLoadedData->fRelevantWaterHeight = TES_GetWaterHeight(tes_2, &this->data.Location);
                        }
                        if (!binPowerArmor)
                            pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_SWIMMING;
                    }
                    if (GetState(pcontext) == hknpCharacterState::HK_CHARACTER_SWIMMING && 0.01f > pcontroller->fVelocityTime && bfeetInWater
                        && !bshouldersInWater)
                    {
                        // Wading: push the controller up or down towards the height it floats at.
                        float fcenter = pcontroller->fCenterOffset;
                        __declspec(align(16)) NiPoint3A hkpos;
                        pcontroller->GetPositionImpl(hkpos, false);
                        float foffset = fcenter * 0.1f * pcontroller->fScale + (hkpos.z - fcenter)
                            - (pcontroller->fWaterHeight - 5.0f) * fBS2HkScaleSC_Actor;
                        if (foffset < 0.1f)
                        {
                            __declspec(align(16)) NiPoint3A arUp;
                            arUp.x = 0.0f;
                            arUp.y = 0.0f;
                            arUp.z = 5.0f;
                            bhkCharacterController_SetVelocityModifier(pcontroller, &arUp, 1.0f);
                        }
                        else if (foffset > 0.1f)
                        {
                            __declspec(align(16)) NiPoint3A arDown;
                            arDown.x = 0.0f;
                            arDown.y = 0.0f;
                            arDown.z = -5.0f;
                            bhkCharacterController_SetVelocityModifier(pcontroller, &arDown, 1.0f);
                        }
                    }
                }
            }
            else
            {
                if (!((bool (__fastcall*)(Actor*))GetVtable(this)[0x470 / 8])(this))
                    pcontroller->fSwimFloatHeight = fheight;
                else
                    pcontroller->fSwimFloatHeight = 1.6f;

                if (!((bool (__fastcall*)(Actor*))GetVtable(this)[0x2d0 / 8])(this) && bshouldersInWater)
                {
                    if (!ActorState_DoGetMoveModeBits(this, MOVE_MODE_SWIMMING))
                    {
                        Actor_SetSwimming(this, true);
                        if (!binPowerArmor)
                            pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_SWIMMING;
                        EnterWaterItemLambda lambda = { this };
                        AIProcess_ForEachEquippedItem_lambda_5ce2c1dc(this->pCurrentProcess, BIPED_FORM_ARMOR, lambda);
                    }
                    else
                    {
                        if (!binPowerArmor && GetState(&pcontroller->Context) == hknpCharacterState::HK_CHARACTER_ON_GROUND)
                            pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_SWIMMING;
                    }
                    pcontroller->fFallStartHeight = 0.0f;
                }
                else if (!ActorState_DoGetMoveModeBits(this, MOVE_MODE_SWIMMING)
                    && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_SWIMMING)
                {
                    if (benteredWater && 0.5f < pcontroller->fFallTime && pcontroller->fVerticalVelocity < -1.0f)
                    {
                        // A fall into water: the splash sound, louder for a faster fall, and the splash itself.
                        float fvolume = 1.0f;
                        if (pcontroller->fVerticalVelocity > -50.0f)
                            fvolume = pcontroller->fVerticalVelocity * -1.0f * 0.02f;
                        if (((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this))
                        {
                            const NiPoint3& rlocation = this->data.Location;
                            float fdistance = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &rlocation);
                            BSSoundHandle soundHand;
                            BSAudioManager_GetSoundHandleByName(BSAudioManager_QInstance(), &soundHand, str_CWaterHumanoid, fdistance, 0x11, 0);
                            if (!BSSoundHandle_IsPlaying(&soundHand))
                            {
                                BSSoundHandle_SetPosition(&soundHand, &rlocation);
                                BSSoundHandle_SetVolume(&soundHand, powf_2(fvolume, 3.0f));
                                BSSoundHandle_Play(&soundHand);
                                if (TESObjectCELL_GetWaterType(pcell)
                                    && !TESObjectCELL_GetWaterType(pcell)->GetDangerous())
                                {
                                    NiPoint3 location;
                                    location = rlocation;
                                    location.z = TESObjectREFR_GetRelevantWaterHeight(this);
                                    NiMatrix3 rotation;
                                    XMMatrixRows M = MatrixRotationZ(-BSRandom_FloatTwoPi());
                                    _mm_store_ps(rotation.m_pEntry[0].m_pt, M.r[0]);
                                    _mm_store_ps(rotation.m_pEntry[1].m_pt, M.r[1]);
                                    _mm_store_ps(rotation.m_pEntry[2].m_pt, M.r[2]);
                                    BSTempEffectParticle_Spawn_NiMatrix3(pcell, 1.0f, sSplashParticles_uValue_str, &rotation, &location, fSplashScale1_uValue_str, 1, 0);
                                    BGSWaterCollisionManager_PlaySplashEffects(((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this)->fWorldBoundRadius,
                                                  &rlocation);
                                }
                            }
                        }
                    }
                }
                else if (!TestBit(pcontroller->uiFlags, 8) && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_IN_AIR)
                {
                    if (!bfeetInWater)
                        pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_IN_AIR;
                }
                else
                {
                    if (Actor_SetSwimming(this, false) && GetState(&pcontroller->Context) != hknpCharacterState::HK_CHARACTER_IN_AIR)
                        pcontroller->eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
                    LeaveWaterItemLambda lambda = { this };
                    AIProcess_ForEachEquippedItem_lambda_67fe10fa(this->pCurrentProcess, BIPED_FORM_ARMOR, lambda);
                    bool bweaponEquipped = this->pCurrentProcess && this->pInventoryList
                        && static_cast<EquippedReference*>(static_cast<TESObjectREFR*>(this))->TESObjectREFR_GetEquippedObject(
                               static_cast<BIPED_OBJECT>(this->pRace->eWeaponBipedObject), static_cast<ENUM_FORM_ID>(FORM_ID_WEAPON)).pObject;
                    if (bweaponEquipped)
                        AIProcess_Set3DUpdateFlag(this->pCurrentProcess, RESET_3D_MODEL);
                }
            }
        }
    }

    if (this->nLifeState == 1)
    {
        float felapsed = this->pCurrentProcess->fHourLastProcessed;
        float fhour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
        if (fhour < felapsed)
            felapsed = felapsed + 23.0f - fhour;
        else
            felapsed = fhour - felapsed;
        bool bdiedRecently = BSTSingletonSDMBase_pinstanceS_Calendar->GetTimeScale() * 0.0025f > felapsed;
        NiAVObject* pbody = ((NiAVObject* (__fastcall*)(Actor*))GetVtable(this)[0x460 / 8])(this);
        if (pbody && pbody->IsNode())
            Actor_ClearPath(this);
        if (this->pCurrentProcess && !BSSoundHandle_IsValid(AIProcess_GetSoundHandle(this->pCurrentProcess, ACTOR_SOUND_HANDLE_VOICE)))
            AIProcess_CloseEyes(this->pCurrentProcess, this);
        if (!bdiedRecently || !this->pCurrentProcess || !AIProcess_DidFaceChangeLastUpdate(this->pCurrentProcess, this))
            TESForm_SetHavokDeath(this, true);
    }
    else if (((bool (__fastcall*)(Actor*, bool))GetVtable(this)[0x600 / 8])(this, false))
    {
        if (AIProcess_GetGreetingTimer(this->pCurrentProcess) == FLT_MAX)
            AIProcess_SetGreetingTimer(this->pCurrentProcess, 0.0f);
        float fdelta = appTimer_fDelta;
        AIProcess_SetGreetingTimer(this->pCurrentProcess, AIProcess_GetGreetingTimer(this->pCurrentProcess) - fdelta);
    }

    Actor_UpdateCombatData(this);
    Actor_UpdateWeaponState(this);
    if (pprocess)
    {
        AIProcess_UpdateGunState(pprocess, this);
        EquippedWeaponResult result = EquippedWeaponResult();
        EquippedWeaponLambda lambda = { &result };
        EquippedWeaponItemLambda itemLambda = { &lambda };
        AIProcess_ForEachEquippedItem_lambda_6c638dbb(pprocess, BIPED_FORM_WEAPON, itemLambda);
        if (AIProcess_GetQueuedModifyInitialAnimationPose(pprocess) && AIProcess_AreInitialSubGraphsLoaded(pprocess, this, IO_TASK_PRIORITY_HIGH))
            ((void (__fastcall*)(IAnimationGraphManagerHolder*, bool))GetVtable(static_cast<IAnimationGraphManagerHolder*>(this))[0x18 / 8])(
                this, false);
    }

    if (this->pCurrentProcess && AIProcess_IsDefaultSubgraphFinishedLoading(this->pCurrentProcess, this))
    {
        AIProcess_ClearUnusedDefaultAnimationSet(this->pCurrentProcess, this);
        bool bmanualGraphChange = false;
        int iWeaponState = this->nWeaponState;
        if (iWeaponState < 3 && this->nInteractingState == 0 && !Actor_ShouldBeRagdolled(this)
            && !QSynchronizedAnimationManager()->IsReferenceInSynchronizedScene(static_cast<EquippedReference*>(static_cast<TESObjectREFR*>(this))->TESObjectREFR_GetHandle())
            && (!
            ((bool (__fastcall*)(IAnimationGraphManagerHolder*, const BSFixedString*, bool*))GetVtable(
                 static_cast<IAnimationGraphManagerHolder*>(this))[0xa8 / 8])(this,
                                                                               &ManualGraphChange, &bmanualGraphChange)
            || !bmanualGraphChange))
        {
            ArchetypePendingChangeType etype = static_cast<ArchetypePendingChangeType>(AIProcess_GetArchetypeChangeType(this->pCurrentProcess));
            if (etype != ARCHETYPE_CHANGE_NONE)
            {
                BGSAction* paction = etype == ARCHETYPE_CHANGE_ARCHETYPE ? AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor() : AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype();
                bool bfailed;
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, paction, 0, 0.0f);
                    bfailed = !BGSAnimationSystemUtils::RunActionOnActor(*this, actionData, true);
                }
                if (bfailed)
                {
                    TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), 0, 0.0f);
                    actionData.DoIt();
                }
            }
        }
        ArchetypePendingChangeType enext = ARCHETYPE_CHANGE_NONE;
        AIProcess_SetArchetypeChangeType(this->pCurrentProcess, enext);
    }

    Actor_PollItemEquip(this, AIProcess_IsItemEquipQueued(this->pCurrentProcess));
}

