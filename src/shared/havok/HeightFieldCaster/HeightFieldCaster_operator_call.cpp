#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkQuadOrientationController
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESObjectLAND.h"

class TESObjectCELL;
// src: PC_PDB_2019 hkcdRay (fields)
struct hkcdRay
{
	inline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
	inline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);

	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};

// proven body, kept copy 0x140027280
// src: PC_PDB_2019 0x140027280
inline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay& ray)
{
	hkVector4f dir;
	dir.setXYZ_W(direction, fraction);
	dir.zeroIfTrue(dir.equalZero());
	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
	invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
	ray.m_direction = dir;
	ray.m_invDirection = invDir;
}
// proven body, kept copy 0x14042fcf0
// src: PC_PDB_2019 0x14042fcf0
inline void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
	hkcdRay_setDirection(direction, fraction, *this);
	m_origin = origin;
}
// proven body, kept copy 0x140027460
// src: PC_PDB_2019 0x140027460
inline void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
	hkVector4f dir;
	dir.setSub(end, start);
	setOriginDirection(start, dir, fraction);
}
class hknpSphereShape;
class hknpShape;
struct hknpBSMaterialProperties;

class NiAVObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiAVObject* parent;
};

class NiNode : public NiAVObject {};

class TESBoundObject
{
public:
    float GetBoundSize() const;
};


class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
};

// Stand-in: TESObjectREFR with its first two bases and the reference data at its PDB offset.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESWorldSpace* GetWorldspace();
    float GetScale() const;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    bool QFormFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct WarnedReferenceNode
{
    TESObjectREFR* keys[6];
    WarnedReferenceNode* children[7];
    unsigned int count;
};


template <class Key, class Value, class Entry, class Allocator, unsigned int PageSize, unsigned int Flags>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& key, const Value& value);

    struct NoOpFunctor
    {
    };

    // src: PC_PDB_2019 0x140063c60
    template <class Functor>
    static bool Search(const WarnedReferenceNode* apNode, const Key& arKey, Functor& arFunctor)
    {
        do
        {
            unsigned int uiLow = 0;
            const unsigned int uiCount = apNode->count;
            unsigned int uiHigh = uiCount;
            while (uiLow < uiHigh)
            {
                const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (arKey <= apNode->keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && apNode->keys[uiHigh] == arKey)
                return true;
            apNode = apNode->children[uiHigh];
        } while (apNode);
        return false;
    }

    bool Contains(const Key& arKey) const
    {
        NoOpFunctor functor;
        return root ? Search(root, arKey, functor) : false;
    }
    uint64_t unk00, unk08;
    WarnedReferenceNode* root;
    uint64_t unk18;
};

template <class T> class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

// the body id: a 32-bit handle (stand-in for the kit's hkHandle instantiation, same layout)
struct hknpBodyId
{
    unsigned int value() const { return m_value; }

    unsigned int m_value;
};

struct BodyInfo
{
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned short unk06;
    unsigned int m_shapeKey;
    union
    {
        unsigned int m_shapeCollisionFilterInfo;
        struct
        {
            unsigned short filterFlags;
            unsigned short layer;
        } filter;
    };
    uint64_t m_shapeUserData;
};

struct hknpCollisionResult
{
    hknpCollisionResult()
    {
        hitResult = 0;
        position = _mm_setzero_ps();
        normal = _mm_setzero_ps();
        hitFlags = 0;
        fraction = 3.40282e+38f;
        queryBody.m_bodyId.m_value = 0x7fffffff;
        queryBody.m_shapeKey = 0xffffffffU;
        queryBody.m_shapeMaterialId = 0xffff;
        queryBody.m_shapeCollisionFilterInfo = 0;
        queryBody.m_shapeUserData = 0;
        hitBody.m_bodyId.m_value = 0x7fffffff;
        hitBody.m_shapeKey = 0xffffffffU;
        hitBody.m_shapeMaterialId = 0xffff;
        hitBody.m_shapeCollisionFilterInfo = 0;
        hitBody.m_shapeUserData = 0;
    }
    __m128 position;
    __m128 normal;
    float fraction;
    BodyInfo queryBody;
    BodyInfo hitBody;
    unsigned int hitResult;
    unsigned int hitFlags;
};

