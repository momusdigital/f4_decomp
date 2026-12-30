#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <xmmintrin.h>
#include <math.h>

#include "NiPointer.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiAVObject.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/NiNode.h"
#include "types/TaskQueueInterface.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "BSSoundHandle.h"
#include "types/hknpCollisionQuery.h"


class hknpBody
{
public:
    uint8_t pad00[0x40];
    uint8_t uiFlags;
    uint8_t pad41[0x4F];
};

struct hknpWorld
{
    uint8_t pad00[0x20];
    hknpBody* bodies;
    uint32_t numBodies;
    uint32_t bodyCapacityAndFlags;
    uint8_t pad30[0x660];
    hknpThreadSafetyCheck worldLock;
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpWorld* world;
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

extern const __m128 DirectX_g_XMInfinity; // positive infinity in all lanes
extern const __m128 xmm_bf800000bf800000bf800000bf800000; // -1 in all lanes

// src: 0x140fcfaf0 uses movaps for NiPoint3A on-stack copies.
class __declspec(align(16)) RayPoint : public NiPoint3A
{
public:
    RayPoint() {}
    RayPoint(const __m128& v) : NiPoint3A(v) {}
    using NiPoint3A::operator=;
};
// src: 0x140fcfaf0 +0x7e8 and +0xaa7. Reduce XZ first, then add Y.
static __forceinline float Length3(const RayPoint& v)
{
    const __m128 value = _mm_load_ps(&v.x);
    __m128 square = _mm_mul_ps(value, value);
    __m128 zy = _mm_shuffle_ps(square, square, _MM_SHUFFLE(1, 2, 1, 2));
    square = _mm_add_ss(square, zy);
    zy = _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1, 1, 1, 1));
    square = _mm_add_ss(square, zy);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

static inline float NiPoint3Length(const NiPoint3& p)
{
    return sqrtf(p.x * p.x + p.y * p.y + p.z * p.z);
}

// src: PC_PDB_2019 NiPoint3::UnitizeGetLength
extern float NiPoint3_UnitizeGetLength(NiPoint3* a_pt);

// src: Material lookup reads the identifier after testing the returned pointer.
class BGSMaterialType
{
public:
    uint8_t pad00[0x68];
    uint32_t materialID;
};
class MagicItem;
class BGSExplosion;
class PlayerCharacter : public Actor
{
public:
};

namespace BGSBodyPartDefs
{
enum LIMB_ENUM : int32_t
{
    kNone = -1
};
} // namespace BGSBodyPartDefs

enum COL_LAYER : uint32_t
{
    kTrigger = 8,
    kWater = 11
};

class CFilter
{
public:
    uint32_t filter;
};


struct hknpCollisionFilter;


// src: PDB 1.10.155 (base, members)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_uiFlags(0) {}

    hkcdRay m_ray;
    unsigned int m_uiFlags;
    uint32_t unk54;
    uint64_t unk58;
};

// src: PDB 1.10.155 (members)
struct hknpBodyId
{
    int32_t id;
};

// src: PDB 1.10.155 (members)
struct hknpMaterialId
{
    uint16_t m_value;
};

// src: PDB 1.10.155 (members)
struct BodyInfo
{
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    uint16_t unk06;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

// src: PDB 1.10.155 (members)
struct hknpCollisionResult
{
    hknpCollisionResult() : m_hitResult(0)
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        // Q14: initialize both records here to keep the in-place collector loop based on m_normal.
        m_queryBodyInfo.m_bodyId.id = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId.id = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    uint32_t m_queryType;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_hitResult;
};

// src: PDB 1.10.155 (base, virtual destructor, members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}

