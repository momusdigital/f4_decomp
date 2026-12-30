// VATSUtils::CreateSpellPredictionProjectile: builds the launch data the player's spell
// would use (origin at the caster's magic node, or at the player's position raised by
// part of the bound height; aim from the node or from the player's aim) and creates the
// prediction projectile for missile and beam projectiles. Built on another
// contributor's closest attempt on this row, reworked with the shared player pointer.
#include "f4_common.h"
#include "NiMatrix3.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiTransform.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
    struct Event;
}
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
class TESObjectCELL;
class BGSInventoryList;
class ExtraDataList;
struct LOADED_REF_DATA;
class MagicItem;

namespace MagicSystem {
    enum CastingSource {
        kLeftHand = 0,
        kRightHand = 1,
        kOther = 2,
        kInstant = 3
    };
}



class NiTimeController;
class NiExtraDataContainer;
class NiAVObject : public NiRefObject {
public:
    void* m_kName;              // 0x10
    NiTimeController* m_spControllers;      // 0x18
    NiExtraDataContainer* m_spExtraData;        // 0x20
    NiAVObject* m_pParent;      // 0x28
    NiTransform m_kLocal;       // 0x30
    NiTransform m_kWorld;       // 0x70
};

class NiNode : public NiAVObject {
};

class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual NiNode* GetMagicNode();   // slot 15 (+0x78): map name NonActorMagicCaster::GetMagicNode
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;   // slot 22 (+0xb0): src: reasoned
};

