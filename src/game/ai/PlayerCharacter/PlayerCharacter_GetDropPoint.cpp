#define NDEBUG
// the shared header's opt-in for the SDK's volatile reference-count word (hkReferencedObject.inl)
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#include <intrin.h>
#include <new.h>
#include <DirectXMath.h>
#include "NiPointer.h"
#include "Setting.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkRefCountedProperties.h"

extern "C" float asinf(float);


class TESBoundObject
{
public:
    float GetBoundSize() const;
};

class bhkCharacterController
{
public:
    float GetRadius() const;
};

class CFilter
{
public:
    CFilter(unsigned int aeLayer, unsigned int aiGroup, unsigned int aePart) { uiFilter = aeLayer | (aiGroup << 16) | (aePart << 8); }
    unsigned int GetGroup() const { return (uiFilter >> 16) & 0xffff; }

    unsigned int uiFilter;
};


class hknpShape;
class hknpWorld;
class hknpCollisionQueryCollector;
struct hknpCollisionResult;

class hknpCollisionFilter;

class hknpModifierManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;
    uint64_t unk0f0, unk0f8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148;
    uint64_t unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    uint64_t unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;
    uint64_t unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268;
    uint64_t unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328;
    uint64_t unk330, unk338, unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378, unk380, unk388;
    uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8;
    uint64_t unk3f0, unk3f8, unk400, unk408, unk410, unk418;
    uint64_t unk420, unk428, unk430, unk438, unk440, unk448;
    uint64_t unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8;
    uint64_t unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;
    uint64_t unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568;
    uint64_t unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
    uint64_t unk5d0, unk5d8, unk5e0;
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld : public hkReferencedObject
{
public:
    void getClosestPoints(const struct hknpClosestPointsQuery& query, const hkTransformf& transform, hknpCollisionQueryCollector* collector) const;

    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpCollisionFilter* getCollisionFilter()
    {
        ReadAccess access(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8;
    uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138, unk140, unk148;
    hknpModifierManager* m_modifierManager;
    uint64_t unk158, unk160, unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    uint64_t unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0;
    uint64_t unk1e8, unk1f0, unk1f8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240;
    uint64_t unk248, unk250, unk258, unk260, unk268, unk270;
    uint64_t unk278, unk280, unk288, unk290, unk298, unk2a0;
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0;
    uint64_t unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300;
    uint64_t unk308, unk310, unk318, unk320, unk328, unk330;
    uint64_t unk338, unk340, unk348, unk350, unk358, unk360;
    uint64_t unk368, unk370, unk378, unk380, unk388, unk390;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0;
    uint64_t unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0;
    uint64_t unk3f8, unk400, unk408, unk410, unk418, unk420;
    uint64_t unk428, unk430, unk438, unk440, unk448, unk450;
    uint64_t unk458, unk460, unk468, unk470, unk478, unk480;
    uint64_t unk488, unk490, unk498, unk4a0, unk4a8, unk4b0;
    uint64_t unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0;
    uint64_t unk4e8, unk4f0, unk4f8, unk500, unk508, unk510;
    uint64_t unk518, unk520, unk528, unk530, unk538, unk540;
    uint64_t unk548, unk550, unk558, unk560, unk568, unk570;
    uint64_t unk578, unk580, unk588, unk590, unk598, unk5a0;
    uint64_t unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0;
    uint64_t unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600;
    uint64_t unk608, unk610, unk618, unk620, unk628, unk630;
    uint64_t unk638, unk640, unk648, unk650, unk658, unk660;
    uint64_t unk668, unk670, unk678, unk680, unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
public:
    void hknpBSWorld_markForWrite();
    void markForRead();
    void unmarkForWrite();
    void unmarkForRead();
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkPickData;

class bhkWorld
{
public:
    bool PickObject(bhkPickData& pickData);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028;
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP.val() : 0;
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};


class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class bhkPickData
{
public:
    bhkPickData(CFilter filter, const NiPoint3& origin, const NiPoint3& direction, float length);
    float GetHitFraction() const;

    hkVector4f unk000, unk010, unk020, unk030, unk040, unk050;
    hkVector4f unk060, unk070, unk080, unk090, unk0a0, unk0b0;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    uint64_t customCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    uint32_t eCollectorType;
    bool incrementPickTime;
    bool allowFailedPicks;
    bool pickFailed;
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(uint8_t aDispatchType, float afConvexRadius)
    {
        m_convexRadius = afConvexRadius;
        m_properties = 0;
        m_flags = 1;
        m_numShapeKeyBits = 0;
        m_dispatchType = aDispatchType;
        m_userData = 0;
    }

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
    uint32_t unknown028;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int aiNumVertices, float afRadius) : hknpShape(1, afRadius)
    {
        m_verticesOffset = 0x10;
        m_numVertices = static_cast<uint16_t>(aiNumVertices);
    }

    uint16_t m_numVertices;
    uint16_t m_verticesOffset;
    uint32_t unknown034;
    uint64_t unknown038;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& center, float afRadius) : hknpConvexShape(4, afRadius)
    {
        m_flags |= 0x110;
        hkVector4f* verts = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(&m_numVertices) + m_verticesOffset);
        verts[0] = center;
        verts[1] = center;
        verts[2] = center;
        verts[3] = center;
        verts[0].setInt24W(0);
        verts[1].setInt24W(0);
        verts[2].setInt24W(0);
        verts[3].setInt24W(0);
    }

    static hknpSphereShape* createInPlace(const hkVector4f& center, float afRadius, unsigned char* apBuffer, int aBufferSize)
    {
        hknpSphereShape* pShape = new (apBuffer) hknpSphereShape(center, afRadius);
        pShape->setMemorySizeAndFlags(0);
        return pShape;
    }

    hkVector4f m_vertices[4];
};

