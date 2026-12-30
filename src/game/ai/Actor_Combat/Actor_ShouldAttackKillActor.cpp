// src: PC_PDB_2019 0x140dfeab0
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/BGSAimModel.h"

class AIProcess;
class Actor;
class ActorValueInfo;
class BGSAttackData;
class BGSAttackDataMap;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSInstanceNamingRules;
class BGSInventoryList;
class BGSKeyword;
class BGSLocation;
class BGSMaterialSwap;
class BGSMaterialType;
class BGSSoundDescriptorForm;
class BGSTransform;
class BGSZoomData;
class DestructibleObjectData;
class EnchantmentItem;
class ExtraDataList;
class NiAVObject;
class RangedData;
class SpellItem;
class TESAmmo;
class TESLevItem;
class TESObjectCELL;
class TESObjectWEAP;
class VATSCommand;
class bhkNPCollisionObject;
struct LOADED_REF_DATA;

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
namespace ActionPoints {
    enum Action {
        kActionDefault = 0
    };
}
namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        kLimbNone = -1
    };
}
enum STAGGER_MAGNITUDE {
    kStaggerNone = 0
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};



class MagicTarget {
public:
    virtual ~MagicTarget();
    void* pPostUpdateDispelList;
    unsigned char cFlags;
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

struct IMovementState : public IMovementInterface {};

class ActorState : public IMovementState {
public:
    unsigned int uiMoveModeBits;
    unsigned int uiActionBits;
};

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int UI_BITS, unsigned int UI_TAG_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    THandle kHandle;
};

class HandleManager;

template <class TObject, class THandleMgr>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<TObject>& arOut);
};


template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject) {
        if (apObject) {
            if ((_InterlockedExchangeAdd(reinterpret_cast<long*>(&apObject->uiRefCount), -1) - 1) == 0) {
                delete apObject;
            }
        }
    }
};

template <>
struct BSTSmartPointerIntrusiveRefCount<VATSCommand> {
    static void Release(VATSCommand* apObject);
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        TRefCount<T>::Release(pObject);
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

namespace BGSMod {
    namespace Template {
        class Items : public BaseFormComponent {
        public:
            void* pItems;
            uint32_t uiCount;
            uint32_t uiAlloc;
            void* pExtra;
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESObject : public TESForm {};

class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        int16_t sMinX;
        int16_t sMinY;
        int16_t sMinZ;
        int16_t sMaxX;
        int16_t sMaxY;
        int16_t sMaxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct BGSLocalizedString {
    BSFixedString cString;
};

struct BGSLocalizedStringDL {
    uint32_t uiID;
};

class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString FullName;
};

class TESModel : public BaseFormComponent {
public:
    BSFixedString Model;
    void* pTextures;
    void* pAddons;
    uint32_t* pMaterials;
    uint32_t uiHash;
    uint32_t uiFlags;
};

class TESModelTextureSwap : public TESModel {};

class BGSModelMaterialSwap : public TESModelTextureSwap {
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESTexture : public BaseFormComponent {
public:
    BSFixedString TextureName;
};

class TESIcon : public TESTexture {};

class TESEnchantableForm : public BaseFormComponent {
public:
    EnchantmentItem* pFormEnchanting;
    uint16_t usAmountofEnchantment;
    uint16_t usCastingType;
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;
};

class BGSEquipType : public BaseFormComponent {
public:
    BGSEquipSlot* pEquipSlot;
};

class BGSPreloadable : public BaseFormComponent {};

class BGSMessageIcon : public BaseFormComponent {
public:
    TESIcon Icon;
};

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class BGSBlockBashData : public BaseFormComponent {
public:
    BGSImpactDataSet* pBlockBashImpactDataSet;
    BGSMaterialType* pAltBlockMaterialType;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywords;
    uint32_t uiNumKeywords;
};

class TESDescription : public BaseFormComponent {
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    BGSInstanceNamingRules* pInstanceNamingRules;
};

class TESObjectWEAP
    : public TESBoundObject
    , public TESFullName
    , public BGSModelMaterialSwap
    , public TESIcon
    , public TESEnchantableForm
    , public BGSDestructibleObjectForm
    , public BGSEquipType
    , public BGSPreloadable
    , public BGSMessageIcon
    , public BGSPickupPutdownSounds
    , public BGSBlockBashData
    , public BGSKeywordForm
    , public TESDescription
    , public BGSInstanceNamingRulesForm {
public:
    struct InstanceData : public TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        RangedData* pRangedData;
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        int32_t eStaggerValue;
        uint32_t uiValue;
        uint32_t uiFlags;
        int32_t eSoundLevel;
        int32_t eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        uint16_t usAmmoCapacity;
        uint16_t usAttackDamage;
        uint16_t usRank;
        uint8_t cAccuracyBonus;
        int8_t eType;
    };