extern const __m128 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& arHit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() { reset(); }
    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutHitFraction.m_real = g_vectorfConstants_34_m128_f32_0;
    }
    virtual void addHit(const hknpCollisionResult& arHit);
    virtual bool hasHit() const;
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }
    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    explicit hknpCollisionFilter(unsigned char aType) : filterType(aType) {}

    unsigned char filterType;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter() : hknpCollisionFilter(4), includeDisabled(false)
    {
        filterFlags = 0x60000;
    }

    uint64_t layerMask;
    unsigned int filterFlags;
    bool includeDisabled;
};

struct hknpShapeCastQuery
{
    const hknpCollisionFilter* filter;
    unsigned short materialId;
    unsigned int filterInfo;
    uint64_t userData;
    bool enableLod;
    const hknpSphereShape* shape;
    hkcdRay ray;
    float maxFraction;
    unsigned int flags;
    unsigned int accuracy;
    uint64_t targetUserData;
};

class bhkCollisionObject
{
public:
    uint64_t unk00, unk08;
    NiAVObject* sceneObject;
};

struct hknpBody
{
    uint64_t unk00, unk08, m_kName_pData, unk18, pExtra, unk28, unk30, unk38;
    unsigned int flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* shape;
    uint64_t unk50, unk58, unk60, pSinksA_pBuffer, unk70, unk78, unk80;
    bhkCollisionObject* collisionObject;
};


// The scoped read access the world's accessors share (class and member names are ours: the game keeps no copy of it)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck* apCheck) : pCheck(apCheck) { pCheck->acquireReadAccess(); }
    ~hknpReadAccessScope() { pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* pCheck;
};

class hknpWorld
{
public:
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& rotation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;

    uint64_t unk00, unk08, m_kName_pData, unk18;
    hknpBody* bodies;
    int bodyCount;
    unsigned int bodyCapacity;
    uint64_t unknown030[(0x690 - 0x30) / sizeof(uint64_t)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    // HK_FORCE_INLINE in the SDK's hknpWorld.h
    __forceinline const hknpBody& getBody(hknpBodyId aBodyId) throw();
    // HK_FORCE_INLINE in the SDK's hknpWorld.h
    __forceinline hkBool32 isBodyValid(hknpBodyId aBodyId) throw();
};

// proven body, kept copy 0x140067ee0
// src: PC_PDB_2019 0x140067ee0
inline const hknpBody& hknpWorld::getBody(hknpBodyId aBodyId) throw()
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return bodies[static_cast<int>(aBodyId.value())];
}
// the body manager's validity test under the world's read access
inline hkBool32 hknpWorld::isBodyValid(hknpBodyId aBodyId) throw()
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return aBodyId.value() != 0x7fffffff && aBodyId.value() < (bodyCapacity & 0x3fffffffU) &&
           (bodies[static_cast<int>(aBodyId.value())].flags & 3) != 0;
}

class bhkWorld
{
public:
    uint64_t unk00, unk08, m_kName_pData, unk18, pExtra, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    hknpWorld* world;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
    NiNode* Get3D() const;
    TESObjectLAND* GetLand();
};

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int shapeKey);
    unsigned short AddTagForMaterial(hknpBSMaterialProperties* properties, unsigned int material);
}

namespace DirectX
{
    struct XMVECTORI32
    {
        __m128 value;
    };

    extern const XMVECTORI32 g_XMMask3;
}

// Per-thread flag read by the world lock (thread-local storage, offset 0x1539)
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern const float real_3a83126f;
extern const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern const hkRotationf g_vectorfConstants_29_m128_f32_0;
extern const float fBS2HkScaleSC_HeightFieldCaster;
extern const __m128 vBS2HkScaleSC_HeightFieldCaster;