// Base list as in the shared TESObjectREFR.h; vtable from the exe vftable
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unknown250();   // slot 74 (+0x250): map name TESObjectREFR::Predestroy
    virtual void unknown258();   // slot 75 (+0x258): no map name
    virtual void unknown260();   // slot 76 (+0x260): map name TESObjectREFR::GetEditorLocation
    virtual void unknown268();   // slot 77 (+0x268): map name TESObjectREFR::GetEditorLocation
    virtual void unknown270();   // slot 78 (+0x270): no map name
    virtual void unknown278();   // slot 79 (+0x278): no map name
    virtual void unknown280();   // slot 80 (+0x280): map name TESObjectREFR::Update3DPosition
    virtual void unknown288();   // slot 81 (+0x288): map name TESObjectREFR::UpdateSoundCallBack
    virtual void unknown290();   // slot 82 (+0x290): no map name
    virtual void unknown298();   // slot 83 (+0x298): no map name
    virtual void unknown2a0();   // slot 84 (+0x2a0): no map name
    virtual void unknown2a8();   // slot 85 (+0x2a8): no map name
    virtual void unknown2b0();   // slot 86 (+0x2b0): no map name
    virtual void unknown2b8();   // slot 87 (+0x2b8): map name Reference::GetExtraValue
    virtual void unknown2c0();   // slot 88 (+0x2c0): no map name
    virtual void unknown2c8();   // slot 89 (+0x2c8): no map name
    virtual void unknown2d0();   // slot 90 (+0x2d0): no map name
    virtual void unknown2d8();   // slot 91 (+0x2d8): no map name
    virtual void unknown2e0();   // slot 92 (+0x2e0): no map name
    virtual void unknown2e8();   // slot 93 (+0x2e8): no map name
    virtual void unknown2f0();   // slot 94 (+0x2f0): map name TESObjectREFR::UpdateInDialogue
    virtual void unknown2f8();   // slot 95 (+0x2f8): no map name
    virtual void unknown300();   // slot 96 (+0x300): no map name
    virtual void unknown308();   // slot 97 (+0x308): map name TESObjectREFR::StopCurrentDialogue
    virtual void unknown310();   // slot 98 (+0x310): map name TESObjectREFR::FadeCurrentDialogue
    virtual void unknown318();   // slot 99 (+0x318): no map name
    virtual void unknown320();   // slot 100 (+0x320): no map name
    virtual void unknown328();   // slot 101 (+0x328): map name TESObjectREFR::SetActorCause
    virtual void unknown330();   // slot 102 (+0x330): no map name
    virtual void unknown338();   // slot 103 (+0x338): no map name
    virtual void unknown340();   // slot 104 (+0x340): map name TESObjectREFR::GetActorHeightOrRefBound
    virtual void unknown348();   // slot 105 (+0x348): no map name
    virtual void unknown350();   // slot 106 (+0x350): no map name
    virtual void unknown358();   // slot 107 (+0x358): map name TESObjectREFR::SetStartingPosition
    virtual void unknown360();   // slot 108 (+0x360): map name TESObjectREFR::UpdateRefLight
    virtual void unknown368();   // slot 109 (+0x368): map name TESObjectREFR::RemoveItem
    virtual void unknown370();   // slot 110 (+0x370): no map name
    virtual void unknown378();   // slot 111 (+0x378): no map name
    virtual void unknown380();   // slot 112 (+0x380): no map name
    virtual void unknown388();   // slot 113 (+0x388): no map name
    virtual void unknown390();   // slot 114 (+0x390): no map name
    virtual void unknown398();   // slot 115 (+0x398): map name TESObjectREFR::SendContainerChangedEvent
    virtual void unknown3a0();   // slot 116 (+0x3a0): no map name
    virtual void unknown3a8();   // slot 117 (+0x3a8): map name TESObjectREFR::RemoveAllObjectsWorn
    virtual void unknown3b0();   // slot 118 (+0x3b0): map name TESObjectREFR::PostRemoveWornObject
    virtual void unknown3b8();   // slot 119 (+0x3b8): no map name
    virtual void unknown3c0();   // slot 120 (+0x3c0): no map name
    virtual void unknown3c8();   // slot 121 (+0x3c8): no map name
    virtual void unknown3d0();   // slot 122 (+0x3d0): map name TESObjectREFR::AddObjecttoContainer
    virtual void unknown3d8();   // slot 123 (+0x3d8): map name TESObjectREFR::GetLookingAtLocation
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);   // slot 124 (+0x3e0): map name TESObjectREFR::GetMagicCaster
    virtual void unknown3e8();   // slot 125 (+0x3e8): map name TESObjectREFR::GetMagicTarget
    virtual void unknown3f0();   // slot 126 (+0x3f0): no map name
    virtual void unknown3f8();   // slot 127 (+0x3f8): no map name
    virtual void unknown400();   // slot 128 (+0x400): no map name
    virtual void unknown408();   // slot 129 (+0x408): no map name
    virtual void unknown410();   // slot 130 (+0x410): no map name
    virtual void unknown418();   // slot 131 (+0x418): no map name
    virtual void unknown420();   // slot 132 (+0x420): map name TESObjectREFR::DetachHavok
    virtual void unknown428();   // slot 133 (+0x428): map name TESObjectREFR::InitHavok
    virtual void unknown430();   // slot 134 (+0x430): map name TESObjectREFR::Load3D
    virtual void unknown438();   // slot 135 (+0x438): map name TESObjectREFR::Release3DRelatedData
    virtual void unknown440();   // slot 136 (+0x440): map name TESObjectREFR::Set3D
    virtual void unknown448();   // slot 137 (+0x448): map name TESObjectREFR::ShouldBackgroundClone
    virtual void unknown450();   // slot 138 (+0x450): no map name
    virtual void unknown458();   // slot 139 (+0x458): map name TESObjectREFR::Get3D
    virtual void unknown460();   // slot 140 (+0x460): map name TESObjectREFR::Get3D
    virtual void unknown468();   // slot 141 (+0x468): no map name
    virtual void unknown470();   // slot 142 (+0x470): no map name
    virtual void unknown478();   // slot 143 (+0x478): no map name
    virtual void unknown480();   // slot 144 (+0x480): map name TESObjectREFR::GetTESModel
    virtual void unknown488();   // slot 145 (+0x488): no map name
    virtual void unknown490();   // slot 146 (+0x490): map name TESObjectREFR::GetPhysicsTransform
    virtual NiPoint3 GetBoundMin() const;   // slot 147 (+0x498): map name TESObjectREFR::GetBoundMin
    virtual NiPoint3 GetBoundMax() const;   // slot 148 (+0x4a0): map name TESObjectREFR::GetBoundMax

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    unsigned char unknown010c[0x4];
};

// src: reasoned (the race data flags at 0x1a0, as in the tree's TESRace)
struct RACE_DATA {
    unsigned int uiFlags;   // 0x1a0
};

class TESRace {
public:
    unsigned char unknown0000[0x1a0];
    RACE_DATA data;         // 0x1a0
};

// Base list as in the shared Actor.h
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool GetIsDualCasting() const;
    float GetAimHeading() const;
    float GetAimLooking() const;

    unsigned char unknown02d0[0x418 - 0x2d0];
    TESRace* pRace;   // 0x418
};

class PlayerCharacter : public Actor {
};

class BGSProjectile {
public:
    enum BGSProjectileFlags {
        kMissile = 0x10000,   // src: reasoned
        kBeam = 0x40000       // src: reasoned
    };

    unsigned char unknown0000[0xc0];
    unsigned int uiFlags;   // 0xc0: src: reasoned (the projectile type bits 0x7f0000)
};

class EffectSetting {
public:
    BGSProjectile* GetProjectile(bool abDualCast);   // src: reasoned parameter name
};

