#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "f4_common.h"
#include "hkcdRay.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "shared/hknpQueryFilterData.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/hkRefCountedProperties.h"

class TESObjectCELL;
class hknpBSWorld;

class BSTEventSinkSlot30 { public: virtual ~BSTEventSinkSlot30(); };
class BSTEventSinkSlot38 { public: virtual ~BSTEventSinkSlot38(); };
class BSTEventSinkSlot40 { public: virtual ~BSTEventSinkSlot40(); };
class AnimationGraphHolderSlot48 { public: virtual ~AnimationGraphHolderSlot48(); };

class KeywordFormBaseSlot50
{
public:
    virtual ~KeywordFormBaseSlot50();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkSlot30, public BSTEventSinkSlot38,
                      public BSTEventSinkSlot40, public AnimationGraphHolderSlot48, public KeywordFormBaseSlot50
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    // Q14: the reference as an actor, or null (actors are form type 0x41)
    TESObjectREFR* AsActor() { return cFormType == 0x41 ? this : 0; }
    bool IsSpline() const;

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

private:
    static TESObjectREFR* pPlayerRefr;

    friend bool IsPlayerRef(const TESObjectREFR* apRef);
};

// Q14: reads the player reference the way the engine's inline accessor does
inline bool IsPlayerRef(const TESObjectREFR* apRef)
{
    return apRef == TESObjectREFR::pPlayerRefr;
}

BGSKeyword* PowerArmor_GetFurnitureKeyword();

class bhkWorld
{
public:
    virtual ~bhkWorld();

    uint64_t unk08;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* pWorld;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class ExteriorCellSingleton
{
public:
    bhkWorld* pHavokWorld;
};

extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;   // ExteriorCellSingleton::pInstanceS

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle(value) {}
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle(value) {}
};

namespace bhkUtilFunctions
{
    NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

void hknpBSWorld_markForRead(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkReal radius)
    {
        m_properties = 0;
        m_flags = 0x111;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
        m_convexRadius = radius;
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_unk28;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkReal radius) : hknpShape(radius)
    {
        m_numVertices = 4;
        m_verticesOffset = 0x10;
    }

    hkUint16 m_numVertices;
    hkUint16 m_verticesOffset;
    hkUint32 m_unk34;
    hkUint64 m_unk38;
};

class hknpSphereShape : public hknpConvexShape
{
public:
    virtual ~hknpSphereShape();

    hknpSphereShape(hkVector4fParameter center, hkReal radius) : hknpConvexShape(radius)
    {
        m_inlineVertices[0] = center;
        m_inlineVertices[1] = center;
        m_inlineVertices[2] = center;
        m_inlineVertices[3] = center;
        m_inlineVertices[0].setInt24W(0);
        m_inlineVertices[1].setInt24W(0);
        m_inlineVertices[2].setInt24W(0);
        m_inlineVertices[3].setInt24W(0);
    }

    hkVector4f m_inlineVertices[4];
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type { TYPE_UNKNOWN = 0, TYPE_USER = 4 };
    virtual ~hknpCollisionFilter() {}

    hkEnum<Type, hkUint8> m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter() {}

    hknpBSCustomCollisionFilter(hkUint64 aMask)
    {
        m_type = TYPE_USER;
        m_mask = aMask;
        m_enabled = false;
        m_flags = 0x60000;
    }

    hkUint64 m_mask;
    hkUint32 m_flags;
    bool m_enabled;
};


struct hknpBodyPair
{
    hkUint32 m_a;
    hkUint32 m_b;
};

extern const float real_3a83126f;

struct hknpShapeCastQuery
{
    hknpShapeCastQuery(const hknpShape& shape, hkVector4fParameter start, hkVector4fParameter end)
    {
        m_shape = &shape;
        m_filterData.m_collisionFilterInfo = 0;
        m_filterData.m_userData = 0;
        m_filter = 0;
        m_filterData.m_materialId = 0xffff;
        m_levelOfDetail = 0;
        m_accuracy = real_3a83126f;
        m_unk70 = 0;
        hkVector4f dir;
        dir.setSub(end, start);
        m_bodies.m_a = 0;
        m_bodies.m_b = 0;
        m_ray.m_direction.setXYZ_W(dir, hkVector4f::getConstant<HK_QUADREAL_1>());
        m_ray.m_direction.zeroIfTrue(m_ray.m_direction.equalZero());
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(m_ray.m_direction);
        invDir.setInt24W(m_ray.m_direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_ray.m_invDirection = invDir;
        m_ray.m_origin = start;
    }

    class hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    const hknpShape* m_shape;
    hkcdRay m_ray;
    hkReal m_accuracy;
    hknpBodyPair m_bodies;
    hkUint64 m_unk70;
};

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED = 0 };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()
        {
            m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId(hknpMaterialId::InvalidValue);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hknpCollisionResult()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() { m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>(); }

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    // Q14: forced inline, as the Havok SDK declares the collector constructor and destructor (HK_FORCE_INLINE)
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }
    virtual void reset()
    {
        m_hits.clear();
        hknpCollisionQueryCollector::reset();
    }

    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpWorld
{
public:
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& rotation, hknpCollisionQueryCollector* collector,
                   hknpCollisionQueryCollector* startCollector) const;
};