// @f4-second-body 0x1400678c0
int WorldToCellCoord(float afCoord)
{
    const float fCell = static_cast<float>(static_cast<int>(afCoord));
    if (afCoord - fCell >= 0.0f)
        return static_cast<int>(fCell) >> 12;
    return static_cast<int>(fCell - 1.0f) >> 12;
}
void hknpBSWorld_unmarkForWrite(hknpWorld* world);
void hknpBSWorld_markForRead(hknpWorld* world);
void hknpBSWorld_unmarkForRead(hknpWorld* world);

struct WorldReadLock
{
    explicit WorldReadLock(bhkWorld* apWorld) : iMode(0)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld->world;
            if (pWorld)
                hknpBSWorld_markForRead(pWorld);
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~WorldReadLock()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpWorld* pWorld;
    int iMode;
};

class HeightFieldCaster
{
public:
    bool operator()(NiPoint3A& arPoint, NiPointer<TESObjectREFR>& aspPickedRef,
                    unsigned short& aMaterialID, bool& arHeightFromStrayedReference);

private:
    BSTScrapSet<TESObjectREFR*> WarnedRef;
    TESObjectCELL* pCell;
    TESObjectCELL* pSkyCell;
    hknpBSMaterialProperties* pMaterialProperties;
    hknpSphereShape* spShape;
    float fCastLen;
    float fRadius;
    float fMaxHeight;
};

