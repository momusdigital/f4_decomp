// Functions of game/ai/combat/MissileProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/CFilter.h"
#include "hknpCollisionTypes.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSMaterialType.h"
#include "types/NiNode.h"
#include "types/BGSProjectileData.h"

// @f4 0x140fc3220  game/ai/combat/MissileProjectile.cpp:85
namespace ns_MissileProjectile_ctor_ProjectileLaunchData {
struct ObjectRefHandle {
  unsigned int value;
};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class ProjectileLaunchData;
class Projectile : public TESObjectREFR {
public:
  char projectileState[0x9c];
  ObjectRefHandle hDesiredTarget;
  char remainingState[0xc0];

public:
  Projectile(const ProjectileLaunchData &);
};

struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
  NiMatrix3();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
inline NiMatrix3::NiMatrix3() {
  _mm_store_ps(rows[0], _mm_load_ps(NiMatrix3_IDENTITY.rows[0]));
  _mm_store_ps(rows[1], _mm_load_ps(NiMatrix3_IDENTITY.rows[1]));
  _mm_store_ps(rows[2], _mm_load_ps(NiMatrix3_IDENTITY.rows[2]));
}
extern const NiPoint3 NiPoint3_ZERO;
class BGSProjectile {
  char formState[0xc0];

public:
  unsigned int flags;
  bool GetFlag(unsigned int bit) const { return (flags >> bit) & 1; }
};
class Actor : public TESObjectREFR {
  char actorState[0x270];

public:
  ObjectRefHandle hCurrentCombatTarget;
};
class ProjectileLaunchData {
public:
  char originAndAngles[24];
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  char sourceState[48];
  TESObjectREFR *pDesiredTarget;
};
struct TargetingSystem {
  char targetingState[0xc68];
  ObjectRefHandle hTarget;
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern TargetingSystem *pPlayer_2;
extern BGSProjectile *Projectile_GetProjectileBase(Projectile const *self);
extern bool Actor_IsInActiveCombat(Actor const *self);

class MissileProjectile : public Projectile {
  NiMatrix3 DismemberedLimbRotation;
  NiPoint3 DismemberedLimbOffset;
  NiPointer<bhkNPCollisionObject> spModelCollision;
  unsigned int eImpactResult;
  bool bWaitingToInitialize3D, bDeferProcessImpale;

public:
  MissileProjectile(const ProjectileLaunchData &);
  virtual ~MissileProjectile();
};

// src: PC_PDB_2019 0x140fc3220
MissileProjectile::MissileProjectile(const ProjectileLaunchData &arLaunchData)
    : Projectile(arLaunchData), DismemberedLimbOffset(NiPoint3_ZERO),
      spModelCollision(), bWaitingToInitialize3D(false),
      bDeferProcessImpale(false) {
  cFormType = 0x42;
  eImpactResult =
      arLaunchData.pProjectileBase && arLaunchData.pProjectileBase->GetFlag(6)
          ? 2
          : 0;
  if (!arLaunchData.pDesiredTarget && arLaunchData.pShooter &&
      Projectile_GetProjectileBase(this)->GetFlag(13)) {
    Actor *actor = arLaunchData.pShooter->cFormType == 0x41
                       ? static_cast<Actor *>(arLaunchData.pShooter)
                       : 0;
    ObjectRefHandle target;
    if (arLaunchData.pShooter == TESObjectREFR_pPlayerRefr)
      target = pPlayer_2->hTarget;
    else if (actor && Actor_IsInActiveCombat(actor))
      target = actor->hCurrentCombatTarget;
    else
      return;
    hDesiredTarget = target;
  }
}
}   // namespace ns_MissileProjectile_ctor_ProjectileLaunchData

// @f4 0x140fc4410  game/ai/combat/MissileProjectile.cpp:395
namespace ns_MissileProjectile_AddImpact {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist;



template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointer);
};

ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* refr, ObjectRefHandle* handle);





class BGSProjectile
{
public:
    unsigned char pad_0000[0xc0];
    BGSProjectileData Data;
};

enum ImpactResult
{
    IMPACT_NONE,
    IMPACT_DESTROY,
    IMPACT_BOUNCE,
    IMPACT_IMPALE,
    IMPACT_STICK
};


template<class T, class A> BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    T* pFirst = 0;
    if (arArray.size)
        pFirst = static_cast<T*>(arArray.data);
    return BSTArrayIterator<T>(pFirst);
}

template<class T, class A> BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    T* pLast;
    if (!arArray.size)
        pLast = 0;
    else
        pLast = static_cast<T*>(arArray.data) + arArray.size;
    return BSTArrayIterator<T>(pLast);
}