class hknpCollisionQueryCollector
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int hints;
    uint32_t unknown00c;
    hkSimdFloat32 earlyOutThreshold;
};

extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpAnyHitCollector : public hknpCollisionQueryCollector
{
public:
    hkVector4f unknown020;
    hkVector4f unknown030;
    uint32_t m_hit_m_fraction_m_storage;
    uint32_t unknown044;
    uint32_t m_hit_m_queryBodyInfo_m_bodyId_m_value;
    uint16_t m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value;
    uint16_t unknown04e;
    uint32_t m_hit_m_queryBodyInfo_m_shapeKey_m_storage;
    uint32_t m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage;
    uint64_t m_hit_m_queryBodyInfo_m_shapeUserData_m_storage;
    uint32_t m_hit_m_hitBodyInfo_m_bodyId_m_value;
    uint16_t m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value;
    uint16_t unknown066;
    uint32_t m_hit_m_hitBodyInfo_m_shapeKey_m_storage;
    uint32_t m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage;
    uint64_t m_hit_m_hitBodyInfo_m_shapeUserData_m_storage;
    uint32_t m_hit_m_queryType;
    uint32_t m_hit_m_hitResult_m_storage;
    bool m_hasHit;

    void reset() { }
    void addHit(const hknpCollisionResult& result) { m_hasHit = true; }
    bool hasHit() const { return m_hasHit; }
    int getNumHits() const { return m_hasHit ? 1 : 0; }
    const hknpCollisionResult* getHits() const { return 0; }

    hknpAnyHitCollector()
    {
        m_hit_m_queryType = 0;
        m_hit_m_hitResult_m_storage = 0;
        earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        unknown020.setZero();
        unknown030.setZero();
        m_hit_m_fraction_m_storage = 0x7f7fffee;
        m_hit_m_queryBodyInfo_m_bodyId_m_value = 0x7fffffff;
        m_hit_m_queryBodyInfo_m_shapeKey_m_storage = 0xffffffff;
        m_hit_m_queryBodyInfo_m_shapeMaterialId_m_value = 0xffff;
        m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
        m_hit_m_queryBodyInfo_m_shapeUserData_m_storage = 0;
        m_hit_m_hitBodyInfo_m_bodyId_m_value = 0x7fffffff;
        m_hit_m_hitBodyInfo_m_shapeKey_m_storage = 0xffffffff;
        m_hit_m_hitBodyInfo_m_shapeMaterialId_m_value = 0xffff;
        m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage = 0;
        m_hit_m_hitBodyInfo_m_shapeUserData_m_storage = 0;
        m_hasHit = false;
        hints = 1;
    }
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    uint16_t m_materialId;
    uint32_t m_filterInfo;
    uint64_t m_userData;
    uint8_t m_levelOfDetail;
};

class hknpBody;
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;

    hknpClosestPointsQuery()
    {
        m_materialId = 0xffff;
        m_filterInfo = 0;
        m_userData = 0;
        m_filter = 0;
        m_levelOfDetail = 0;
        m_maxDistance = 0.0f;
        m_body = 0;
    }
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual void unknown458();
    float GetScale() const;

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint64_t unk0f0, unk0f8, unk100, unk108;
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknown460();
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
    virtual void unknown508();
    virtual void unknown510();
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
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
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
    virtual void SetAvoidanceDisabled();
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
    bhkCharacterController* GetCharController() const;
    CFilter GetCollisionFilter() const;

    uint64_t unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
    uint64_t unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278, unk280, unk288;
    uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8;
    uint64_t unk2f0, unk2f8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348;
    uint64_t unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8;
    uint64_t unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8;
    uint64_t unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468;
    uint64_t unk470, unk478, unk480, unk488;
};