    uint32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpBSWorld : public hkReferencedObject
{
};
struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// src: sgRayCollector at +0x2c0, storage for ten results at +0x2f0.
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    virtual __forceinline ~hknpAllHitsCollector() { reset(); }
    void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hits.clear();
    }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class bhkPickData
{
public:
    bhkPickData(CFilter a_filter, const NiPoint3& a_start, const NiPoint3& a_end);
    int32_t GetAllCollectorRayHitSize() const;
    bool GetAllCollectorRayHitAt(uint32_t a_index, hknpRayCastQueryResult& a_result) const;
    bool IsHitTriggerVolume(const hknpRayCastQueryResult& a_result) const;
    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& a_result) const;
    void SortAllCollectorHits();
    void AddAllCollectorRayHit(const hknpCollisionResult& a_result);
    float GetHitFraction(const hknpRayCastQueryResult& a_result) const;

    // src: bhkPickData fields in the target's PDB.
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    uint64_t CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    enum COLLECTOR_TYPE : uint32_t
    {
        kAllHits = 0,
        kAllHitsAlternate = 2
    };
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& a_body);
    uint8_t pad00[0x10];
    NiAVObject* sceneObject;
};



// src: Loop reads up to eight body IDs, then nine child pointers and the count.
struct BodyIDNode
{
    uint32_t keys[8];
    BodyIDNode* children[9];
    uint32_t count;
};
static_assert(offsetof(BodyIDNode, children) == 0x20, "tree links");
static_assert(offsetof(BodyIDNode, count) == 0x68, "entry count");

template <typename Key, typename Val, typename Entry, typename Alloc, uint32_t N, uint32_t M>
class BSTBTreePolicy : public Alloc
{
public:
    typedef BodyIDNode Node;
    BSTBTreePolicy() : count(0), maxKeys(8), root(nullptr), unk18(nullptr)
    {
        Node* node = static_cast<Node*>(this->Allocate(N));
        node->count = 0;
        node->children[0] = nullptr;
        root = node;
    }
    ~BSTBTreePolicy();
    bool SetAtImpl(const Key& a_key, const Val& a_val);
    bool Find(const Key& a_key) const
    {
        const Node* node = root;
        while (node)
        {
            uint32_t keyCount = node->count;
            uint32_t lo = 0;
            uint32_t hi = keyCount;
            if (keyCount)
            {
                do
                {
                    uint32_t mid = (lo + hi) >> 1;
                    if (uint32_t(a_key.id) <= node->keys[mid])
                    {
                        hi = mid;
                    }
                    else
                    {
                        lo = mid + 1;
                    }
                } while (lo < hi);
                if (hi < keyCount && node->keys[hi] == uint32_t(a_key.id))
                {
                    return true;
                }
            }
            node = node->children[hi];
        }
        return false;
    }
    uint32_t count;
    uint32_t maxKeys;
    Node* root;
    void* unk18;
};

template <typename T> struct BSTScrapSet
{
public:
    struct Entry
    {
        T key;
    };
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> policy;
};

namespace bhkUtilFunctions
{
bool IsRaycastResultBackfaceHit(const hknpRayCastQueryResult& a_result, const bhkWorld& a_world);
}

class BSNavmeshMath
{
public:
    static void ProjectPointOntoSegment(const NiPoint3& a_pt, const NiPoint3& a_start, const NiPoint3& a_end,
                                        NiPoint3& a_out);
};


class BGSSoundDescriptorForm
{
public:
    uint8_t pad00[0x20];
    struct SoundRange
    {
        struct Operations
        {
            void* earlier[3];
            bool (*InRange)(SoundRange*, float);
        };
        const Operations* dispatch;
        bool InRange(float distance) { return dispatch->InRange(this, distance); }
    } range;
};

class BGSProjectile
{
public:
    uint8_t pad00[0xF0];
    BGSSoundDescriptorForm* sound;
};

class Projectile : public TESObjectREFR
{
public:
    static bool ProcessTargetPick(bhkPickData& arPickData, Projectile* apProjectile);

protected:
    static bool IsValidImpact(TESObjectREFR* a_ref, CFilter a_filter, Projectile* a_proj, hknpBodyId a_bodyId);

public:
    BGSMaterialType* GetMaterialAtImpact(TESObjectREFR* a_ref, const NiPoint3& a_pos, CFilter a_filter,
                                         hknpBodyId a_bodyId, uint32_t a_shapeKey, NiNode* a_node,
                                         BGSBodyPartDefs::LIMB_ENUM a_limb);

protected:
    bool HandleSpellCollision(TESObjectREFR* a_ref, const NiPoint3& a_pos, const NiPoint3& a_normal,
                              COL_LAYER a_layer, uint32_t a_matId);
    bool CheckTriggerBox(TESObjectREFR* a_ref, COL_LAYER a_layer);

public:
    struct ImpactCreation
    {
        ImpactCreation(TESObjectREFR* a_ref, const hknpCollisionResult& a_result, bool a_spellCollision);
        // src: Projectile::ImpactCreation::ImpactCreation 0x140fc8210 stores both vectors aligned.
        __declspec(align(16)) NiPoint3A point;
        __declspec(align(16)) NiPoint3A normal;
        TESObjectREFR* ref;
        CFilter filter;
        hknpBodyId bodyId;
        uint32_t shapeKey;
        bool spellCollision;
        bool backface;
    };