class Projectile : public TESObjectREFR
{
public:
    struct ImpactCreation
    {
        NiPoint3A ContactPoint;
        NiPoint3A ContactNormal;
        TESObjectREFR* pCollidee;
        CFilter CollisionFilter;
        hknpBodyId CollisionBodyId;
        unsigned int iCollisionShapeKey;
        bool bSpellCast;
        bool bBackface;
        bool bTrigger;
    };

    struct ImpactData
    {
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        unsigned int hImpactDecalQuery[2];
        ObjectRefHandle hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        int eDamageLimb;
        int eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        ImpactResult eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
    };

    BGSProjectile* GetProjectileBase() const;

protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);
    static bool IsValidImpact(TESObjectREFR* apCollidee, CFilter aFilter, Projectile* apProjectile, hknpBodyId aBodyId);

public:
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    unsigned char pad_0128[0x1ac - 0x128];
    ObjectRefHandle hDesiredTarget;   // 0x1ac
    unsigned char pad_01b0[0x254 - 0x1b0];
    float fDistanceMoved;   // 0x254
    float fMovementDelta;   // 0x258
    float fScale;   // 0x25c
    unsigned __int64 uiFlags;   // 0x260
    unsigned char pad_0268[0x270 - 0x268];
};

class MissileProjectile : public Projectile
{
protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);

public:
    unsigned char pad_0270[0x2b8 - 0x270];
    ImpactResult eImpactResult;   // 0x2b8
    bool bWaitingToInitialize3D;   // 0x2bc
    bool bDeferProcessImpale;   // 0x2bd
};

// src: reasoned (the game inlines a form-type cast helper here; its real name is unknown)
inline TESObjectREFR* AsActor(TESObjectREFR* apRefr)
{
    return apRefr->cFormType == 0x41 ? apRefr : 0;
}

// src: PC_PDB_2019 0x140fc4410
unsigned int MissileProjectile::AddImpact(const ImpactCreation& arCData)
{
    unsigned int uiIndex = (unsigned int)-1;
    ObjectRefHandle hactorResult;
    ObjectRefHandle himpactActor = (arCData.pCollidee && AsActor(arCData.pCollidee))
        ? ObjectRefHandle(*TESObjectREFR_GetHandle(AsActor(arCData.pCollidee), &hactorResult))
        : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    ObjectRefHandle hrefrResult;
    ObjectRefHandle himpactRefr = arCData.pCollidee
        ? ObjectRefHandle(*TESObjectREFR_GetHandle(arCData.pCollidee, &hrefrResult))
        : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);

    bool bvalidImpact = true;
    auto IsNewImpact = [&](const ImpactData& arImpact) -> bool {
        bvalidImpact = !((himpactActor.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && himpactActor.iBits == arImpact.hCollidee.iBits)
            || (arCData.pCollidee && himpactRefr.iBits == arImpact.hCollidee.iBits
                && arImpact.iCollisionShapeKey == arCData.iCollisionShapeKey));
        return bvalidImpact;
    };
    for (ImpactData& rImpact : ImpactsA) {
        if (!IsNewImpact(rImpact))
            break;
    }
    const bool bignoreNearCollision =  // name is a guess
        (uiFlags & 0x20000000000) != 0;
    if (bvalidImpact
        && !(bignoreNearCollision && hDesiredTarget.iBits != BSUntypedPointerHandle_21_5_hNull.iBits
            && hDesiredTarget.iBits != himpactRefr.iBits && fMissileIgnoreNearCollisionDist.uValue.f > fDistanceMoved)
        && IsValidImpact(arCData.pCollidee, arCData.CollisionFilter, this, arCData.CollisionBodyId)) {
        uiIndex = Projectile::AddImpact(arCData);
        if (uiIndex != (unsigned int)-1) {
            ImpactResult eresultOverride;
            if (eImpactResult == IMPACT_IMPALE && ImpactsA.size
                && static_cast<ImpactData*>(ImpactsA.data)[0].bProcessed) {
                eImpactResult = IMPACT_STICK;
            } else if (!(eresultOverride = static_cast<ImpactData*>(ImpactsA.data)[uiIndex].eResultOverride)) {
                eImpactResult = IMPACT_DESTROY;
                const bool bcanBePickedUp = (GetProjectileBase()->Data.iFlags & 0x100) != 0;
                if (bcanBePickedUp) {
                    NiPointer<TESObjectREFR> spinitialHitRefr;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                        static_cast<ImpactData*>(ImpactsA.data)[0].hCollidee, spinitialHitRefr);
                    eImpactResult = (spinitialHitRefr && AsActor(spinitialHitRefr)) ? IMPACT_IMPALE : IMPACT_STICK;
                } else {
                    const bool bdisableAimCorrection = (GetProjectileBase()->Data.iFlags & 0x40) != 0;
                    if (bdisableAimCorrection)
                        eImpactResult = IMPACT_BOUNCE;
                }
            } else {
                eImpactResult = eresultOverride;
            }
        }
    }
    return uiIndex;
}
}   // namespace ns_MissileProjectile_AddImpact