    struct Data : public InstanceData {};

    bool IsMelee() const {
        int iAnimType = WeaponData.eType;
        return iAnimType >= -1 && iAnimType <= 6;
    }

    Data WeaponData;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apForm, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apForm, apInstanceData) {}
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class BGSAttackData : public NiRefObject {};

class BGSAttackDataMap : public NiRefObject {
public:
    bool GetBestAttackData(NiPointer<BGSAttackData>& arOut) const;
};

struct DamageImpactData {
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};

class HitData {
public:
    HitData();
    ~HitData();

    void SetAttackData(const NiPointer<BGSAttackData>& arAttackData);
    void InitializeHitData(
        Actor* apAggressor,
        Actor* apTarget,
        const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        BGSEquipIndex akEquipIndex,
        bool abMelee);

    DamageImpactData ImpactData;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    const TESAmmo* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    BGSEquipIndex EquipIndex;
    unsigned int uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
    ActionPoints::Action eAction;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    HitData hitData;
    SpellItem* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class VATS {
public:
    bool GetConditionFunctionAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arCommand);
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void RefrSlot074();
    virtual void RefrSlot075();
    virtual void RefrSlot076();
    virtual void RefrSlot077();
    virtual void RefrSlot078();
    virtual void RefrSlot079();
    virtual void RefrSlot080();
    virtual void RefrSlot081();
    virtual void RefrSlot082();
    virtual void RefrSlot083();
    virtual void RefrSlot084();
    virtual void RefrSlot085();
    virtual void RefrSlot086();
    virtual void RefrSlot087();
    virtual void RefrSlot088();
    virtual void RefrSlot089();
    virtual void RefrSlot090();
    virtual void RefrSlot091();
    virtual void RefrSlot092();
    virtual void RefrSlot093();
    virtual void RefrSlot094();
    virtual void RefrSlot095();
    virtual void RefrSlot096();
    virtual void RefrSlot097();
    virtual void RefrSlot098();
    virtual void RefrSlot099();
    virtual void RefrSlot100();
    virtual void RefrSlot101();
    virtual void RefrSlot102();
    virtual void RefrSlot103();
    virtual void RefrSlot104();
    virtual void RefrSlot105();
    virtual void RefrSlot106();
    virtual void RefrSlot107();
    virtual void RefrSlot108();
    virtual void RefrSlot109();
    virtual void RefrSlot110();
    virtual void RefrSlot111();
    virtual void RefrSlot112();
    virtual void RefrSlot113();
    virtual void RefrSlot114();
    virtual void RefrSlot115();
    virtual void RefrSlot116();
    virtual void RefrSlot117();
    virtual void RefrSlot118();
    virtual void RefrSlot119();
    virtual void RefrSlot120();
    virtual void RefrSlot121();
    virtual void RefrSlot122();
    virtual void RefrSlot123();
    virtual void RefrSlot124();
    virtual void RefrSlot125();
    virtual void RefrSlot126();
    virtual void RefrSlot127();
    virtual void RefrSlot128();
    virtual void RefrSlot129();
    virtual void RefrSlot130();
    virtual void RefrSlot131();
    virtual void RefrSlot132();
    virtual void RefrSlot133();
    virtual void RefrSlot134();
    virtual void RefrSlot135();
    virtual void RefrSlot136();
    virtual void RefrSlot137();
    virtual void RefrSlot138();
    virtual void RefrSlot139();
    virtual void RefrSlot140();
    virtual void RefrSlot141();
    virtual void RefrSlot142();
    virtual void RefrSlot143();
    virtual void RefrSlot144();
    virtual void RefrSlot145();
    virtual void RefrSlot146();
    virtual void RefrSlot147();
    virtual void RefrSlot148();
    virtual void RefrSlot149();
    virtual void RefrSlot150();
    virtual void RefrSlot151();
    virtual void RefrSlot152();
    virtual void RefrSlot153();
    virtual void RefrSlot154();
    virtual void RefrSlot155();
    virtual void RefrSlot156();
    virtual void RefrSlot157();
    virtual void RefrSlot158();
    virtual void RefrSlot159();
    virtual void RefrSlot160();
    virtual void RefrSlot161();
    virtual void RefrSlot162();
    virtual void RefrSlot163();
    virtual void RefrSlot164();
    virtual void RefrSlot165();
    virtual void RefrSlot166();
    virtual void RefrSlot167();
    virtual void RefrSlot168();
    virtual void RefrSlot169();
    virtual void RefrSlot170();
    virtual void RefrSlot171();
    virtual void RefrSlot172();
    virtual void RefrSlot173();
    virtual void RefrSlot174();
    virtual void RefrSlot175();
    virtual void RefrSlot176();
    virtual void RefrSlot177();
    virtual void RefrSlot178();
    virtual void RefrSlot179();
    virtual void RefrSlot180();
    virtual void RefrSlot181();
    virtual void RefrSlot182();
    virtual void RefrSlot183();
    virtual void RefrSlot184();
    virtual void RefrSlot185();
    virtual void RefrSlot186();
    virtual void RefrSlot187();
    virtual void RefrSlot188();
    virtual void RefrSlot189();
    virtual void RefrSlot190();
    virtual void RefrSlot191();
    virtual bool IsDead(bool abNotEssential) const;

