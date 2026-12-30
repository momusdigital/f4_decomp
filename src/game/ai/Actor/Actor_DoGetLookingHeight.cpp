// Actor::DoGetLookingHeight (IMovementState slot 16): the full stance, built by the inlined Actor::GetFullStance, gives the
// stance-location height; when that is not positive, the process's stance height or the actor's height is used, scaled by
// the looking-height multiplier setting.
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BSAnimationGraphEvent.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BShkbAnimationGraph.h"
#include "NiAVObject.h"

// src: PC_PDB_2019 0x140dc3450 (function name and parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class ActorValueInfo;
class BGSInventoryList;
class TESObjectCELL;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct ActorCPMEvent;
struct BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

// src: PDB 1.10.155 (enumeration ACTOR_STANCE_LOCATION, the enumerator used here)
enum ACTOR_STANCE_LOCATION
{
    STANCE_LOCATION_DIRECT_AT = 2
};

// src: PDB 1.10.155 (enumeration ACTOR_STANCE, the enumerators used here)
enum ACTOR_STANCE
{
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_HIGH = 5
};

// src: PDB 1.10.155 (enumeration ACTOR_STANCE_MODIFIER)
enum ACTOR_STANCE_MODIFIER
{
    STANCE_MODIFIER_NONE = 0,
    STANCE_MODIFIER_SIGHTED = 1
};

// src: PDB 1.10.155 (enumeration GUN_STATE, the enumerators used here)
enum GUN_STATE
{
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING_SIGHTED = 8
};

// src: PDB 1.10.155 (class ActorStance: its members and the three-argument constructor with its parameters)
class ActorStance
{
public:
    ActorStance(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeStanceModifier, bool abMirrored)
        : ucStance(static_cast<unsigned char>(aeStance)), ucStanceModifier(static_cast<unsigned char>(aeStanceModifier)), bMirrored(abMirrored) {}

    unsigned char ucStance;           // 00
    unsigned char ucStanceModifier;   // 01
    bool bMirrored;                   // 02
};

// src: PDB 1.10.155 (class IMovementState: virtual slots 0 to 16, the looking-height slot among them)
class IMovementState
{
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
    virtual float DoGetLookingHeight() const = 0;
};

// src: PDB 1.10.155 (class ActorState: the base and the bit-field members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }
    GUN_STATE QGunState() const { return static_cast<GUN_STATE>(nGunState); }
    bool IsWeaponSighted() const
    {
        return QGunState() == GUN_STATE_SIGHTED || QGunState() == GUN_STATE_FIRING_SIGHTED;
    }
    ACTOR_STANCE_MODIFIER GetStanceModifier() const
    {
        return IsWeaponSighted() ? STANCE_MODIFIER_SIGHTED : STANCE_MODIFIER_NONE;
    }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};




template <class TElement> class BSScrapArray;
template <class T, template <class> class TRef> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// Private stand-in: the PDB's virtual functions with their access labels, and the graph-variable accessor this
// function calls. Visual C++ lays out an overload group in reverse declaration order, so the six GetGraphVariableImpl
// overloads are declared last to first: (unsigned int, bool&) ends up in slot 17.
// src: PDB 1.10.155 (class IAnimationGraphManagerHolder: the virtual functions and labels, the accessor and its parameters)
class IAnimationGraphManagerHolder
{
public:
    bool GetGraphVariable(unsigned int aGraphVarId, bool& arbOut) const
    {
        arbOut = false;
        return GetGraphVariableImpl(aGraphVarId, arbOut);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();

private:
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                             const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
};

class AIProcess
{
public:
    float GetStanceHeight(const ActorStance& arStance) const;
};

// src: PDB 1.10.155 (class TESObjectREFR: the first bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    void* unk060;   // 0x60
    void* pSinksA_pBuffer;   // 0x68
    void* unk070;   // 0x70
    void* unk078;   // 0x78
    void* pPendingRegistersA_pBuffer;   // 0x80
    void* unk088;   // 0x88
    void* unk090;   // 0x90
    void* pPendingUnregistersA_pBuffer;   // 0x98
    void* unk0a0;   // 0xa0
    void* unk0a8;   // 0xa8
    void* unk0b0;   // 0xb0
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    uint32_t unk10c;   // 0x10c
};

// src: PDB 1.10.155 (class Actor: the bases and the fields up to the current process; the full size is 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
protected:
    virtual float DoGetLookingHeight() const;

public:
    // The stance, whether the weapon is sighted, and for cover stances the mirrored graph variable ("IsMirrored", id 0x22).
    ActorStance GetFullStance() const
    {
        const ACTOR_STANCE eStance = GetStance();
        const ACTOR_STANCE_MODIFIER eModifier = (ACTOR_STANCE_MODIFIER)IsWeaponSighted();
        bool bMirrored;
        if (eStance >= STANCE_COVER_VERY_LOW && eStance <= STANCE_COVER_HIGH)
            GetGraphVariable(0x22, bMirrored);
        else
            bMirrored = false;   // Q14: the default on the other path, as the game has it
        return ActorStance(eStance, eModifier, bMirrored);
    }
    float GetStanceLocationHeight(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance) const;
    float GetHeight() const;

    __declspec(align(4)) unsigned char m_uFlags[0x4];   // 0x2d0: NiTFlags<unsigned int> (its argument names a nested type of this class)
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

// the looking-height multiplier setting's stored value (src: PDB 1.10.155)
extern float fActorLookingHeightMult_uValue_str;

// src: PC_PDB_2019 0x140dc3450
float Actor::DoGetLookingHeight() const
{
    const Actor* pSelf = this;   // Q14: the adjusted pointer is kept in a register for the whole function
    const ActorStance stance = pSelf->GetFullStance();
    float fHeight = pSelf->GetStanceLocationHeight(STANCE_LOCATION_DIRECT_AT, stance);
    if (fHeight > 0.0f)
        return fHeight;
    float fResult = 0.0f;
    if (pSelf->pCurrentProcess)
        fResult = pSelf->pCurrentProcess->GetStanceHeight(stance);
    return (fResult != 0.0f ? fResult : pSelf->GetHeight()) * fActorLookingHeightMult_uValue_str;
}