// src: PC_PDB_2019 0x1400659b0
// Cast downward and use the first eligible hit to update the height and material.
bool HeightFieldCaster::operator()(NiPoint3A& arPoint, NiPointer<TESObjectREFR>& aspPickedRef,
                                   unsigned short& aMaterialID, bool& arHeightFromStrayedReference)
{
    bool result = false;
    bhkWorld* havokWorld = pCell->GetHavokWorld();
    NiNode* cellRoot = pCell->Get3D();
    aspPickedRef = 0;

    if (spShape && havokWorld && cellRoot)
    {
        hknpShapeCastQuery query;
        hknpAllHitsCollector hitCollector;

        const __m128 zero = _mm_setzero_ps();
        query.materialId = 0xffff;
        query.userData = 0;
        query.enableLod = false;
        const __m128 origin = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&arPoint.x), vBS2HkScaleSC_HeightFieldCaster),
                                         DirectX::g_XMMask3.value);
        query.maxFraction = real_3a83126f;
        query.shape = spShape;
        query.targetUserData = 0;
        query.flags = 0;
        query.accuracy = 0;

        hkVector4f start;
        start.m_quad = origin;
        hkVector4f end;
        end.m_quad = _mm_setr_ps(0.0f, 0.0f, -(fBS2HkScaleSC_HeightFieldCaster * fCastLen), 0.0f);
        end.add(start);
        query.ray.setEndPoints(start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hknpBSCustomCollisionFilter customFilter;
        customFilter.layerMask = 0x8802200aU;
        query.filterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        query.filter = &customFilter;
        aspPickedRef = 0;

        {
            WorldReadLock lock(havokWorld);
            havokWorld->world->castShape(query, g_vectorfConstants_29_m128_f32_0, &hitCollector, 0);
        }

        if (hitCollector.m_hits.getSize())
        {
            hitCollector.sortHits();
            int i = 0;
            if (i < hitCollector.getNumHits())
            {
                // Fetch the current hit buffer on each iteration. Keep the byte offset
                // separate from the count so a skipped hit advances both.
                ptrdiff_t offset = 0;
                do
                {
                    if (!arHeightFromStrayedReference)
                        break;
                    const hknpCollisionResult& hit = *hkAddByteOffset(hitCollector.getHits(), offset);
                    result = hit.hitBody.filter.layer == 1;
                    if (!result)
                    {
                        hknpWorld* world = havokWorld->world;
                        bhkCollisionObject* collisionObject = world->getBody(hit.hitBody.m_bodyId).collisionObject;
                        if (!collisionObject)
                            continue;

                        NiAVObject* sceneObject = collisionObject->sceneObject;
                        if (pSkyCell)
                        {
                            NiNode* skyRoot = pSkyCell->Get3D();
                            bool bInCell = false;
                            for (NiAVObject* ancestor = sceneObject; ancestor; ancestor = ancestor->parent)
                            {
                                if (ancestor == cellRoot || ancestor == skyRoot)
                                {
                                    bInCell = true;
                                    break;
                                }
                            }
                            if (!bInCell)
                                continue;
                        }

                        TESObjectREFR* ptestRef = TESObjectREFR::FindReferenceFor3D(sceneObject);
                        if (!ptestRef || !ptestRef->QFormFlag(4))
                            continue;

                        bool usable = true;
                        TESWorldSpace* worldSpace = ptestRef->GetWorldspace();
                        if (worldSpace)
                        {
                            const float extent = ptestRef->GetObjectReference()->GetBoundSize() * ptestRef->GetScale();
                            const float fX = ptestRef->data.Location.x;
                            const int firstX = WorldToCellCoord(fX - extent);
                            const float fY = ptestRef->data.Location.y;
                            const int firstY = WorldToCellCoord(fY - extent);
                            const int lastX = WorldToCellCoord(fX + extent);
                            const int lastY = WorldToCellCoord(fY + extent);
                            if (lastX - firstX < 2 || lastY - firstY < 2)
                            {
                                for (int x = firstX; usable && x <= lastX; ++x)
                                {
                                    for (int y = firstY; usable && y <= lastY; ++y)
                                    {
                                        const unsigned int key =
                                            (static_cast<unsigned int>(static_cast<short>(x)) << 16) |
                                            static_cast<unsigned short>(y);
                                        usable = false;
                                        TESObjectCELL* cell = worldSpace->GetCellFromKey(key);
                                        if (cell)
                                        {
                                            TESObjectLAND* land = cell->GetLand();
                                            if (land)
                                            {
                                                usable = land->IsLandMarkedHiRes();
                                                if (!WarnedRef.tree.Contains(ptestRef) && !usable)
                                                {
                                                    WarnedRef.tree.SetAtImpl(ptestRef, ptestRef);
                                                    arHeightFromStrayedReference = usable;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (!usable)
                            continue;

                        aspPickedRef = ptestRef;
                        result = true;
                    }

                    hknpWorld* world = havokWorld->world;
                    if (world->isBodyValid(hit.hitBody.m_bodyId))
                    {
                        const unsigned int material = bhkUtilFunctions::GetMaterialForShape(
                            world->getBody(hit.hitBody.m_bodyId).shape, hit.hitBody.m_shapeKey);
                        aMaterialID = bhkUtilFunctions::AddTagForMaterial(pMaterialProperties, material);
                    }

                    {
                        const float fraction = hit.fraction;
                        const __m128 rayFraction = _mm_shuffle_ps(query.ray.m_direction.m_quad, query.ray.m_direction.m_quad, 0xff);
                        __m128 fracVec = _mm_load_ss(&fraction);
                        fracVec = _mm_shuffle_ps(fracVec, fracVec, 0);
                        const __m128 isZeroFraction = _mm_cmpeq_ps(rayFraction, zero);
                        const __m128 rb = _mm_rcp_ps(rayFraction);
                        const __m128 two = *reinterpret_cast<const __m128*>(hkMath::hkSse_floatTwo);
                        const __m128 refined = _mm_mul_ps(_mm_sub_ps(two, _mm_mul_ps(rb, rayFraction)), rb);
                        const float dz = _mm_cvtss_f32(_mm_andnot_ps(isZeroFraction, _mm_mul_ps(refined, fracVec)));
                        arPoint.z = arPoint.z - (dz * fCastLen + fRadius);
                    }
                    break;
                } while (++i, offset += sizeof(hknpCollisionResult), i < hitCollector.getNumHits());
            }
        }
    }
    return result;
}
