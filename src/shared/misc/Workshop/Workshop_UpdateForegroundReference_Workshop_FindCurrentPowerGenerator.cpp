#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS 1
#define HKVOLATILE_SPECIAL_MEMBERS 1
#define HKMASKALIGN_SPECIAL_MEMBERS 1
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Workshop
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "Workshop_ContextData.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "shared/CFilter.h"
#include "OBJ_REFR.h"
#include "types/BGSKeyword.h"
#include "types/BGSPrimitive.h"

// src: PDB 1.10.155 (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > constructors)
template <class ObjectType, class HandleBaseType> class BSPointerHandle : public HandleBaseType
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& aHandle) : HandleBaseType(aHandle) {}
    BSPointerHandle(const BSPointerHandle& aOther) : HandleBaseType(aOther) {}
    BSPointerHandle& operator=(const BSPointerHandle& aOther)
    {
        this->iBits = aOther.iBits;
        return *this;
    }
    BSPointerHandle& operator=(const BSUntypedPointerHandle<21, 5>& aHandle)
    {
        this->iBits = aHandle.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (bhkAutoWorldMark::UseEmptyMarks: the thread-local mark byte)
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
// src: PDB 1.10.155 (fBS2HkScaleSC)
extern const float fBS2HkScaleSC_Workshop;
// The function-local statics of this function, written out as the compiler generates them (guard bits,
// construction), because the checker binds only placeholders.
extern float Workshop_UpdateForegroundReference_fcastLen_FindCurrentPowerGenerator;  // fcastLen (src: PDB 1.10.155)
extern int Workshop_UpdateForegroundReference_local_static_guard_FindCurrentPowerGenerator;    // the statics' guard word (src: PDB 1.10.155)
extern unsigned __int64 Workshop_UpdateForegroundReference_ulCastCollisionSC_FindCurrentPowerGenerator;  // ulCastCollisionSC (src: PDB 1.10.155)
// src: PDB 1.10.155 (hknpBSCustomCollisionFilter::QueryFilterValueSC)
extern const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
// src: PDB 1.10.155 (hkVector4f constant HK_QUADREAL_0)
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
// src: PDB 1.10.155 (BSUntypedPointerHandle<21,5>::hNull)
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class bhkWorld;
class hknpBSWorld;
class TESObjectREFR;
// src: PDB 1.10.155 (TESObjectREFR::pPlayerRefr)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
// src: PDB 1.10.155 (fHk2BSScaleSC)
extern const float fHk2BSScaleSC_Workshop;
// src: PDB 1.10.155 (NiPoint3::ZERO)
extern const NiPoint3 NiPoint3_ZERO;
class ExtraDataList;
class TESBoundObject;
struct hknpBodyId;

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}


// src: PDB 1.10.155 (COL_LAYER)
enum COL_LAYER
{
    L_UNIDENTIFIED = 0,
    L_STATIC = 1,
    L_ANIMSTATIC = 2,
    L_TRANSPARENT = 3,
    L_CLUTTER = 4,
    L_WEAPON = 5,
    L_PROJECTILE = 6,
    L_SPELL = 7,
    L_BIPED = 8,
    L_TREES = 9,
    L_PROPS = 10,
    L_WATER = 11,
    L_TRIGGER = 12,
    L_TERRAIN = 13,
    L_TRAP = 14,
    L_NONCOLLIDABLE = 15,
    L_CLOUDTRAP = 16,
    L_GROUND = 17,
    L_PORTAL = 18,
    L_DEBRIS_SMALL = 19,
    L_DEBRIS_LARGE = 20,
    L_ACOUSTIC_SPACE = 21,
    L_ACTORZONE = 22,
    L_PROJECTILEZONE = 23,
    L_GASTRAP = 24,
    L_SHELLCASING = 25,
    L_TRANSPARENT_SMALL = 26,
    L_INVISIBLE_WALL = 27,
    L_TRANSPARENT_SMALL_ANIM = 28,
    L_CLUTTER_LARGE = 29,
    L_CHARCONTROLLER = 30,
    L_STAIRHELPER = 31,
    L_DEADBIP = 32,
    L_BIPED_NO_CC = 33,
    L_AVOIDBOX = 34,
    L_COLLISIONBOX = 35,
    L_CAMERASPHERE = 36,
    L_DOORDETECTION = 37,
    L_CONEPROJECTILE = 38,
    L_CAMERA = 39,
    L_ITEMPICKER = 40,
    L_LOS = 41,
    L_PATHINGPICK = 42,
    L_UNUSED_0 = 43,
    L_UNUSED_1 = 44,
    L_SPELLEXPLOSION = 45,
    L_DROPPINGPICK = 46,
    NUMFILTERLAYERS = 47,
    DATADEFINEDLAYERSBEGIN = 47,
    L_DATADEFINED_1 = 48,
    MAXLAYERSIZE = 64
};

