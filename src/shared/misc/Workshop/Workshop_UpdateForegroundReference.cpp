#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "Workshop_ContextData.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/BGSKeyword.h"
#include "types/BGSPrimitive.h"
#include "types/ExtraDataList.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkGeometry.h"

enum COL_LAYER
{
    L_UNIDENTIFIED = 0x00,
    L_STATIC = 0x01,
    L_TRIGGER = 0x0c,
    L_TERRAIN = 0x0d,
    L_NONCOLLIDABLE = 0x0f,
    L_ACTORZONE = 0x16
};

static const unsigned char kFormTypeMSTT = 0x26;
static const unsigned char kFormTypeFLOR = 0x29;


class TESBoundObject : public TESForm
{
};


class hknpWorld;
class hknpBSWorld;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpBody;
class hknpShape;
class hknpShapeSignals;
class hknpShapeKeyMask;
class hknpShapeCollector;
class hknpSolverInfo;
class hknpCdBody;
struct hknpBodyIdPair;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hknpShapeCastQuery;

namespace hknpCollisionDispatchType
{
    enum Enum
    {
        NONE = 0,
        CONVEX = 1
    };
}

namespace hknpShapeType
{
    enum Enum
    {
        CONVEX = 0,
        SPHERE = 2
    };
}

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2
    };
}

class CFilter
{
public:
    unsigned int uiFilter;

    __forceinline CFilter() {}
    // @f4-second-body 0x14001f3b0
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

    // @f4-second-body 0x14013eb50
    __forceinline COL_LAYER GetLayer() const
    {
        return static_cast<COL_LAYER>(uiFilter & 0x7fu);
    }

    // @f4-second-body 0x1400234d0
    __forceinline unsigned int GetGroup() const
    {
        return uiFilter >> 16;
    }
};

struct hknpBodyIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

struct hknpMaterialId : public hknpMaterialIdBase
{
    // @f4-second-body 0x14001fa10
    __forceinline hknpMaterialId(const hknpMaterialIdBase& aOther) : hknpMaterialIdBase(aOther) {}
};

template <typename T>
class hkRelArray
{
public:
    unsigned short m_size;
    unsigned short m_offset;

    __forceinline hkRelArray() {}

    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }

    __forceinline const T* begin() const
    {
        return (reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hkcdVertex : public hkVector4f
{
};

class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    // src: PC_PDB_2019 hknpShape::FlagsEnum, hknpShape::m_flags (hkFlags<hknpShape::FlagsEnum,unsigned short>)
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 0x1,
        IS_CONVEX_POLYTOPE_SHAPE = 0x2,
        IS_COMPOSITE_SHAPE = 0x4,
        IS_HEIGHT_FIELD_SHAPE = 0x8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[8];

    // @f4-second-body 0x1401a0340
    __forceinline hknpShape(hknpCollisionDispatchType::Enum type)
        : m_properties(0)
    {
        m_dispatchType = static_cast<unsigned char>(type);
        m_numShapeKeyBits = 0;
        m_userData = 0;
        m_convexRadius = 0.0f;
        m_flags.clear();
    }

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, void*) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const unsigned int*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned int, hkContainerHeapAllocator>*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
    virtual void checkConsistency() const;
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];

protected:
    // @f4-second-body 0x1401a02f0
    __forceinline hknpConvexShape(int numVertices, float convexRadius, int sizeOfBaseClass)
        : hknpShape(hknpCollisionDispatchType::CONVEX)
    {
        m_flags.orWith(IS_CONVEX_SHAPE);
        m_convexRadius = convexRadius;
        m_vertices.m_offset = static_cast<unsigned short>(((sizeOfBaseClass + 15) & ~15) - 0x30);
        m_vertices.m_size = static_cast<unsigned short>(numVertices);
    }
};