    void DecRefCount() {
        BSHandleRefObject::DecRefCount();
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

template <class TStorage, class TParent>
struct NiTFlags {
    TStorage Flags;
};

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
    bool CanKillMe(Actor* apAttacker) const;
    bool IsInActiveCombat() const;
    const NiPointer<BGSAttackDataMap>& GetAttackDataMap() const;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    template <class T, int FORM_TYPE>
    BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex akEquipIndex) const;
    bool ShouldAttackKillActor(Actor* apTarget);

    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

bool HasOptionalByteAt8Offset4A8(const unsigned char* const* apProcess);

extern "C" {
    extern Actor* TESObjectREFR_pPlayerRefr;
    extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
}

// src: PC_PDB_2019 0x140dfeab0
bool Actor::ShouldAttackKillActor(Actor* apTarget) {
    bool bKills = false;
    if (apTarget && !apTarget->IsDead(false) && apTarget->CanKillMe(this)) {
        if (!pCurrentProcess || !HasOptionalByteAt8Offset4A8(reinterpret_cast<const unsigned char* const*>(pCurrentProcess)) ||
            IsInActiveCombat()) {
            BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spvatsCommand;
            if (this == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_VATS->GetConditionFunctionAction(spvatsCommand)) {
                NiPointer<TESObjectREFR> spvatsTarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                    spvatsCommand->hTarget, spvatsTarget);
                if (apTarget == spvatsTarget) {
                    bKills = ((spvatsCommand->hitData.uiFlags >> 5) & 1) != 0;
                }
            } else {
                HitData hitData;
                hitData.uiFlags |= 0x2000;
                NiPointer<BGSAttackData> spattackData;
                GetAttackDataMap().m_pObject->GetBestAttackData(spattackData);
                hitData.SetAttackData(spattackData);

                BGSEquipIndex weaponEquipIndex = GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0));
                BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentItem<TESObjectWEAP, 43>(weaponEquipIndex);

                TESObjectWEAP* pWeap = static_cast<TESObjectWEAP*>(weapon.pObject);
                hitData.InitializeHitData(this, apTarget, weapon, weaponEquipIndex, pWeap && pWeap->IsMelee());
                bKills = ((hitData.uiFlags >> 5) & 1) != 0;
            }
        }
    }
    return bKills;
}
