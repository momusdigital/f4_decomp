#include "f4_common.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSSoundHandle.h"
#include "NiAVObject.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "NiPointer.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"

class Actor;
class ActorMagicCaster;
class BGSVoiceType;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class NiNode;
class SpellItem;
class TBO_InstanceData;
class TESFaction;
class TESPackage;
class TESWaterForm;
struct ActorCPMEvent;
class BSTransformDeltaEvent;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
enum COMMAND_REFUSAL_TYPE {};
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

namespace MagicSystem
{
    // src: PC_PDB_2019 0x140e13a30
    enum CastingSource
    {
        LEFT_HAND = 0,
        RIGHT_HAND = 1,
        OTHER = 2,
        INSTANT = 3,
        CASTING_SOURCE_COUNT = 4
    };

    // src: PC_PDB_2019 0x140e13a30
    enum SpellType
    {
        SPELL = 0,
        DISEASE = 1,
        POWER = 2,
        LESSER_POWER = 3,
        ABILITY = 4,
        POISON = 5,
        ENCHANTMENT = 6,
        POTION = 7,
        WORTCRAFT = 8,
        LEVELED_SPELL = 9,
        ADDICTION = 10,
        VOICE_POWER = 11,
        STAFF_ENCHANTMENT = 12,
        SCROLL = 13,
        SPELL_TYPE_COUNT = 14
    };

    enum CannotCastReason {};
}


// src: PC_PDB_2019 0x1402f7b50
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(reinterpret_cast<long*>(&pData->uiRefCount)) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// src: PC_PDB_2019 0x140560d00
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        CAN_DUAL_CAST_SPELL = 0x4b
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// src: PC_PDB_2019 0x140e13a30
class TESObject : public TESForm
{
public:
    virtual ~TESObject();
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d, bool abClone3d);
    virtual void UnClone3D(TESObjectREFR* apRequester);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x140e13a30
class TESBoundObject : public TESObject
{
public:
    virtual ~TESBoundObject();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apBaseData) const;
    virtual const TBO_InstanceData* GetBaseInstanceData() const;
    virtual bool GetAttachedMarkersVisible(NiAVObject* apRoot) const;
    virtual void SetAttachedMarkersVisible(NiAVObject* apRoot, bool abVisible);
    virtual bool QSupportsCountPerInstance() const;
    virtual void SetObjectVoiceType(BGSVoiceType* apVoiceType);
    virtual BGSVoiceType* GetObjectVoiceType() const;
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString& arTag) const;
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    virtual bool ReplaceModel(const char* pfilename);
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apTargetRef, float afMoralityMult) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR* apContainer);
    virtual void OnRemove3D(NiAVObject* apRoot);
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
};

// src: PC_PDB_2019 0x140e13a30
class MagicItem : public TESBoundObject
{
public:
    virtual ~MagicItem();
    virtual MagicSystem::SpellType GetSpellType() const = 0;
};

// src: PC_PDB_2019 0x140c62d90
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
                                    bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor* apCaster);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool abInterrupt);
    virtual void SpellCast(bool abSpellCast, unsigned int auiCastMode, MagicItem* apSpell);
    virtual bool CheckCast(MagicItem* apSpell, bool abAllowSound, float* pfpCastTime, MagicSystem::CannotCastReason* peCannotCastReason,
                           bool abAllowDesignTimeChecks);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor** appCasterActor) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem* apSpell);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;
    MagicItem* pCurrentSpell;
};

// src: PC_PDB_2019 0x140c52420
class ActorMagicCaster : public MagicCaster
{
};

// src: PC_PDB_2019 0x140e13a30
class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent>
{
public:
    bool GetCanDualCast();

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    ACTOR_CRITICAL_STAGE eCriticalStage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    AITimeStamp fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
};

// src: PC_PDB_2019 0x145aa4388
class PlayerCharacter : public Actor
{
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern NiPointer<PlayerCharacter> pPlayer;

// src: PC_PDB_2019 0x140e13a30
bool Actor::GetCanDualCast()
{
    bool bResult = false;
    MagicItem* pSpell = pSelectedSpell[MagicSystem::LEFT_HAND];
    if (pSpell)
    {
        unsigned char uiCasterMask = 0;
        bool bNoCaster = true;
        for (unsigned int uiCaster = 0; uiCaster < MagicSystem::CASTING_SOURCE_COUNT && bNoCaster; ++uiCaster)
        {
            ActorMagicCaster* pCaster = pMagicCastersA[uiCaster];
            if (pCaster)
            {
                MagicSystem::CastingSource eSource = pCaster->GetCastingSource();
                if (pCaster->pCurrentSpell)
                    uiCasterMask |= 1 << eSource;
            }
            bNoCaster = uiCasterMask == 0;
        }
        if (uiCasterMask == 0 && pSpell == pSelectedSpell[MagicSystem::RIGHT_HAND] && pSpell->GetSpellType() == MagicSystem::SPELL)
        {
            if (this == TESObjectREFR_pPlayerRefr)
            {
                float fok = 0.0f;
                BGSObjectInstance instance(pSpell, 0);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::CAN_DUAL_CAST_SPELL, pPlayer, &instance, &fok);
                bResult = (fok != 0.0f);
            }
            else
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
