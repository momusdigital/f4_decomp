#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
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
#include "Setting.h"
#include <math.h>
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"

class HitData;
class NiAVObject;
struct ActorCPMEvent;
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
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template<class T0, int V1> class BSTSmallArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<int V0, int V1> class BSUntypedPointerHandle;

// game/ai/actor.h:552  (size 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    // virtual list not emitted: no vftable symbol for Actor in the symbol map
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
    NiAVObject* GetRoot3D() const;

protected:
    void DoWeaponKillForce(Actor* apAggressor, float afDamage, float afForceMultiplier, NiPoint3 const& arHitDirection, NiPoint3 const& arHitLocation, bool abRanged, HitData const* apHitData);
};

// src: reasoned (field names; the layout is what this function writes: 0, null, 2, 0, 0)
class NiCamera;
class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiUpdateCount;
};

class NiAVObject {
public:
    void UpdateSelected(NiUpdateData& arData);
};


class CombatFormulas {
public:
    static float GetDeathForce(float afDamage, bool abRanged);
};

namespace TESHavokUtilities {
void AddExplosionImpulse(NiAVObject* apRoot, hkVector4f& arImpulse, float afMultiplier, HitData const* const apHitData);
}



extern SettingT<GameSettingCollection> fDeathForceMassBase;
extern SettingT<GameSettingCollection> fDeathForceMassMult;
extern const float fBS2HkScaleSC_Actor_Combat;   // fBS2HkScaleSC

// src: PC_PDB_2019 0x140e074f0
void Actor::DoWeaponKillForce(Actor* apAggressor, float afDamage, float afForceMultiplier, NiPoint3 const& arHitDirection, NiPoint3 const& arHitLocation, bool abRanged, HitData const* apHitData)
{
    NiAVObject* pRoot = GetRoot3D();
    bool bAllowDeathForce = pCurrentProcess ? pCurrentProcess->GetAllowDeathForce() : true;
    if (pRoot && bAllowDeathForce) {
        NiPoint3 hitPoint;
        if (!abRanged && apAggressor) {
            NiPoint3 dir = -arHitDirection;
            float fLength = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            if (fLength > 1e-6f) {
                float fInvLength = 1.0f / fLength;
                dir.x *= fInvLength;
                dir.y *= fInvLength;
                dir.z *= fInvLength;
            } else {
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.0f;
            }
            hitPoint = arHitLocation + dir * 1024.0f;
        } else {
            NiPoint3 dir = -arHitDirection;
            float fLength = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            if (fLength > 1e-6f) {
                float fInvLength = 1.0f / fLength;
                dir.x *= fInvLength;
                dir.y *= fInvLength;
                dir.z *= fInvLength;
            } else {
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.0f;
            }
            hitPoint = arHitLocation + dir * 2048.0f;
        }

        float fMassBase = fDeathForceMassBase.uValue.f;
        ActorValueInfo* pMass = BSTSingletonImplicit<ActorValue>::QInstance().pMASS;
        float fMassMult = fDeathForceMassMult.uValue.f;
        float fMassFactor = 1.0f / (GetActorValue(*pMass) * fMassMult + fMassBase);
        float fForce = CombatFormulas::GetDeathForce(afDamage, abRanged) * afForceMultiplier * fMassFactor;

        NiUpdateData UpdateData = { 0.0f, nullptr, 2, 0, 0 };
        pRoot->UpdateSelected(UpdateData);

        hkVector4f loc;
        loc(0) = hitPoint.x * fBS2HkScaleSC_Actor_Combat;
        loc(1) = hitPoint.y * fBS2HkScaleSC_Actor_Combat;
        loc(2) = hitPoint.z * fBS2HkScaleSC_Actor_Combat;
        loc(3) = 0.0f;
        TESHavokUtilities::AddExplosionImpulse(pRoot, loc, fForce, apHitData);
    }
}
