// Source: disassembly of 0x140da8700 + shared headers (Actor.h and TESObjectREFR.h includes); layouts of TESObjectREFR and
// Actor copied from TESObjectREFR.h and Actor.h (flag-only, Q5 debt); AIProcess, ActorPackage, AITimer, BGSLocation,
// TESFullName, BGSLocalizedString, BSFixedStringCS, BGSKeywordForm, BGSEncounterZone and ENCOUNTER_ZONE_DATA from the
// PC_PDB_2019 class layouts (library pdb_class); callees by their map names.
#include "f4_common.h"
#include "AITimer.h"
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
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "shared/BGSLocalizedString.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/ActorPackageData.h"
#include "types/BGSListForm.h"
#include "types/BGSMusicType.h"
#include "types/BGSLocationRefType.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSKeywordForm.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BipedAnim.h"
#include "types/CachedValues.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BSStringPool {
    class Entry;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
struct ActorCPMEvent;
class BGSLocation;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class BGSEncounterZone;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ObjectstoAcquire;
class TESBoundObject;
class OverrideData;
class QueuedPromoteLocationReferencesTask;
struct SpecialRefData;
struct UniqueNPCData;
template<class T0, class T1> struct BSTTuple;






// src: PC_PDB_2019 TESFullName (0x10)
class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;   // 0x8
};



// src: PC_PDB_2019 BGSLocation (fields up to the last one used)
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct KEYWORD_DATA {   // src: PC_PDB_2019 BGSLocation::KEYWORD_DATA
        BGSKeyword* pKeyword;   // 0x0
        float fData;   // 0x8
    };
    BGSLocation* pParentLoc;   // 0x50
    TESFaction* pUnreportedCrimeFaction;   // 0x58
    BGSMusicType* pMusicType;   // 0x60
    BGSEncounterZone* pZone;   // 0x68
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hWorldLocMarker;   // 0x70
    float fWorldLocRadius;   // 0x74
    float fActorFadeMult;   // 0x78
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hHorseLocMarker;   // 0x7c
    BSTArray<SpecialRefData,BSTArrayHeapAllocator> SpecialRefsA;   // 0x80
    BSTArray<UniqueNPCData,BSTArrayHeapAllocator> UniqueNPCsA;   // 0x98
    OverrideData* pOverrideData;   // 0xb0
    BSTArray<unsigned int,BSTArrayHeapAllocator> NewUnloadedRefsA;   // 0xb8
    BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator> NewSpecialRefsA;   // 0xd0
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;   // 0xe8
    BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> PromotedRefsArray;   // 0xf0
    volatile int iLoadedCount;   // 0x108  src: PC_PDB_2019 BGSLocation::iLoadedCount volatile
    unsigned int uiFileOffset;   // 0x10c
    BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator> KeywordDataA;   // 0x110
    BSSpinLock LocLoadedLock;   // 0x128
    unsigned int uiLastChecked;   // 0x130
    bool bCleared;   // 0x134
};

// src: PC_PDB_2019 ENCOUNTER_ZONE_DATA (fields up to the last one used)
struct ENCOUNTER_ZONE_DATA {
    TESForm* pZoneOwner;   // 0x0
    BGSLocation* pLocation;   // 0x8
    char iOwnerRank;   // 0x10
    unsigned char cMinLevel;   // 0x11
    char cFlags;   // 0x12
};

// src: PC_PDB_2019 BGSEncounterZone (fields up to the last one used)
class BGSEncounterZone : public TESForm {
public:
    ENCOUNTER_ZONE_DATA Data;   // 0x20
};

// src: PC_PDB_2019 TESObjectCELL (map name)
class TESObjectCELL {
public:
    static bool CheckShouldReset(unsigned int auiLastSeen, unsigned int auiCurrent, bool abCleared);   // src: reasoned parameter names
};

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool HasNonStartsEnabledAlias() const;   // src: PC_PDB_2019 (map)
    BGSEncounterZone* GetEncounterZone() const;   // src: PC_PDB_2019 (map)

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};


// game/ai/actor.h:552 (flag-only copy of Actor.h, fields up to the last one used)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool ShouldReset(unsigned int auiCurrent, bool abIgnoreProcess) const;   // src: reasoned parameter names
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }   // src: reasoned (inlined level read, -1 without a process; disasm 0x140da8700)

    NiTFlags<unsigned int, Actor> m_uFlags;   // 0x2d0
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
};

// src: PC_PDB_2019 0x140da8700
bool Actor::ShouldReset(unsigned int auiCurrentTime, bool abAllowHigh) const {
    bool bResult = false;
    if (abAllowHigh || GetProcessLevel() > 1) {
        if (!((unsigned char)(sInGameFormFlags >> 7) & 1) && !HasNonStartsEnabledAlias() && !((unsigned char)(uiMoreFlags >> 12) & 1)) {   // Q14: byte-truncated shifts, as the disassembly reads them
            BGSEncounterZone* pZone = GetEncounterZone();
            if (!pZone || !(pZone->Data.cFlags & 1))
                bResult = TESObjectCELL::CheckShouldReset(auiCurrentTime, iLastSeenTime, pEditorLocation ? pEditorLocation->bCleared : false);
        }
    }
    return bResult;
}