extern COL_LAYER Workshop_UpdateForegroundReference_enavCutLayer_FindCurrentPowerGenerator;  // enavCutLayer (src: PDB 1.10.155)

// src: PDB 1.10.155 (hknpWorld)
class hknpWorld : public hkReferencedObject
{
public:
    void castShape(const struct hknpShapeCastQuery& aQuery, const hkRotationf& aRotation, class hknpCollisionQueryCollector* aCollector, hknpCollisionQueryCollector* aStartCollector) const;
};

// src: PDB 1.10.155 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
public:
    void markForRead() const;  // markForRead
    void unmarkForWrite() const;  // unmarkForWrite
    void unmarkForRead() const;  // unmarkForRead
};

// src: PDB 1.10.155 (bhkWorld)
class bhkWorld
{
public:
    void* pVTable;
    unsigned char unknown008[0x58];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: PDB 1.10.155 (TESObjectCELL)
class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class hknpWorld;
struct hknpBodyIdPair;
class hknpBody;
class hknpShape;

// src: PDB 1.10.155 (hknpMaterialId: the material handle and its presets); a private stand-in until include/ has the type
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (hknpBodyId: the body handle and its presets); a private stand-in until include/ has the type
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (hknpQueryFilterData: the members and the defaults); a private stand-in until include/ has the type
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (hknpCollisionQueryType: the query type enumeration); a private stand-in until include/ has the type
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: Havok 2014.1.0 SDK, hknpCollisionFilter.h (hknpCollisionFilter)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN = 0,
        TYPE_CONSTRAINT = 1,
        TYPE_GROUP = 2,
        TYPE_PAIR = 3,
        TYPE_USER = 4
    };

    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    hknpCollisionFilter(Type type) : m_type(type) {}
    virtual ~hknpCollisionFilter() {}

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkEnum<Type, hkUint8> m_type;
};


// src: PDB 1.10.155 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 aCollideAgainstLayers)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(aCollideAgainstLayers), IgnoreNoCollisionFlag(false)
    {
        CustomFilter.uiFilter = 0x60000;
    }
    virtual ~hknpBSCustomCollisionFilter() {}
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
    static const unsigned int QueryFilterValueSC;
};