class hknpSphereShape : public hknpConvexShape
{
protected:
    // @f4-second-body 0x1401a0370
    __forceinline hknpSphereShape(hkVector4fParameter pos, float radius)
        : hknpConvexShape(4, radius, sizeof(hknpSphereShape))
    {
        init(pos);
    }

    // @f4-second-body 0x1401a3150
    __forceinline void init(hkVector4fParameter pos)
    {
        m_flags.setAll(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES);
        hkcdVertex* __restrict verts = m_vertices.begin();
        verts[0].m_quad = pos.m_quad;
        verts[1].m_quad = pos.m_quad;
        verts[2].m_quad = pos.m_quad;
        verts[3].m_quad = pos.m_quad;
        verts[0].setInt24W(0);
        verts[1].setInt24W(0);
        verts[2].setInt24W(0);
        verts[3].setInt24W(0);
    }

public:
    // @f4-second-body 0x1401a2bd0
    static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter pos, float radius, unsigned char* buffer, int bufferSize)
    {
        (void)bufferSize;
        hknpSphereShape* shape = new (buffer) hknpSphereShape(pos, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }

    virtual hknpShapeType::Enum getType() const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    // @f4-second-body 0x14001fa30
    __forceinline hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid())
        , m_collisionFilterInfo(0u)
        , m_userData(0ull)
    {}
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;

    // @f4-second-body 0x14001f970
    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hkcdRay
{
    __forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkVector4f d;
        d.setXYZ_W(dir, fraction);
        d.zeroIfTrue(d.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
        m_origin = start;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;

    // @f4-second-body 0x140065000
    __forceinline hknpShapeCastQuery(const hknpShape& shape, hkVector4fParameter start, hkVector4fParameter end)
        : m_body(0)
    {
        m_shape = &shape;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN = 0,
        TYPE_NULL = 1,
        TYPE_GROUP = 2,
        TYPE_USER = 4
    };

    struct FilterInput;

    hkEnum<Type, unsigned char> m_type;

    // @f4-second-body 0x140064f40
    __forceinline hknpCollisionFilter(Type type)
        : m_type(type)
    {}

    // @f4-second-body 0x1400655d0
    virtual ~hknpCollisionFilter() {}
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
};

extern const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;

    // @f4-second-body 0x140064f00
    __forceinline hknpBSCustomCollisionFilter(unsigned __int64 auiCollideAgainstLayers)
        : hknpCollisionFilter(TYPE_USER)
        , CollideAgainstLayers(auiCollideAgainstLayers)
        , CustomFilter(0u)
        , IgnoreNoCollisionFlag(false)
    {}

    // @f4-second-body 0x140067830
    __forceinline void SetupQueryForCustomFilter(hknpCollisionQuery& arQuery)
    {
        CustomFilter = CFilter(arQuery.m_filterData.m_collisionFilterInfo);
        arQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        arQuery.m_filter = this;
    }

    // @f4-second-body 0x1400655c0
    virtual ~hknpBSCustomCollisionFilter() {}
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    void sortHits();
    virtual void reset();
    virtual bool hasHit() const { return !m_hits.isEmpty(); }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }
    virtual void addHit(const hknpCollisionResult& hit);

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector
{
public:
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult& hit);

    hkRefPtr<hknpBSWorld> spLatentWorld;
};

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector(const hkVector4f& arCenter);
    virtual void addHit(const hknpCollisionResult& arHit);

    hkVector4f Center;
};

