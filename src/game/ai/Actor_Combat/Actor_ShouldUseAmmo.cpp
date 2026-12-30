// src: PC_PDB_2019 0x140dfde80
#include "f4_common.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "shared/BGSAimModel.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSLocalizedStringDL.h"

class TESAmmo : public TESForm {
public:
    static bool GetReloadsWithAmmoRef(const TESAmmo* apAmmo);
};

class BGSZoomData;
class RangedData;
class ActorValueInfo;
class BGSKeyword;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class MovementControllerNPC;
class BipedAnim;
class SpellItem;
class BGSTransform;
class BGSMaterialSwap;
class EnchantmentItem;
class DestructibleObjectData;
class BGSEquipSlot;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSMaterialType;
class TESObjectSTAT;
class TESLevItem;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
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

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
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

class BGSInstanceNamingRules;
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

    Data WeaponData;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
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
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};


class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    uint32_t uiMoveFlags;
    uint32_t uiActionFlags;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

template <class T, class Owner>
struct NiTFlags {
    T m_uFlags;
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
    , public BSTEventSource<ActorCPMEvent> {
public:
    bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);

    NiTFlags<uint32_t, Actor> m_uFlags;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern BGSKeyword* KeywordTeammateDontUseAmmo_DO_pForm;

bool Actor::ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    if (this == TESObjectREFR_pPlayerRefr) {
        const TESObjectWEAP::InstanceData* pInst =
            static_cast<const TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pObject);
        const TESAmmo* pAmmo = pInst ? pInst->pAmmo : static_cast<TESObjectWEAP*>(arWeapon.pObject)->WeaponData.pAmmo;
        if (TESAmmo::GetReloadsWithAmmoRef(pAmmo)) {
            goto fail;
        }
        if (arWeapon.spInstanceData.pObject
                ? ((bool)((static_cast<const TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pObject)->uiFlags >> 20) & 1))
                : ((bool)((static_cast<TESObjectWEAP*>(arWeapon.pObject)->WeaponData.uiFlags >> 20) & 1))) {
            goto fail;
        }
        goto ok;
    }

    {
        const TESObjectWEAP* pWeap = static_cast<TESObjectWEAP*>(arWeapon.pObject);
        if (!pWeap) {
            goto fail;
        }

        const TESObjectWEAP::InstanceData* pInst =
            static_cast<const TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pObject);
        if (pInst ? ((unsigned char)((pInst->uiFlags >> 1) & 1)) : ((unsigned char)((pWeap->WeaponData.uiFlags >> 1) & 1))) {
            goto ok;
        }

        if (pInst ? ((unsigned char)((pInst->uiFlags >> 20) & 1)) : ((unsigned char)((pWeap->WeaponData.uiFlags >> 20) & 1))) {
            goto fail;
        }

        if (((unsigned char)(m_uFlags.m_uFlags >> 26) & 1) == 0) {
            goto fail;
        }

        TBO_InstanceData* pInstanceData = spExtraList.pObject->GetInstanceData();
        if (HasKeyword(KeywordTeammateDontUseAmmo_DO_pForm, pInstanceData)) {
            goto fail;
        }
    }

ok:
    return true;

fail:
    return false;
}