// src: PDB 1.10.155 (hknpCollisionQuery: the members and the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (hkcdRay)
struct hkcdRay
{
    // src: Havok 2014.1.0 SDK, hkcdRay.inl (hkcdRay::setEndPoints)
    __forceinline void setEndPoints(const hkVector4f& aStartPoint, const hkVector4f& aEndPoint, const hkSimdFloat32& aFraction)
    {
        hkVector4f rayDirection;
        rayDirection.setSub(aEndPoint, aStartPoint);
        hkVector4f scaledDirection;
        scaledDirection.setXYZ_W(rayDirection, aFraction);
        scaledDirection.zeroIfTrue(scaledDirection.equalZero());
        hkVector4f reciprocalDirection;
        reciprocalDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(scaledDirection);
        reciprocalDirection.setInt24W(int(scaledDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = scaledDirection;
        m_invDirection = reciprocalDirection;
        m_origin = aStartPoint;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: PDB 1.10.155 (hknpShapeCastQuery)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const class hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const class hknpBody*> m_body;
};

// src: PDB 1.10.155 (hkRelArray: a relative array of the element type); a private stand-in until include/ has the class
template <typename TElement>
struct hkRelArray
{
    TElement* begin() { return (TElement*)(hkUlong(this) + m_offset); }
    const TElement* begin() const { return (const TElement*)(hkUlong(this) + m_offset); }

    void _setSize(int size) { m_size = static_cast<hkUint16>(size); }
    void _setOffset(int offset) { m_offset = static_cast<hkUint16>(offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (hkcdVertex: the base vector, the assignment and getId); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (hknpCollisionDispatchType: the dispatch enumeration); a private stand-in until include/ has the type
struct hknpCollisionDispatchType
{
    enum Enum
    {
        NONE = 0,
        CONVEX = 1,
        COMPOSITE = 2,
        DISTANCE_FIELD = 3,
        USER = 4,
        NUM_TYPES = 5
    };
};

// src: PDB 1.10.155 (hknpShape: the base, the nested enumeration, members m_flags to m_properties, the constructor; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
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

    hknpShape(hknpCollisionDispatchType::Enum dispatchType);
    virtual ~hknpShape();

    void init(hknpCollisionDispatchType::Enum dispatchType);

    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 0x1401a0340
inline hknpShape::hknpShape(hknpCollisionDispatchType::Enum dispatchType)
{
    init(dispatchType);
}

// src: PC_PDB_2019 0x1401a3130
inline void hknpShape::init(hknpCollisionDispatchType::Enum dispatchType)
{
    m_properties = 0;
    m_dispatchType = static_cast<hkUint8>(dispatchType);
    m_numShapeKeyBits = 0;
    m_userData = 0;
    m_convexRadius = 0.0f;
    m_flags.clear();
}

// src: PDB 1.10.155 (hknpConvexShape: the base, member m_vertices, the constructor and init; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass);
    virtual ~hknpConvexShape();

    void init(int numVertices, float radius, int sizeOfBaseClass);

    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 0x1401a02f0
inline hknpConvexShape::hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass)
    : hknpShape(hknpCollisionDispatchType::CONVEX)
{
    init(numVertices, radius, sizeOfBaseClass);
}

// src: PDB 1.10.155 0x1401a3100
inline void hknpConvexShape::init(int numVertices, float radius, int sizeOfBaseClass)
{
    m_flags.orWith(IS_CONVEX_SHAPE);
    m_convexRadius = radius;
    m_vertices._setOffset(((sizeOfBaseClass + 15) & ~15) - sizeof(hknpShape));
    m_vertices._setSize(numVertices);
}

// src: PDB 1.10.155 (hknpSphereShape: the base, the constructor, init and createInPlace); a private stand-in until include/ has the class
class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& center, float radius);
    virtual ~hknpSphereShape();

    static hknpSphereShape* createInPlace(const hkVector4f& aCenter, float aRadius, unsigned char* apBuffer, int aBufferSize)
    {
        if (apBuffer)
        {
            hknpSphereShape* pShape = new (apBuffer) hknpSphereShape(aCenter, aRadius);
            pShape->setMemorySizeAndFlags(0);
            return pShape;
        }
        return 0;
    }

protected:
    void init(const hkVector4f& center);
};

// src: PDB 1.10.155 0x1401a0370
inline hknpSphereShape::hknpSphereShape(const hkVector4f& center, float radius)
    : hknpConvexShape(4, radius, sizeof(hknpSphereShape))
{
    init(center);
}

// src: PC_PDB_2019 0x1401a3150
inline void hknpSphereShape::init(const hkVector4f& center)
{
    m_flags.setAll(static_cast<hkUint16>(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES));
    hkcdVertex* vertices = m_vertices.begin();
    vertices[0].assign(center);
    vertices[1].assign(center);
    vertices[2].assign(center);
    vertices[3].assign(center);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(0);
    vertices[2].setInt24W(0);
    vertices[3].setInt24W(0);
}

// src: PDB 1.10.155 (hknpCollisionResult: the nested body information, the members and the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& aHit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

// src: PDB 1.10.155 (hknpAllHitsCollector)
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpAllHitsCollector() {}
    virtual void reset() {}
    virtual void addHit(const hknpCollisionResult& aHit) {}
    virtual bool hasHit() const { return m_hits.getSize() != 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }
    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

// src: PDB 1.10.155 (hknpUniqueBodyIdHitCollector)
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector
{
public:
    virtual ~hknpUniqueBodyIdHitCollector();

    hkRefPtr<hknpBSWorld> spLatentWorld;
};

// src: PDB 1.10.155 (hknpClosestUniqueBodyIdHitCollector)
class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector(const hkVector4f& aCenter);

    hkVector4f Center;
};

// src: PDB 1.10.155 (TESBoundObject)
class TESBoundObject
{
public:
    void* pVTable;
    unsigned char unknown008[0x12];
    unsigned char cFormType;
};


// src: PDB 1.10.155 (ExtraDataList)
class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
};

// src: PDB 1.10.155 (TESObjectREFR)
class TESObjectREFR
{
public:
    void* pVTable;
    unsigned char unknown008[0xb8];
    OBJ_REFR data;
    unsigned char unknown0f0[0x10];
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;