class hknpBSWorld : public hknpWorld
{
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // the thread's Havok write-scope flag
extern __declspec(thread) uint32_t etMemContextS;    // the thread's memory context

// Q14: the thread's memory context, set for a scope
struct ScopedMemoryContext
{
    ScopedMemoryContext(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

// Q14: the world read-lock scope, written out as the engine's inline locker
struct WorldReadLocker
{
    WorldReadLocker(bhkWorld* apWorld)
    {
        iMode = 0;
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld->pWorld;
            if (pWorld)
                hknpBSWorld_markForRead(pWorld);
        } else {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~WorldReadLocker()
    {
        if (pWorld) {
            if (!iMode)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

extern const float fBS2HkScaleSC_BGSInteractionUtils;   // 0x1458d4744
extern const float fFurnitureCurbHeightPerc_uValue_str;   // the share of the actor height the cast is raised by (0.1)
extern const hkUint32 hknpBSCustomCollisionFilter_QueryFilterValueSC;

namespace InteractionUtils
{
    bool SphereCast(const NiPoint3& arStartNiPtC, const NiPoint3& arEndNiPtC, bool abForEntryC,
                    const TESObjectREFR& arInteractionRefC, float afActorDiameter, float afActorHeight,
                    bool abCollideWithPlayer, TESObjectREFR** appHitRefrOut, bool abFullLengthCast);
}

// src: PC_PDB_2019 0x14019a200
bool InteractionUtils::SphereCast(const NiPoint3& arStartNiPtC, const NiPoint3& arEndNiPtC, bool abForEntryC,
                                  const TESObjectREFR& arInteractionRefC, float afActorDiameter, float afActorHeight,
                                  bool abCollideWithPlayer, TESObjectREFR** appHitRefrOut, bool abFullLengthCast)
{
    bool bHit = false;
    NiPoint3 start = arStartNiPtC;
    NiPoint3 end = arEndNiPtC;
    NiPoint3 dir = end - start;
    float fLength = dir.UnitizeGetLength();
    if (fLength > afActorDiameter) {
        if (!abFullLengthCast) {
            dir *= afActorDiameter;
            if (abForEntryC)
                end -= dir;
            else
                start += dir;
        }
        float fZOffset = fFurnitureCurbHeightPerc_uValue_str * afActorHeight + afActorDiameter;
        start.z += fZOffset;
        end.z += fZOffset;

        __declspec(align(16)) hkUint8 shapeBuffer[0x100];
        hknpSphereShape* pShape = new (shapeBuffer) hknpSphereShape(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                                    afActorDiameter * 0.5f * fBS2HkScaleSC_BGSInteractionUtils);
        pShape->setMemorySizeAndFlags(0);

        float fScale = fBS2HkScaleSC_BGSInteractionUtils;
        hkVector4f startHk;
        startHk(3) = 0.0f;
        hkVector4f endHk;
        endHk(3) = 0.0f;
        startHk(0) = start.x * fScale;
        startHk(1) = start.y * fScale;
        endHk(0) = end.x * fScale;
        startHk(2) = start.z * fScale;
        endHk(1) = end.y * fScale;
        endHk(2) = end.z * fScale;

        hknpShapeCastQuery shapeCastQuery(*pShape, startHk, endHk);

        TESObjectCELL* pCell = arInteractionRefC.pParentCell;
        bhkWorld* pWorld = pCell ? pCell->GetHavokWorld() : BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pHavokWorld;
        if (pWorld) {
            hknpBSWorld* pHkWorld = pWorld->pWorld;
            if (pHkWorld) {
                hknpBSCustomCollisionFilter customFilter(0xb5c02650eULL);
                shapeCastQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
                shapeCastQuery.m_filter = &customFilter;

                hknpAllHitsCollector col;
                {
                    ScopedMemoryContext context(0x33);
                    WorldReadLocker locker(pWorld);
                    hkRotationf rot;
                    rot.setIdentity();
                    pHkWorld->castShape(shapeCastQuery, rot, &col, 0);
                }

                if (col.getNumHits()) {
                    col.sortHits();
                    int i = 0;
                    NiPointer<TESObjectREFR> spHitRef;
                    ptrdiff_t hitOff = 0;
                    for (; !bHit && i < col.getNumHits(); ++i, hitOff += sizeof(hknpCollisionResult)) {
                        const hknpCollisionResult* pHit = (const hknpCollisionResult*)((const char*)col.getHits() + hitOff);
                        NiAVObject* p3D = bhkUtilFunctions::GetAVObjectFromBodyID(*pHkWorld, pHit->m_hitBodyInfo.m_bodyId);
                        if (p3D) {
                            spHitRef = TESObjectREFR::FindReferenceFor3D(p3D);
                            if (spHitRef != &arInteractionRefC &&
                                (!spHitRef || !spHitRef->AsActor() || (abCollideWithPlayer && IsPlayerRef(spHitRef)))) {
                                bHit = true;
                                if (spHitRef && (spHitRef->IsSpline() ||
                                                 spHitRef->HasKeyword(PowerArmor_GetFurnitureKeyword(), 0)))
                                    bHit = false;
                                else {
                                    if (appHitRefrOut)
                                        *appHitRefrOut = spHitRef;
                                    break;
                                }
                            } else {
                                bHit = false;
                            }
                        }
                    }

                }
            }
        }
    }
    return bHit;
}

