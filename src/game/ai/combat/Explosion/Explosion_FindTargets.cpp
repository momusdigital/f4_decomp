#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "AIProcess.h"

namespace DirectX {
struct XMVECTORI32 {
    union {
        int32_t i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
}

extern float fBS2HkScaleSC_Explosion;
extern __m128 vHk2BSScaleSC_Explosion, vBS2HkScaleSC_Explosion;

class NiAVObject;

class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z;
    NiPoint3A() {}
    NiPoint3A(const __m128& v) { _mm_store_ps(&x, v); }
    hkVector4f ToHk() const { hkVector4f r; r.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_Explosion), DirectX::g_XMMask3); return r; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    __m128 get() const { return *this; }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const
    {
        __m128 v = *this;
        __m128 vDot = _mm_mul_ps(v, v);
        __m128 vTemp = _mm_shuffle_ps(vDot, vDot, 0x99);
        vDot = _mm_add_ss(vDot, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
        vDot = _mm_add_ss(vDot, vTemp);
        return _mm_cvtss_f32(vDot);
    }
};


class TESObjectCELL;
class hknpBSWorld;
class bhkWorld {
public:
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;
};
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct hknpThreadSafetyCheck {
    uint8_t pad00[0x690];
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
    class ReadAccessor {
    public:
        hknpThreadSafetyCheck* m_check;
        ReadAccessor(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
        ~ReadAccessor() { m_check->releaseReadAccess(); }
    };
};

class hknpCollisionFilter;
struct hknpClosestPointsQuery {
    void* filter;
    uint16_t u08;
    uint32_t u0c;
    uint64_t u10;
    uint8_t u18;
    void* shape;
    float u28;   // Q14: a float field cleared with 0.0f; it keeps the 0.0f constant in a saved register
    uint64_t u30;
};

struct hknpCollisionResult {
    __m128 a;
    __m128 b;
    uint32_t m_fraction;
    uint32_t c24;
    uint32_t m_queryBodyInfo_m_bodyId;
    uint16_t m_queryBodyInfo_m_shapeMaterialId;
    uint32_t m_queryBodyInfo_m_shapeKey;
    uint32_t m_queryBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_queryBodyInfo_m_shapeUserData;
    int m_hitBodyInfo_m_bodyId;
    uint16_t m_hitBodyInfo_m_shapeMaterialId;
    uint32_t m_hitBodyInfo_m_shapeKey;
    uint32_t m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t m_hitBodyInfo_m_shapeUserData;
    uint64_t c58;
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    int m_hints;
    __m128 aabb;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionResult* hits;
    int numHits;
    int capacity;
    hknpCollisionResult storage[10];
    virtual void vc1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual int getNumHits();
    virtual hknpCollisionResult* getHits();
    void sortHits();
};
class hknpBSWorld;
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    void registerAsLatentCollector(hknpBSWorld& world);
};
class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector {
public:

    void SetCenter(const hkVector4f& center);
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
public:
    uint32_t flags;
    float convexRadius;
    uint64_t userData;
    hkRefCountedProperties* properties;
    uint64_t unk28;
    hknpShape(float r)
    {
        properties = 0;
        flags = 0x1000111;
        userData = 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    uint32_t vertices;
    uint32_t unk34;
    uint64_t unk38;
    hkVector4f vertexBlock[4];
    hknpConvexShape(float r) : hknpShape(r)
    {
        vertices = 0x100004;
        convexRadius = r;
    }
};

class hknpSphereShape : public hknpConvexShape {
public:
    hknpSphereShape(const hkVector4f& center, float r) : hknpConvexShape(r)
    {
        vertexBlock[0] = center; vertexBlock[0].setInt24W(0);
        vertexBlock[1] = center; vertexBlock[1].setInt24W(0);
        vertexBlock[2] = center; vertexBlock[2].setInt24W(0);
        vertexBlock[3] = center; vertexBlock[3].setInt24W(0);
    }
    ~hknpSphereShape();
};

class hknpWorld {
public:
    uint8_t pad00[0x150];
    struct Holder {
        uint8_t pad00[0x5e8];
        void* shape;
    }* holder;
    uint8_t pad158[0x538];
    hknpThreadSafetyCheck check;
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& xf, hknpCollisionQueryCollector* c) const throw();
    void* getShape()
    {
        hknpThreadSafetyCheck::ReadAccessor accessor(check);
        return holder->shape;
    }
};
class hknpBSWorld : public hknpWorld {};

void hknpBSWorld_markForRead(hknpBSWorld* w) throw();
void hknpBSWorld_unmarkForRead(hknpBSWorld* w) throw();
void hknpBSWorld_unmarkForWrite(hknpBSWorld* w) throw();

struct hknpBodyId { unsigned value; };
class bhkNPCollisionObject {
public:
    char objectState[0x10];
    NiAVObject* sceneObject;
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& id);
    bool IsTrigger() const;
    bool IsBodyStaticOrKeyframed() const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long count;
    void Release() throw() {
        unsigned remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff)) DeleteThis();
    }
    void AddRef() throw() { _InterlockedIncrement(&count); }
};

class TESObjectREFR;
class Actor;
class Explosion;
class CollisionShapeObj { public: char pad[0xa0]; NiPoint3A location; };
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf050();
    virtual void vf051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf076();
    virtual void vf077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual CollisionShapeObj* GetCollisionShape();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void FindTargets();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual bool IsTargetable(Actor* target);
    virtual void InitiateDialogue();
    char formHeader[0x12];
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    uint8_t padc0[0xd0 - 0xc0];
    NiPoint3A location;
    uint8_t pade0[0x110 - 0xe0];
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObj) throw();
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad110[0x300 - 0x110];
    AIProcess* pCurrentProcess;
    bool GetGhost() const;
};

struct SmartPtr {
    TESObjectREFR* ptr;
    SmartPtr() : ptr(0) {}

};
bool ResolveHandle(const unsigned* handle, SmartPtr& out) throw();


extern TESObjectREFR* pPlayer_2;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;


class Explosion : public TESObjectREFR {
public:
    hknpClosestUniqueBodyIdHitCollector collector;
    uint8_t pad53c[0x53c - 0x110 - sizeof(hknpClosestUniqueBodyIdHitCollector)];
    float radius;
    uint8_t pad540[0x590 - 0x540];
    unsigned hExplodedRef;
    uint8_t pad594[0x5f8 - 0x594];
    unsigned flags;
    class ExplosionTarget { public:
        uint32_t unk00;
        uint32_t bFlag0 : 1;
        uint32_t bFlag1 : 1;
        uint32_t bFlag2 : 1;
        uint32_t bProcessed : 1;
        bool IsProcessed() const { return bProcessed; }
    };
    virtual void FindTargets();
    ExplosionTarget* AddTarget(TESObjectREFR* apRef, bool abFirst, bool abBodyFlag, float afDistance);
    float GetDamage();
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


class WorldReadLocker {
public:
    hknpBSWorld* pWorld;
    int iMode;
    WorldReadLocker(bhkWorld* apWorld)
    {
        iMode = 0;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                hknpBSWorld_markForRead(pWorld);
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldReadLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

struct FindTargetsVisitor {
    Actor** ppactor;
    hknpSphereShape** ppquerySphere;
    hknpClosestPointsQuery* pquery;
    hknpBSWorld** ppphysicsWorld;
    hkTransformf* pqueryTransf;
    Explosion* pexplosion;
    Explosion::ExplosionTarget** pptargetEntry;
};
void BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(NiAVObject* apNode, FindTargetsVisitor& arVisitor);

// src: PC_PDB_2019 0x140fad200
void Explosion::FindTargets()
{
    hkTransformf queryTransf;
    hknpClosestPointsQuery query;
    __declspec(align(16)) char shapeBuffer[0x100];
    hknpBSWorld* pphysicsWorld;
    NiPoint3A locationNi;
    hknpSphereShape* pquerySphere;
    hkVector4f location;

    Explosion::ExplosionTarget* pplayerEntry = AddTarget(pPlayer_2, false, true, (pPlayer_2->location - this->location).SqrLength());

    Actor* powner;
    {
        SmartPtr spexp;
        ResolveHandle(&hExplodedRef, spexp);
        powner = 0;
        if (spexp.ptr)
        {
            if (spexp.ptr->formType == 0x41)
                powner = static_cast<Actor*>(spexp.ptr);
            spexp.ptr->Release();
        }
    }

    CollisionShapeObj* pcol = GetCollisionShape();
    const NiPoint3A* ploc = pcol ? &pcol->location : &this->location;
    locationNi.x = ploc->x;
    locationNi.y = ploc->y;
    locationNi.z = ploc->z;
    location = locationNi.ToHk();
    collector.SetCenter(location);

    hknpSphereShape* psphere = new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), fBS2HkScaleSC_Explosion * radius);
    psphere->setMemorySizeAndFlags(0);
    pquerySphere = psphere;