    bool IsMarker() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

};


struct bhkWorldReadLock
{
    enum Mode { kRead, kWrite, kNone };
    bhkWorldReadLock(bhkWorld* apWorld) : eMode(kRead)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld ? apWorld->spWorldNP.val() : 0;
            if (pWorld) pWorld->markForRead();
        } else { pWorld = 0; eMode = kNone; }
    }
    ~bhkWorldReadLock()
    {
        if (pWorld) {
            if (eMode == kRead) pWorld->unmarkForRead(); else pWorld->unmarkForWrite();
        }
    }
    hknpBSWorld* pWorld;
    Mode eMode;
};

namespace Workshop
{
// src: PDB 1.10.155 (Workshop::FindCurrentPowerGenerator: IsValid, QCastDistance and the call operator)
struct FindCurrentPowerGenerator
{
    bool IsValid(TESObjectREFR& arRef) const;
    float QCastDistance() const { return 600.0f; }
    void operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, const NiPoint3& arPoint);
};

bool GetNavcutCollisionLayer(COL_LAYER& aLayer);
bool IsInteractionBlocked(const TESObjectREFR& arRef);

// src: PC_PDB_2019 0x14022b970
template <class TFunctor>
void UpdateForegroundReference(TFunctor& arFunctor, const ContextData& arContext, bool aLineOfSight)
{
    if (!arContext.pParentCell)
    {
        return;
    }

    bhkWorld* pWorld = arContext.pParentCell->GetbhkWorld(); // the physics world, held across the calls below
    if (!pWorld || !pWorld->spWorldNP.val())
    {
        return;
    }

    if ((Workshop_UpdateForegroundReference_local_static_guard_FindCurrentPowerGenerator & 1) == 0)
    {
        Workshop_UpdateForegroundReference_fcastLen_FindCurrentPowerGenerator = arFunctor.QCastDistance();
        Workshop_UpdateForegroundReference_local_static_guard_FindCurrentPowerGenerator |= 1;
    }
    const float fcastLen = Workshop_UpdateForegroundReference_fcastLen_FindCurrentPowerGenerator;

    hkVector4f hkorigin;
    hkorigin.m_quad.m128_f32[0] = arContext.LookPos.x * fBS2HkScaleSC_Workshop;
    hkorigin.m_quad.m128_f32[1] = arContext.LookPos.y * fBS2HkScaleSC_Workshop;
    hkorigin.m_quad.m128_f32[2] = arContext.LookPos.z * fBS2HkScaleSC_Workshop;
    hkorigin.m_quad.m128_f32[3] = 0.0f;

    hkVector4f hkdir;
    hkdir.m_quad.m128_f32[0] = arContext.LookDir.x;
    hkdir.m_quad.m128_f32[1] = arContext.LookDir.y;
    hkdir.m_quad.m128_f32[2] = arContext.LookDir.z;
    hkdir.m_quad.m128_f32[3] = 0.0f;


    hkVector4f hkendpoint; // Q14: the cast endpoint, kept for the bytes (the PDB lists no such local)
    hkendpoint.setAddMul(hkorigin, hkdir, hkSimdFloat32(fcastLen * fBS2HkScaleSC_Workshop));

    unsigned char shapeBuffer[256];
    hknpSphereShape* pSphere = hknpSphereShape::createInPlace(g_vectorfConstants_2_m128_f32_0, 0.1f, shapeBuffer, sizeof(shapeBuffer));

    hknpClosestUniqueBodyIdHitCollector collector(hkorigin);

    hknpShapeCastQuery query;
    query.m_shape = pSphere;
    query.m_accuracy = 0.001f;
    query.m_body = 0;
    query.m_startTolerance = 0.0f;
    query.m_hitTolerance = 0.0f;
    query.m_ray.setEndPoints(hkorigin, hkendpoint, hkSimdFloat32(1.0f));

    if (Workshop_UpdateForegroundReference_enavCutLayer_FindCurrentPowerGenerator == 0)
    {
        GetNavcutCollisionLayer(Workshop_UpdateForegroundReference_enavCutLayer_FindCurrentPowerGenerator);
    }

    if ((Workshop_UpdateForegroundReference_local_static_guard_FindCurrentPowerGenerator & 2) == 0)
    {
        Workshop_UpdateForegroundReference_local_static_guard_FindCurrentPowerGenerator |= 2;
        Workshop_UpdateForegroundReference_ulCastCollisionSC_FindCurrentPowerGenerator = ~((1ULL << Workshop_UpdateForegroundReference_enavCutLayer_FindCurrentPowerGenerator) | (1ULL << L_ACTORZONE));
    }
    const unsigned __int64 ulCastCollisionSC = Workshop_UpdateForegroundReference_ulCastCollisionSC_FindCurrentPowerGenerator;

    hkRotationf rot = hkRotationf::getIdentity();

    hknpBSCustomCollisionFilter customFilter(ulCastCollisionSC);
    query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    query.m_filter = &customFilter;

    {
        bhkWorldReadLock kLock(pWorld);
        pWorld->spWorldNP.val()->castShape(query, rot, &collector, 0);
    }

    NiPoint3 hitLocation;
    bool bFound = false;
    bool bStop = false;

    if (collector.getNumHits() != 0)
    {
        collector.sortHits();

        for (int i = 0; i < collector.getNumHits() && !bFound && !bStop; ++i)
        {
            const hknpCollisionResult& arHit = collector.getHits()[i];
            CFilter kFilter; // the hit body's collision filter word (a one-member struct, as in the PDB)
            kFilter.uiFilter = arHit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
            bStop = aLineOfSight && (kFilter.uiFilter & 0xFFFF0000) == 0x70000 && (kFilter.uiFilter & 0x7F) != 0xF;
            if (!bStop && (kFilter.uiFilter & 0x7F) != 0xC)
            {
                TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->spWorldNP.val(), arHit.m_hitBodyInfo.m_bodyId);
                if (aLineOfSight && !pRef && ((kFilter.uiFilter & 0x7F) == 0xD || (kFilter.uiFilter & 0x7F) == 1))
                {
                    bStop = true;
                }
                else if (pRef && pRef != TESObjectREFR_pPlayerRefr && !pRef->IsMarker() && !pRef->spExtraList.pPtr->GetPrimitive())
                {
                    if (pRef->data.pObjectReference->cFormType == 0x26)
                    {
                        TESObjectREFR* pLinkedRef = pRef->GetLinkedRef(0);
                        if (pLinkedRef && pLinkedRef->data.pObjectReference->cFormType == 0x29)
                        {
                            pRef = pLinkedRef;
                        }
                    }
                    if (!IsInteractionBlocked(*pRef) && arFunctor.IsValid(*pRef))
                    {
                        hkVector4f hitPos = arHit.m_position;
                        float fX = hitPos.getComponent(0).getReal();
                        hitLocation.x = fX * fHk2BSScaleSC_Workshop;
                        float fY = hitPos.getComponent(1).getReal();
                        hitLocation.y = fY * fHk2BSScaleSC_Workshop;
                        float fZ = hitPos.getComponent(2).getReal();
                        hitLocation.z = fZ * fHk2BSScaleSC_Workshop;
                        bFound = true;
                        arFunctor(pRef->GetHandle(), hitLocation);
                    }
                    else
                    {
                        bStop = aLineOfSight;
                    }
                }
            }
        }
    }

    if (!bFound)
    {
        arFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull), NiPoint3_ZERO);
    }
}


template void UpdateForegroundReference<FindCurrentPowerGenerator>(FindCurrentPowerGenerator& arFunctor, const ContextData& arContext, bool aLineOfSight);

} // namespace Workshop