class MagicItem {
public:
    EffectSetting* GetAVEffect();
};

class Projectile : public TESObjectREFR {
public:
    unsigned char unknown0110[0x260 - 0x110];
    unsigned __int64 uiFlags;   // 0x260: src: reasoned (bit 0x10000000: dual cast)
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count at +8)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }

    T* pPtr;
};

class CombatController;
class TESForm;
class TESAmmo;
class ProjectileLaunchData {
public:
    ProjectileLaunchData();

    NiPoint3 kOrigin;                                       // 0x00
    NiPoint3 kContactNormal;                                // 0x0c
    BGSProjectile* pProjectileBase;                         // 0x18
    TESObjectREFR* pShooter;                                // 0x20
    CombatController* pShooterCombatController;                         // 0x28
    TESForm* pFromWeapon;                                      // 0x30
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spFromWeaponInstance;   // 0x38
    TESAmmo* pFromAmmo;                                        // 0x40
    unsigned int uiEquipIndex;                              // 0x48
    float fZAngle;                                          // 0x4c
    float fXAngle;                                          // 0x50
    float fYAngle;                                          // 0x54
    TESObjectREFR* pHomingTarget;                                    // 0x58
    TESObjectCELL* pParentCell;                             // 0x60
    MagicItem* pSpell;                                      // 0x68
    MagicSystem::CastingSource eCastingSource;              // 0x70
    unsigned char unknown0074[0x96 - 0x74];
    bool bForceConeOfFire;                                  // 0x96
};

extern NiPointer<PlayerCharacter> pPlayer;   // pPlayer_2, the player
extern const float real_3f333333;        // share of the bound height above the position used for the origin

namespace VATSUtils {
    void CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeType, ProjectileLaunchData& arData, NiPointer<Projectile>& aspProjectile);   // src: reasoned parameter names

// src: PC_PDB_2019 0x140fe90a0
void CreateSpellPredictionProjectile(MagicItem& arSpell, MagicSystem::CastingSource aeCastingSource, NiPointer<Projectile>& aspProjectile)
{
    aspProjectile = 0;
    bool bDualCasting = pPlayer->GetIsDualCasting();
    EffectSetting* pEffect = arSpell.GetAVEffect();
    if (pEffect) {
        BGSProjectile* pProjectile = pEffect->GetProjectile(bDualCasting);
        if (pProjectile) {
            BGSProjectile::BGSProjectileFlags eType = static_cast<BGSProjectile::BGSProjectileFlags>(pProjectile->uiFlags & 0x7f0000);
            if (eType == BGSProjectile::kMissile || eType == BGSProjectile::kBeam) {
                ProjectileLaunchData data;
                data.pProjectileBase = pProjectile;
                data.pShooter = pPlayer.m_pObject;
                data.bForceConeOfFire = true;
                data.pSpell = &arSpell;

                NiNode* pMagicNode = 0;   // the caster's magic node, used again for the origin and the rotation below (the PDB lists no such local)
                MagicCaster* pCaster;   // the player's magic caster for the chosen hand, used for the casting source and the node (the PDB lists no such local)
                if (bDualCasting)
                    pCaster = pPlayer->GetMagicCaster(MagicSystem::kLeftHand);
                else
                    pCaster = pPlayer->GetMagicCaster(aeCastingSource);
                if (pCaster) {
                    data.eCastingSource = pCaster->GetCastingSource();
                    pMagicNode = pCaster->GetMagicNode();
                }
                if (pMagicNode) {
                    data.kOrigin = pMagicNode->m_kWorld.m_Translate;
                } else {
                    data.kOrigin = pPlayer->data.Location;
                    data.kOrigin.z += (pPlayer->GetBoundMax().z - pPlayer->GetBoundMin().z) * real_3f333333;
                }

                TESRace* pRace = pPlayer->pRace;
                if (pRace && ((pRace->data.uiFlags >> 16) & 1) && pMagicNode) {
                    float fz;
                    float fx;
                    float fy;
                    pMagicNode->m_kWorld.m_Rotate.ToEulerAnglesZXY(fz, fx, fy);
                    data.fZAngle = fz;
                    data.fXAngle = fx;
                } else {
                    data.fZAngle = pPlayer->GetAimHeading();
                    data.fXAngle = pPlayer->GetAimLooking();
                }

                CreatePredictionProjectile(eType, data, aspProjectile);
                if (aspProjectile.m_pObject) {
                    if (bDualCasting)
                        aspProjectile.m_pObject->uiFlags |= 0x10000000;
                    else
                        aspProjectile.m_pObject->uiFlags &= ~0x10000000ui64;
                }
            }
        }
    }
}
}