    // src: the impact call uses the primary vtable entry at +0x720.
    struct Dispatch
    {
        void* earlier[0x720 / sizeof(void*)];
        int32_t (*ApplyImpact)(Projectile*, const ImpactCreation&);
    };
    // The shared TESObjectREFR layout omits virtuals after slot 73.
    int32_t ApplyImpact(const ImpactCreation& impact)
    {
        return (*reinterpret_cast<const Dispatch* const*>(this))->ApplyImpact(this, impact);
    }

    // Only the first position of the first impact is read.
    struct ImpactData
    {
        NiPoint3 position;
    };
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    uint8_t pad128[0x58];
    NiPoint3 MovementDirection;
    uint8_t pad18C[0x1C];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hShooter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    uint8_t pad1D0[0x50];
    float fRange;
    uint8_t pad224[0x30];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};

// src: PC_PDB_2019 TESObjectREFR::FindReferenceFor3D
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* a_obj);
extern NiPointer<PlayerCharacter> pPlayer_2;
// src: 0x140fcfaf0 +0xb37 compares the shooter with the player handle.
extern uint32_t hPlayer_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
// src: PC_PDB_2019 vHk2BSScaleSC, Havok to game units.
extern const __m128 vHk2BSScaleSC_Projectile;
// src: STRING Combat INI keys, settings at 0x1437b2f38, 0x1437b2f50 and 0x1437b2f68.
extern SettingT<INISettingCollection> fProjectileNearMissDist;
extern SettingT<INISettingCollection> fProjectileMaxPenetration;
extern SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize;
// src: PC_PDB_2019 audio QPlatformInstance followed by GetListenerFront.
class AudioPlatform;
extern AudioPlatform* BSAudioManager_QInstance();
extern const NiPoint3& BSAudioManager_GetListenerPosition(AudioPlatform*);
// src: ProcessTargetPick saves and restores the thread memory context around both passes.
struct ScopedPickContext
{
    uint32_t saved;
    ScopedPickContext() : saved(etMemContextS) { etMemContextS = 0x6a; }
    ~ScopedPickContext() { etMemContextS = saved; }
};
// src: PC_PDB_2019 SetupActiveSound
extern void SetupActiveSound(BSSoundHandle& a_handle, const BGSSoundDescriptorForm& a_sound, float a_dist);
// src: BSVisit callback at 0x140fda430, which reads the first flag at +0x75
// and sets the last flag at +0x4b3 after adding a hit to the pick.
struct TriggerPick
{
    bool& skipFirstPart;
    bhkPickData& pick;
    bool& hitFound;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NiAVObject* a_obj, const TriggerPick& a_pick);

static_assert(sizeof(Projectile) == 0x270, "projectile");
static_assert(sizeof(bhkPickData) == 0xe0, "pick data");
static_assert(offsetof(Projectile::ImpactCreation, filter) == 0x28, "impact filter");
static_assert(offsetof(Projectile::ImpactCreation, shapeKey) == 0x30, "impact key");
static_assert(offsetof(Projectile, pParentCell) == 0xb8, "cell");
static_assert(offsetof(Projectile, hShooter) == 0x1a8, "hShooter");
static_assert(offsetof(Projectile, uiFlags) == 0x260, "uiFlags");
static_assert(offsetof(bhkPickData, eCollectorType) == 0xd8, "pick type");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
static_assert(sizeof(hknpCollisionResult) == 0x60, "result stride");
// Q14: use aligned point results and named destinations for the SIMD operations.
static __forceinline RayPoint sumPoints(const RayPoint& lhs, const RayPoint& rhs)
{
    RayPoint result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&lhs.x), _mm_load_ps(&rhs.x)));
    return result;
}