class PlayerCharacter : public Actor
{
public:
    virtual void GetEyeVector(NiPoint3& origin, NiPoint3& dir, bool advance) const;

    bool GetDropPoint(TESBoundObject* apObject, NiPoint3& aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate);

    uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8;
    uint64_t unk4f0, unk4f8, unk500, unk508, unk510, unk518;
    uint64_t unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8;
    uint64_t unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8;
    uint64_t unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608;
    uint64_t unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668;
    uint64_t unk670, unk678, unk680, unk688, unk690, unk698;
    uint64_t unk6a0, unk6a8, unk6b0, unk6b8, unk6c0, unk6c8;
    uint64_t unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758;
    uint64_t unk760, unk768, unk770, unk778, unk780, unk788;
    uint64_t unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8;
    uint64_t unk7f0, unk7f8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848;
    uint64_t unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8;
    uint64_t unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8;
    uint64_t unk8e0, unk8e8, unk8f0, unk8f8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968;
    uint64_t unk970, unk978, unk980, unk988, unk990, unk998;
    uint64_t unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8;
    uint64_t unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8;
    uint64_t unka00, unka08, unka10, unka18, unka20, unka28;
    uint64_t unka30, unka38, unka40, unka48, unka50, unka58;
    uint64_t unka60, unka68, unka70, unka78, unka80, unka88;
    uint64_t unka90, unka98, unkaa0, unkaa8, unkab0, unkab8;
    uint64_t unkac0, unkac8, unkad0, unkad8, unkae0, unkae8;
    uint64_t unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18;
    uint64_t unkb20, unkb28, unkb30, unkb38, unkb40, unkb48;
    uint64_t unkb50, unkb58, unkb60, unkb68, unkb70, unkb78;
    uint64_t unkb80, unkb88, unkb90, unkb98, unkba0, unkba8;
    uint64_t unkbb0, unkbb8, unkbc0, unkbc8, unkbd0, unkbd8;
    uint64_t unkbe0, unkbe8, unkbf0, unkbf8, unkc00, unkc08;
    uint64_t unkc10, unkc18, unkc20, unkc28, unkc30, unkc38;
    uint64_t spNiPipboyLight_m_pObject;
    float fDropAngleMod;
    float fLastDropAngleMod;
};

// builds it
void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2.v);
}