    // Q14: query fields are filled in this order to give the original store order
    query.u08 = 0xffff;
    query.u0c = 0;
    query.u10 = 0;
    query.filter = 0;
    query.u18 = 0;
    query.u28 = 0.0f;
    query.shape = psphere;
    query.u30 = 0;

    bhkWorld* phavokWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (phavokWorld)
        pphysicsWorld = phavokWorld->spWorldNP;
    else
        pphysicsWorld = 0;

    queryTransf.setIdentity();

    if (pphysicsWorld)
    {
        query.u0c = 0x6002d;
        query.filter = pphysicsWorld->getShape();
        queryTransf.getTranslation() = location;
        {
            WorldReadLocker locker(pParentCell->GetHavokWorld());
            pphysicsWorld->getClosestPoints(query, queryTransf, &collector);
        }
        collector.sortHits();
        collector.registerAsLatentCollector(*phavokWorld->spWorldNP);
    }

    for (int i = 0; i < collector.getNumHits(); ++i)
    {
        const hknpCollisionResult& hit = collector.getHits()[i];
        hknpBodyId bodyId;
        bodyId.value = hit.m_hitBodyInfo_m_bodyId;
        bhkNPCollisionObject* pcolObj = bhkNPCollisionObject::Getbhk(pphysicsWorld, bodyId);
        NiAVObject* pnode = pcolObj ? pcolObj->sceneObject : 0;
        TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pnode);
        if (pref)
        {
            pref->AddRef();
            Actor* pactor = pref->formType == 0x41 ? static_cast<Actor*>(pref) : 0;
            if (!pactor || (!pactor->GetGhost() && (!powner || powner->IsTargetable(pactor))))
            {
                bool bbodyFlag = (pcolObj && !pcolObj->IsTrigger()) ? !pcolObj->IsBodyStaticOrKeyframed() : false;
                Explosion::ExplosionTarget* ptargetEntry = 0;
                bool bvalid = true;
                if (pref != pPlayer_2 && pref != powner)
                {
                    NiPoint3A hitLocation(_mm_mul_ps(_mm_load_ps(reinterpret_cast<const float*>(&hit)), vHk2BSScaleSC_Explosion));
                    ptargetEntry = AddTarget(pref, false, bbodyFlag, (hitLocation - this->location).SqrLength());
                }
                else if (pref == TESObjectREFR_pPlayerRefr)
                    ptargetEntry = pplayerEntry;
                else
                    bvalid = false;
                if (bvalid && ptargetEntry && !ptargetEntry->IsProcessed() && pactor && pactor->pCurrentProcess && GetDamage() > 0.0f)
                {
                    FindTargetsVisitor visitor = { &pactor, &pquerySphere, &query, &pphysicsWorld, &queryTransf, this, &ptargetEntry };
                    BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(pnode, visitor);
                    ptargetEntry->bProcessed = 1;
                }
            }
            pref->Release();
        }
    }
    flags |= 2;
}