static __forceinline RayPoint subPoints(const RayPoint& lhs, const RayPoint& rhs)
{
    RayPoint result;
    _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&lhs.x), _mm_load_ps(&rhs.x)));
    return result;
}

static __forceinline RayPoint scalePoint(const RayPoint& lhs, float rhs)
{
    RayPoint result;
    _mm_store_ps(&result.x, _mm_mul_ps(_mm_set1_ps(rhs), _mm_load_ps(&lhs.x)));
    return result;
}

class BodyReadLock
{
    hknpThreadSafetyCheck& guard;

public:
    BodyReadLock(hknpWorld* w) : guard(w->worldLock) { guard.acquireReadAccess(); }
    ~BodyReadLock() { guard.releaseReadAccess(); }
};
static __forceinline hkBool32 isBodyValid(hknpWorld* hkWorld, hknpBodyId bodyId)
{
    BodyReadLock lock(hkWorld);
    hkBool32 validBody;
    if (bodyId.id == 0x7fffffff || uint32_t(bodyId.id) >= (hkWorld->bodyCapacityAndFlags & 0x3fffffffu) ||
        (hkWorld->bodies[bodyId.id].uiFlags & 3) == 0)
        validBody = 0;
    else
        validBody = 1;
    return validBody;
}

static __forceinline const hknpBody& getBody(hknpWorld* hkWorld, hknpBodyId bodyId)
{
    BodyReadLock lock(hkWorld);
    return hkWorld->bodies[bodyId.id];
}
static __forceinline bool collectTrigger(NiAVObject* obj, bhkPickData& actorPick, bool skipFirstPart)
{
    bool hitFound = false;
    TriggerPick ctx = {skipFirstPart, actorPick, hitFound};
    BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(obj, ctx);
    return hitFound;
}

// Q14: the playback helper also excludes the player's projectiles. The
// caller checks this before looking up the sound. The compiler merges both tests.
static __forceinline void playFlybySound(Projectile& projectile, BGSSoundDescriptorForm* sound,
                                         const RayPoint& pickOrigin, const RayPoint& pickLength)
{
    if (projectile.hShooter.iBits == hPlayer_2 || !sound)
    {
        return;
    }

    NiPoint3 projectileEnd =
        projectile.ImpactsA.size
            ? NiPoint3(static_cast<Projectile::ImpactData*>(projectile.ImpactsA.data)[0].position)
            : NiPoint3(sumPoints(pickOrigin, pickLength));
    NiPoint3 listenerPosition = BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
    NiPoint3 closestPt = NiPoint3::ZERO;
    BSNavmeshMath::ProjectPointOntoSegment(listenerPosition, pickOrigin, projectileEnd, closestPt);
    NiPoint3 diff;
    diff.x = closestPt.x - listenerPosition.x;
    diff.y = closestPt.y - listenerPosition.y;
    diff.z = closestPt.z - listenerPosition.z;
    float soundDist = NiPoint3Length(diff);
    if (!(soundDist > fProjectileNearMissDist.Float()) && sound->range.InRange(soundDist))
    {
        SetupActiveSound(projectile.hSndHandle, *sound, soundDist);
        projectile.hSndHandle.SetPosition(closestPt);
        projectile.hSndHandle.Play();
    }
}

// src: ProcessTargetPick +0x6fa and +0x849. Both tests use the actor reference form type.
static inline Actor* asActor(TESObjectREFR* object)
{
    return object->cFormType == 0x41 ? static_cast<Actor*>(object) : nullptr;
}