// @f4 0x140fc4930  game/ai/combat/MissileProjectile.cpp:963
namespace ns_MissileProjectile_MakeClutter {
class bhkWorld;
class hknpBSWorld;
class bhkNPCollisionObject;

class CFilter
{
public:
    CFilter() : m_uiFilter(0) {}

    void SetLayer(uint32_t auiLayer)
    {
        m_uiFilter = (m_uiFilter & 0xffffff80u) | (auiLayer & 0x7fu);
    }

    void SetSystemGroup(uint32_t auiGroup)
    {
        m_uiFilter = (m_uiFilter & 0x0000ffffu) | (auiGroup << 16);
    }

    uint32_t m_uiFilter;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkCollisionFilter
{
    uint32_t GetNewSystemGroup()
    {
        m_uiNextGroup = (m_uiNextGroup + 1) & 0xffff;
        if (m_uiNextGroup == 0)
        {
            m_uiNextGroup = 10;
        }
        return m_uiNextGroup;
    }

    uint64_t m_vtable;
    uint64_t m_field08;
    uint64_t m_field10;
    uint32_t m_field18;
    uint32_t m_uiNextGroup;
};

extern "C"
{
    extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
    extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

    hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apColObj);
    void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
    void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
    void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);
}

struct BSWorldWriteLockGuard
{
    hknpBSWorld* m_pWorld;
    int32_t m_iMode;

    explicit BSWorldWriteLockGuard(hknpBSWorld* apWorld)
        : m_pWorld(apWorld)
        , m_iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (m_pWorld)
            {
                hknpBSWorld_markForWrite(m_pWorld);
            }
        }
        else
        {
            m_pWorld = 0;
            m_iMode = 2;
        }
    }

    ~BSWorldWriteLockGuard()
    {
        if (m_pWorld)
        {
            if (m_iMode == 0)
            {
                hknpBSWorld_unmarkForRead(m_pWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(m_pWorld);
            }
        }
    }
};

class bhkNPCollisionObject
{
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
    virtual void LockMotionImpl();
    virtual void RemoveFromWorld(bhkWorld* apWorld);
    virtual void AddToWorld(bhkWorld* apWorld);
    virtual void v47();
    virtual void SetCollisionFilterInfo(CFilter aFilter);

    CFilter GetCollisionFilterInfo() const;
};

class TESObjectREFR
{
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v005(); virtual void v006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v050(); virtual void v051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual NiAVObject* Get3D();

    uint64_t m_form08, m_form10, m_form18, m_form20, m_form28, m_form30, m_form38;
    uint64_t m_form40, m_form48, m_form50, m_form58, m_form60, m_form68, m_form70, m_form78;
    uint64_t m_form80, m_form88, m_form90, m_form98, m_formA0, m_formA8, m_formB0;
    TESObjectCELL* m_pParentCell;
};

class Projectile : public TESObjectREFR
{
};

class MissileProjectile : public Projectile
{
protected:
    void MakeClutter(bhkNPCollisionObject* apColObj);
};

// src: PC_PDB_2019 0x140fc4930
void MissileProjectile::MakeClutter(bhkNPCollisionObject* apColObj)
{
    if (!apColObj)
    {
        apColObj = bhkUtilFunctions::FindFirstCollisionObject(Get3D());
    }

    bhkWorld* pWorld = m_pParentCell ? m_pParentCell->GetHavokWorld() : 0;
    if (apColObj && pWorld)
    {
        apColObj->RemoveFromWorld(pWorld);
        CFilter filter = apColObj->GetCollisionFilterInfo();
        filter.SetLayer(4);
        filter.SetSystemGroup(BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewSystemGroup());

        BSWorldWriteLockGuard lock(bhkNPCollisionObject_AccessWorld(apColObj));
        apColObj->SetCollisionFilterInfo(filter);
        apColObj->AddToWorld(pWorld);
    }
}
}   // namespace ns_MissileProjectile_MakeClutter