class hknpWorld : public hkReferencedObject
{
public:
    void castShape(
        const hknpShapeCastQuery& query,
        const hkRotationf& queryRotation,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpBSWorld : public hknpWorld
{
};

class bhkWorld
{
public:
    unsigned char pad_00[0x60];
    hknpBSWorld* spWorldNP;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpBSWorld_markForWrite(const hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(const hknpBSWorld* apWorld);
void hknpBSWorld_markForRead(const hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(const hknpBSWorld* apWorld);

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    const hknpBSWorld* pWorld;
    MarkType eMark;

    // @f4-second-body 0x140064d40
    __forceinline bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
            {
                if (eMark == Read)
                {
                    hknpBSWorld_markForRead(pWorld);
                }
                else
                {
                    hknpBSWorld_markForWrite(pWorld);
                }
            }
        }
        else
        {
            pWorld = 0;
            eMark = Empty;
        }
    }

    // @f4-second-body 0x1400586c0
    __forceinline ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == Read)
            {
                hknpBSWorld_unmarkForRead(pWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(pWorld);
            }
            pWorld = 0;
            eMark = Empty;
        }
    }
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
bool TESObjectREFR_IsMarker(const TESObjectREFR* apThis);
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* apThis, BGSKeyword* apKeyword);
ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* apThis, ObjectRefHandle* apOut);

extern const float real_43fa0000;
extern const float fBS2HkScaleSC_Workshop;
extern const float real_3dcccccd;
extern float Workshop_UpdateForegroundReference_fcastLen_FindMagnetismRefrenceAlongLook;
extern unsigned int Workshop_UpdateForegroundReference_local_static_guard_FindMagnetismRefrenceAlongLook;
extern COL_LAYER Workshop_UpdateForegroundReference_enavCutLayer_FindMagnetismRefrenceAlongLook;
extern unsigned __int64 Workshop_UpdateForegroundReference_ulCastCollisionSC_FindMagnetismRefrenceAlongLook;

namespace Workshop
{
    bool GetNavcutCollisionLayer(COL_LAYER& arLayer);
    bool IsInteractionBlocked(const TESObjectREFR& arRefr);

    struct FindMagnetismRefrenceAlongLook
    {
        ObjectRefHandle hMagRefr;

        bool IsValid(TESObjectREFR& arRefr) const;

        __forceinline void operator()(ObjectRefHandle ahRefr)
        {
            hMagRefr = ahRefr;
        }

        __forceinline float QCastDistance() const
        {
            return real_43fa0000;
        }
    };