// src: PC_PDB_2019 0x140fcfaf0
bool Projectile::ProcessTargetPick(bhkPickData& arPickData, Projectile* apProjectile)
{
    ScopedPickContext memoryContext;
    bhkWorld* world =
        (apProjectile && apProjectile->pParentCell) ? apProjectile->pParentCell->GetbhkWorld() : nullptr;
    bool result = false;
    if ((arPickData.eCollectorType & 0xFFFFFFFD) == 0 && world)
    {
        const hkcdRay& ray = arPickData.npCastQuery.m_ray;
        const hkVector4f& direction = ray.m_direction;
        __m128 fraction = _mm_shuffle_ps(direction.m_quad, direction.m_quad, 0xff);
        RayPoint pickOrigin = _mm_mul_ps(ray.m_origin.m_quad, vHk2BSScaleSC_Projectile);
        RayPoint pickEnd = _mm_mul_ps(
            _mm_add_ps(_mm_mul_ps(fraction, ray.m_direction.m_quad), ray.m_origin.m_quad), vHk2BSScaleSC_Projectile);
        RayPoint pickLength;
        pickLength = subPoints(pickEnd, pickOrigin);

        uint32_t maxHits = (apProjectile && (uint8_t(apProjectile->uiFlags >> 38) & 1)) ? 3 : 1;
        uint32_t hitCount = 0;
        bool lastWasBackface = false;
        bool hitPlayer = false;
        NiPointer<Actor> lastActor;
        float lastDist = 0.0f;

        // The incoming count is queried here and refreshed on each iteration.
        arPickData.GetAllCollectorRayHitSize();

        // Expand trigger hits once per body before processing the combined list.
        BSTScrapSet<hknpBodyId> processedBounds;
        NiPoint3 from = pickOrigin;
        NiPoint3 to = pickEnd;

        {
            hknpAllHitsCollector sgRayCollector;
            for (int32_t i = 0; i < arPickData.GetAllCollectorRayHitSize(); ++i)
            {
                hknpRayCastQueryResult point;
                arPickData.GetAllCollectorRayHitAt(i, point);
                CFilter hitFilter = {point.m_hitBodyInfo.m_shapeCollisionFilterInfo};
                if (!processedBounds.policy.Find(point.m_hitBodyInfo.m_bodyId) &&
                    arPickData.IsHitTriggerVolume(point) && (hitFilter.filter & 0x7F) == kTrigger)
                {
                    hknpBodyId bodyId = point.m_hitBodyInfo.m_bodyId;
                    processedBounds.policy.SetAtImpl(bodyId, bodyId);
                    CFilter filter = {arPickData.npCastQuery.m_filterData.m_collisionFilterInfo};
                    bhkPickData actorPick(filter, from, to);
                    sgRayCollector.reset();
                    actorPick.pnpCollector = &sgRayCollector;
                    actorPick.eCollectorType = bhkPickData::kAllHits;
                    NiAVObject* obj = arPickData.GetNiAVObject(point);
                    bool hitFound = collectTrigger(obj, actorPick, false);
                    actorPick.SortAllCollectorHits();
                    if (hitFound)
                    {
                        for (int j = 0; j < sgRayCollector.m_hits.getSize(); ++j)
                        {
                            arPickData.AddAllCollectorRayHit(sgRayCollector.m_hits[j]);
                        }
                    }
                }
            }
            arPickData.SortAllCollectorHits();
        }

        int32_t totalHits = arPickData.GetAllCollectorRayHitSize();

        // The water fallback below requires at least one contact to reach the
        // fraction calculation. The original first writes this displacement at +0x74e.
        RayPoint length;
        for (int32_t i = 0; hitCount < maxHits && i < totalHits; ++i)
        {
            hknpRayCastQueryResult point;
            arPickData.GetAllCollectorRayHitAt(i, point);
            hknpBodyId bodyId = point.m_hitBodyInfo.m_bodyId;
            if (processedBounds.policy.Find(bodyId))
            {
                continue;
            }

            hkBool32 validBody = isBodyValid(world->world, bodyId);
            if (!validBody)
            {
                continue;
            }

            CFilter contactFilter = {point.m_hitBodyInfo.m_shapeCollisionFilterInfo};
            const hknpBody& body = getBody(world->world, point.m_hitBodyInfo.m_bodyId);
            bhkNPCollisionObject* colObj = bhkNPCollisionObject::Getbhk(body);
            NiAVObject* avObj = colObj ? colObj->sceneObject : nullptr;
            NiPointer<TESObjectREFR> ref = TESObjectREFR_FindReferenceFor3D(avObj);
            if (!avObj || !ref || !lastActor || lastActor != asActor(ref))
            {
                float frac = arPickData.GetHitFraction(point);
                length = scalePoint(pickLength, frac);
                RayPoint contact;
                contact = sumPoints(pickOrigin, length);
                bodyId = point.m_hitBodyInfo.m_bodyId;
                CFilter hitFilter = {point.m_hitBodyInfo.m_shapeCollisionFilterInfo};

                if (Projectile::IsValidImpact(ref, hitFilter, apProjectile, bodyId))
                {
                    hitPlayer = hitPlayer || (ref == pPlayer_2);
                    if (apProjectile)
                    {
                        const __m128 hitNormal = point.m_normal.m_quad;
                        RayPoint normal = hitNormal;
                        bool isBackface = false;
                        if (uint8_t(apProjectile->uiFlags) & 1)
                        {
                            isBackface = bhkUtilFunctions::IsRaycastResultBackfaceHit(point, *world);
                            if (isBackface)
                            {
                                normal = _mm_mul_ps(hitNormal, xmm_bf800000bf800000bf800000bf800000);
                                point.m_normal.m_quad = _mm_mul_ps(point.m_normal.m_quad, xmm_bf800000bf800000bf800000bf800000);
                            }
                            float dist = Length3(length);
                            if (hitCount > 0 && !lastWasBackface && !lastActor &&
                                (dist - lastDist) > fProjectileMaxPenetration.Float())
                            {
                                break;
                            }
                            lastWasBackface = isBackface;
                            lastDist = dist;
                            Actor* actor = nullptr;
                            if (ref)
                            {
                                actor = asActor(ref);
                            }
                            lastActor = actor;
                            apProjectile->fDistanceMoved = dist;
                            apProjectile->MovementDirection = length;
                        }
                        Projectile::ImpactCreation impactCData(ref, point, false);
                        impactCData.backface = isBackface;
                        if (ref && apProjectile->pSpell)
                        {
                            BGSMaterialType* mat = apProjectile->GetMaterialAtImpact(
                                ref, contact, impactCData.filter, impactCData.bodyId, impactCData.shapeKey, nullptr,
                                BGSBodyPartDefs::kNone);
                            uint32_t matId = mat ? mat->materialID : 0;
                            impactCData.spellCollision = apProjectile->HandleSpellCollision(
                                ref, contact, normal, (COL_LAYER)(contactFilter.filter & 0x7F), matId);
                        }
                        if (apProjectile->ApplyImpact(impactCData) != -1)
                        {
                            ++hitCount;
                            result = true;
                        }
                    }
                    else
                    {
                        ++hitCount;
                        result = true;
                    }
                }
                else if (apProjectile)
                {
                    apProjectile->CheckTriggerBox(ref, (COL_LAYER)(contactFilter.filter & 0x7F));
                }
                if (apProjectile && (contactFilter.filter & 0x7F) == kWater)
                {
                    apProjectile->uiFlags |= 0x10000000000ULL;
                    TaskQueueInterface_pInstance->QueueWaterSplashEffects(fProjectileDefaultWaterSplashSize.Float(), contact);
                }
            }
        }

        if (apProjectile)
        {
            if (hitCount == 0 && (uint8_t(apProjectile->uiFlags >> 40) & 1) &&
                (uint8_t(apProjectile->uiFlags) & 1))
            {
                // src: +0xa9c reads the last displacement. If bit 40 was already set
                // on entry, the caller must still provide a qualifying contact.
                lastDist = Length3(length);
                apProjectile->MovementDirection = length;
                apProjectile->fMovementDelta = NiPoint3_UnitizeGetLength(&apProjectile->MovementDirection);
            }
            if (lastDist != 0.0f)
            {
                apProjectile->fRange = lastDist;
            }
        }

        if (!hitPlayer && apProjectile && apProjectile->hShooter.iBits != hPlayer_2)
        {
            BGSSoundDescriptorForm* sound = nullptr;
            if (apProjectile->data.pObjectReference)
            {
                sound = reinterpret_cast<BGSProjectile*>(apProjectile->data.pObjectReference)->sound;
            }
            playFlybySound(*apProjectile, sound, pickOrigin, pickLength);
        }
    }
    return result;
}