// the memory context of the current thread, set for the length of a scope
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext
{
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fPlayerDropDistance;
// the engine's world scale between Havok and game units (fBS2HkScaleSC, initialised at start-up)
extern float fBS2HkScaleSC_PlayerCharacter;
// the engine's scale from Havok to game units (fHk2BSScaleSC)
extern const float fHk2BSScaleSC_PlayerCharacter;
// the engine's two pi (TWOPI), a unit-local copy
static float TWOPI_PlayerCharacter = 6.2831855f;

// src: PC_PDB_2019 0x140eae070
bool PlayerCharacter::GetDropPoint(TESBoundObject* apObject, NiPoint3& aPoint, bool abAllowBackupPoint, bool abAdvanceExtraRotate)
{
    float fBoundSize = apObject->GetBoundSize() * 2.0f;
    if (!(fBoundSize > 10.0f))
        fBoundSize = 10.0f;

    float fPlayerRadius = pPlayer->GetCharController()->GetRadius() * fHk2BSScaleSC_PlayerCharacter;
    float fDistance = fPlayerDropDistance.Float() * GetScale();

    NiPoint3 dir;
    NiPoint3 origin;
    GetEyeVector(origin, dir, true);

    NiMatrix3 extraRot;
    if (abAdvanceExtraRotate)
    {
        if (fDropAngleMod != 0.0f)
        {
            float fRatio = fBoundSize * 0.5f / fDistance;
            if (fRatio > 1.0f)
                fRatio = 1.0f;
            fDropAngleMod += asinf(fRatio);
        }
        float fAngle = fDropAngleMod;
        extraRot.MakeZRotation(fAngle);
        fLastDropAngleMod = fAngle;
        float fRatio = fBoundSize * 0.5f / fDistance;
        if (fRatio > 1.0f)
            fRatio = 1.0f;
        fDropAngleMod = asinf(fRatio) + fAngle;
        if (fDropAngleMod > TWOPI_PlayerCharacter)
            fDropAngleMod -= TWOPI_PlayerCharacter;
    }
    else
    {
        extraRot.MakeZRotation(fLastDropAngleMod);
    }

    bool bFound = false;
    int iCount = abAllowBackupPoint ? 10 : 0;
    for (int i = 0; !bFound && i <= iCount; ++i)
    {
        NiPoint3 testDirection;
        testDirection = extraRot * dir;
        if (i != 0)
        {
            // the backup directions turn around the player in the horizontal plane
            NiPoint3 kFlat;
            kFlat.y = testDirection.y;
            kFlat.x = testDirection.x;
            kFlat.z = 0.0f;
            kFlat.Unitize();
            NiMatrix3 backupTestRot;
            backupTestRot.MakeZRotation(TWOPI_PlayerCharacter / (float)iCount * (float)(i - 1));
            testDirection = backupTestRot * kFlat;
        }

        bhkPickData pd(CFilter(0x2e, pPlayer->GetCollisionFilter().GetGroup(), 0), origin, testDirection, fDistance + fBoundSize);
        bool bHit = pPlayer->GetParentCell()->GetHavokWorld()->PickObject(pd);
        if (bHit)
        {
            testDirection *= (pd.GetHitFraction() * (fDistance + fBoundSize) - fBoundSize * 0.5f);
            aPoint = origin + testDirection;
        }
        else
        {
            testDirection *= (fBoundSize * 0.5f + fDistance);
            aPoint = origin + testDirection;
        }

        if (!bHit || testDirection.XYLength() - fBoundSize * 0.5f - fPlayerRadius > 0.0f)
        {
            AutoMemContext memContext(0x37);

            unsigned char shapeBuffer[256];
            hknpSphereShape* pShape = hknpSphereShape::createInPlace(g_vectorfConstants_2_m128_f32_0, fBoundSize * 0.5f * fBS2HkScaleSC_PlayerCharacter, shapeBuffer, sizeof(shapeBuffer));

            hknpAnyHitCollector hitCollector;
            hknpClosestPointsQuery query;
            query.m_shape = pShape;
            query.m_filterInfo = CFilter(0x2e, pPlayer->GetCollisionFilter().GetGroup(), 0).uiFilter;

            hkVector4f location;
            location(0) = aPoint.x * fBS2HkScaleSC_PlayerCharacter;
            location(1) = aPoint.y * fBS2HkScaleSC_PlayerCharacter;
            location(2) = aPoint.z * fBS2HkScaleSC_PlayerCharacter;
            location(3) = 0.0f;

            hkTransformf queryTransf;
            queryTransf.setIdentity();
            queryTransf.setTranslation(location);

            bhkWorld* pWorld = pParentCell->GetHavokWorld();
            hknpBSWorld* pWorldNP;
            if (pWorld && (pWorldNP = pWorld->spWorldNP.val()) != 0)
            {
                bhkWorldLock lock(pWorld, bhkWorldLock::kRead);
                query.m_filter = pWorldNP->getCollisionFilter();
                pWorldNP->getClosestPoints(query, queryTransf, &hitCollector);
            }

            bFound = !hitCollector.hasHit();
        }
    }

    if (!bFound && abAllowBackupPoint)
    {
        float fHalf = fBoundSize * 0.5f;
        float fOffset = (64.0f < fHalf) ? 64.0f : fHalf;
        aPoint.x = data.Location.x;
        aPoint.y = data.Location.y;
        aPoint.z = data.Location.z + fOffset;
        return true;
    }

    return bFound;
}


extern float fBS2HkScaleSC_TESObjectREFR;

// @f4-second-body
bhkPickData::bhkPickData(CFilter filter, const NiPoint3& origin, const NiPoint3& direction, float length)
{
    const float scale = fBS2HkScaleSC_TESObjectREFR;
    unk000.setZero();
    unk010.setZero();
    unk050.setZero();
    unk060.setZero();
    unk070.setZero();
    unk080.setZero();
    unk090.setZero();
    unk0a0.setZero();
    unk0b0.setZero();
    spCastWorld = 0;
    customCollideLayers = 0;
    pnpCollector = 0;
    eCollectorType = 3;
    incrementPickTime = true;
    allowFailedPicks = true;
    pickFailed = false;

    hkVector4f o;
    o.set(origin.x * scale, origin.y * scale, origin.z * scale, 0.0f);
    hkVector4f d;
    d.set(direction.x, direction.y, direction.z, length * scale);
    hkVector4fComparison eqz = d.equalZero();
    d.zeroIfTrue(eqz);
    unk030 = d;
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    hkVector4fComparison neg = d.lessZero();
    inv.setInt24W(neg.getMask<hkVector4ComparisonMask::MASK_XYZ>());
    unk040 = inv;
    unk020 = o;
    hkVector4f f;
    f.setZero();
    f.setInt24W(filter.uiFilter);
    unk000 = f;
    unk080.setInt24W(0x7f7fffee);
    unk090.setInt24W(0x7fffffff);
    unk0a0.setInt24W(0x7fffffff);
    unk0b0.setInt24W(0);
}