    // src: PC_PDB_2019 0x14022bfd0
    template <class T>
    void UpdateForegroundReference(T& arFunctor, const ContextData& arContext, bool aLineOfSight)
    {
        if (!arContext.pParentCell)
        {
            return;
        }

        bhkWorld* pWorld = arContext.pParentCell->GetHavokWorld();
        if (!pWorld || !pWorld->spWorldNP)
        {
            return;
        }

        if ((Workshop_UpdateForegroundReference_local_static_guard_FindMagnetismRefrenceAlongLook & 1u) == 0)
        {
            Workshop_UpdateForegroundReference_fcastLen_FindMagnetismRefrenceAlongLook = arFunctor.QCastDistance();
            Workshop_UpdateForegroundReference_local_static_guard_FindMagnetismRefrenceAlongLook |= 1u;
        }
        float fCastDist = Workshop_UpdateForegroundReference_fcastLen_FindMagnetismRefrenceAlongLook;

        hkVector4f hkorigin;
        hkorigin(0) = arContext.LookPos.x * fBS2HkScaleSC_Workshop;
        hkorigin(1) = arContext.LookPos.y * fBS2HkScaleSC_Workshop;
        hkorigin(2) = arContext.LookPos.z * fBS2HkScaleSC_Workshop;
        hkorigin(3) = 0.0f;

        hkVector4f hkdir;
        hkdir(0) = arContext.LookDir.x;
        hkdir(1) = arContext.LookDir.y;
        hkdir(2) = arContext.LookDir.z;
        hkdir(3) = 0.0f;

        hkVector4f endPos;
        endPos.setAddMul(hkorigin, hkdir, hkSimdFloat32(fCastDist * fBS2HkScaleSC_Workshop));

        unsigned char shapeBuffer[256];
        hknpSphereShape* pSphere = hknpSphereShape::createInPlace(
            hkVector4f::getConstant<HK_QUADREAL_0>(),
            real_3dcccccd,
            shapeBuffer,
            sizeof(shapeBuffer));

        hknpClosestUniqueBodyIdHitCollector collector(hkorigin);
        hknpShapeCastQuery query(*pSphere, hkorigin, endPos);

        if (Workshop_UpdateForegroundReference_enavCutLayer_FindMagnetismRefrenceAlongLook == L_UNIDENTIFIED)
        {
            GetNavcutCollisionLayer(Workshop_UpdateForegroundReference_enavCutLayer_FindMagnetismRefrenceAlongLook);
        }

        if ((Workshop_UpdateForegroundReference_local_static_guard_FindMagnetismRefrenceAlongLook & 2u) == 0)
        {
            Workshop_UpdateForegroundReference_local_static_guard_FindMagnetismRefrenceAlongLook |= 2u;
            Workshop_UpdateForegroundReference_ulCastCollisionSC_FindMagnetismRefrenceAlongLook = ~((1ull << Workshop_UpdateForegroundReference_enavCutLayer_FindMagnetismRefrenceAlongLook) | (1ull << L_ACTORZONE));
        }

        hknpBSCustomCollisionFilter customFilter(Workshop_UpdateForegroundReference_ulCastCollisionSC_FindMagnetismRefrenceAlongLook);
        query.m_filterData.m_collisionFilterInfo = 0x60000u;
        customFilter.SetupQueryForCustomFilter(query);

        hkRotationf rot;
        rot.setIdentity();

        {
            bhkAutoWorldMark lock(pWorld, bhkAutoWorldMark::Read);
            pWorld->spWorldNP->castShape(query, rot, &collector, 0);
        }

        bool bFound = false;
        bool bBlocked = false;
        if (collector.hasHit())
        {
            collector.sortHits();
            for (int i = 0; i < collector.getNumHits() && !bFound && !bBlocked; ++i)
            {
                const hknpCollisionResult& hit = collector.getHits()[i];
                CFilter hitFilter(hit.m_hitBodyInfo.m_shapeCollisionFilterInfo);

                bBlocked = aLineOfSight && hitFilter.GetGroup() == 7u && hitFilter.GetLayer() != L_NONCOLLIDABLE;
                if (!bBlocked)
                {
                    if (hitFilter.GetLayer() != L_TRIGGER)
                    {
                        TESObjectREFR* pRefr = TESHavokUtilities::FindBodyIdRef(*pWorld->spWorldNP, hit.m_hitBodyInfo.m_bodyId);
                        if (aLineOfSight && !pRefr && (hitFilter.GetLayer() == L_TERRAIN || hitFilter.GetLayer() == L_STATIC))
                        {
                            bBlocked = true;
                        }
                        else if (pRefr)
                        {
                            if (pRefr != TESObjectREFR_pPlayerRefr &&
                                !TESObjectREFR_IsMarker(pRefr) &&
                                !pRefr->spExtraList.pPtr->GetPrimitive())
                            {
                                if (pRefr->data.pObjectReference->cFormType == kFormTypeMSTT)
                                {
                                    TESObjectREFR* pLinked = TESObjectREFR_GetLinkedRef(pRefr, 0);
                                    if (pLinked && pLinked->data.pObjectReference->cFormType == kFormTypeFLOR)
                                    {
                                        pRefr = pLinked;
                                    }
                                }

                                if (!IsInteractionBlocked(*pRefr) && arFunctor.IsValid(*pRefr))
                                {
                                    bFound = true;
                                    ObjectRefHandle hRef;
                                    arFunctor(*TESObjectREFR_GetHandle(pRefr, &hRef));
                                }
                                else
                                {
                                    bBlocked = aLineOfSight;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (!bFound)
        {
            arFunctor(BSUntypedPointerHandle_21_5_hNull);
        }
    }

    template void UpdateForegroundReference<FindMagnetismRefrenceAlongLook>(
        FindMagnetismRefrenceAlongLook& arFinder,
        const ContextData& arContext,
        bool abCheckOcclusion);
}
