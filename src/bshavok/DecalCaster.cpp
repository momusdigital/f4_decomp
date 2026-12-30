// Functions of bshavok/DecalCaster in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3A.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "shared/CFilter.h"
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141da5810  bshavok/DecalCaster.cpp:35
extern float real_43800000;

float DecalCaster_QLargeDecalWidth()
{
    return real_43800000;
}

// @f4 0x141da5820  bshavok/DecalCaster.cpp:36
extern float real_42000000;

float DecalCaster_QSmallDecalWidth()
{
    return real_42000000;
}

// @f4 0x141da5830  bshavok/DecalCaster.cpp:46
// DecalCaster_GenerateDecalLayerCollisions: choose a bit mask for the given variant and, when requested,
// clear the reserved bit groups from it.
uint64_t DecalCaster_GenerateDecalLayerCollisions(int index, bool filter)
{
    uint64_t mask = 0;
    switch (index)
    {
    case 0:
        mask = 0x20026636ULL;
        break;
    case 1:
        mask = 0x340000100ULL;
        break;
    }

    if (filter)
        return mask & 0xfffffffcfffffeffULL;
    return mask;
}

// @f4 0x141da5870  bshavok/DecalCaster.cpp:108
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_DecalCaster_ShapeCast {
#define HKVOLATILE_SPECIAL_MEMBERS

// Game units to Havok units (fBS2HkScaleSC, vBS2HkScaleSC_DecalCaster).  // src: PC_PDB_2019 (data_names)
extern const float fBS2HkScaleSC_DecalCaster;
extern const __m128 vBS2HkScaleSC_DecalCaster;
// Filter info the shape cast asks for.  // src: reasoned
extern const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
// Start value of the cast's float after the ray.  // src: reasoned
extern const float real_3a83126f;
// Set while this thread already holds the physics world's lock.  // src: reasoned
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // set while this thread already holds the physics world lock

namespace DirectX
{
struct XMVECTORI32
{
    union
    {
        int i[4];
        __m128 v;
    };
};
extern const XMVECTORI32 g_XMMask3;
}   // namespace DirectX

// src: PC_PDB_2019 (hknpShape and its bases)
class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkUint16 aFlags, hkUint8 aeDispatchType)
        : m_properties(0)
    {
        m_flags = aFlags;
        m_numShapeKeyBits = 0;
        m_dispatchType = aeDispatchType;
        m_userData = 0;
    }

    virtual int getType() const = 0;

    hkUint16 m_flags;           // 0x10
    hkUint8 m_numShapeKeyBits;  // 0x12
    hkUint8 m_dispatchType;     // 0x13
    hkReal m_convexRadius;      // 0x14
    hkUint64 m_userData;        // 0x18
    hkRefCountedProperties* m_properties;         // 0x20
    void* m_mutationSignals;    // 0x28
};

// The size of an array kept at the end of the object and its offset from this field.
template <typename T>
class hkRelArray
{
public:
    T* begin() const { return (T*)((char*)this + m_offset); }

    unsigned short m_size;     // 0x00
    unsigned short m_offset;   // 0x02
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkUint16 aFlags, int aiNumVertices, hkReal afRadius, int aiVertexOffset)
        : hknpShape(aFlags, 1)
    {
        m_convexRadius = afRadius;
        m_vertices.m_size = (unsigned short)aiNumVertices;
        m_vertices.m_offset = (unsigned short)aiVertexOffset;
    }

    hkVector4f* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkVector4f> m_vertices;   // 0x30
    hkUint32 m_reserved[3];              // 0x34
};

class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(hkVector4fParameter center, hkReal afRadius)
        : hknpConvexShape(0x111, 4, afRadius, sizeof(hkVector4f))
    {
        hkVector4f* pVertices = getVertices();
        pVertices[0] = center;
        pVertices[1] = center;
        pVertices[2] = center;
        pVertices[3] = center;
        pVertices[0].m_quad.m128_f32[3] = 0.5f;
        pVertices[1].m_quad.m128_f32[3] = 0.5f;
        pVertices[2].m_quad.m128_f32[3] = 0.5f;
        pVertices[3].m_quad.m128_f32[3] = 0.5f;
    }

    virtual int getType() const;
};

// src: PC_PDB_2019 (hknpCollisionFilter)
class hknpCollisionFilter
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type aeType) : m_memSizeAndRefCount(0xFFFF0001), m_type((unsigned char)aeType) {}

    virtual const void* getInterface(hkUint32 auiId) const;

    hkUint32 m_memSizeAndRefCount;   // 0x08
    hkUint32 m_reserved;             // 0x0c
    unsigned char m_type;            // 0x10
};


// src: PC_PDB_2019 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 auiCollideAgainstLayers, unsigned int auiFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(auiCollideAgainstLayers), IgnoreNoCollisionFlag(false)
    {
        CustomFilter.uiFilter = auiFilter;
    }

    unsigned __int64 CollideAgainstLayers;   // 0x18
    CFilter CustomFilter;                    // 0x20
    bool IgnoreNoCollisionFlag;              // 0x24
};

// src: PC_PDB_2019 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xFFFF), m_userData(0) {}

    unsigned short m_materialId;          // 0x00
    unsigned int m_collisionFilterInfo;   // 0x04
    unsigned __int64 m_userData;          // 0x08
};

// src: PC_PDB_2019 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery() : m_filter(0), m_levelOfDetail(0) {}

    hknpCollisionFilter* m_filter;      // 0x00
    hknpQueryFilterData m_filterData;   // 0x08
    unsigned char m_levelOfDetail;      // 0x18
};

// src: reasoned (hkcdRay)
struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
        direction.zeroIfTrue(direction.equalZero());
        hkVector4f invDirection;
        invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        invDirection.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_origin = start;
        m_direction = direction;
        m_invDirection = invDirection;
    }

    hkVector4f m_origin;         // 0x00
    hkVector4f m_direction;      // 0x10
    hkVector4f m_invDirection;   // 0x20
};

// src: reasoned (hknpShapeCastQuery)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hknpShapeCastQuery(const hknpShape& arShape, hkVector4fParameter arStart, hkVector4fParameter arEnd)
        : m_shape(&arShape), m_accuracy(real_3a83126f), m_body(0)
    {
        m_extra0 = 0;
        m_extra1 = 0;
        m_ray.setEndPoints(arStart, arEnd);
    }

    const hknpShape* m_shape;   // 0x20
    hkcdRay m_ray;              // 0x30
    float m_accuracy;           // 0x60
    hkUint32 m_extra0;          // 0x64
    hkUint32 m_extra1;          // 0x68
    const hknpBody* m_body;         // 0x70
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset();                     // 0x10
    virtual void addHit();                    // 0x18
    virtual bool hasHit() const;              // 0x20
    virtual unsigned int getNumHits() const;  // 0x28

    int m_hints;                          // 0x08
    hkSimdFloat32 m_earlyOutThreshold;    // 0x10
};

// src: PC_PDB_2019 (hknpWorld)
class hknpWorld
{
public:
    void castShape(const hknpShapeCastQuery& arQuery, const hkRotationf& arOrientation,
                   hknpCollisionQueryCollector* apCollector, hknpCollisionQueryCollector* apStartCollector) const;
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
public:
    void markForRead();   // takes the read lock
    void unmarkForWrite();   // hknpBSWorld::unmarkForWrite
    void unmarkForRead();   // hknpBSWorld::unmarkForRead
};

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    void* pVTable;                // 0x00
    unsigned char cPad08[0x58];   // 0x08
    hknpBSWorld* spWorldNP;       // 0x60
};

// How the query's thread holds the physics world.  // src: reasoned
enum PhysicsWorldLock
{
    kPhysicsWorldLockRead,
    kPhysicsWorldLockWrite,
    kPhysicsWorldLockNone
};

namespace DecalCaster
{
// src: PC_PDB_2019 0x141da5870
unsigned int ShapeCast(bhkWorld* apWorld, NiPoint3A const& arFrom, NiPoint3A const& arTo, float afRadius,
                       hknpCollisionQueryCollector& arCollector, unsigned __int64 aCustomCollideLayers)
{
    if (apWorld)
    {
        unsigned char shapeBuffer[0x100];
        hknpSphereShape* pShape =
            new (shapeBuffer) hknpSphereShape(hkVector4f::getConstant<HK_QUADREAL_0>(), fBS2HkScaleSC_DecalCaster * afRadius);
        pShape->setMemorySizeAndFlags(0);

        arCollector.reset();

        hkVector4f from;
        from.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&arFrom.x), vBS2HkScaleSC_DecalCaster), DirectX::g_XMMask3.v);
        hkVector4f to;
        to.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&arTo.x), vBS2HkScaleSC_DecalCaster), DirectX::g_XMMask3.v);

        hknpShapeCastQuery query(*pShape, from, to);
        hknpBSCustomCollisionFilter customFilter(aCustomCollideLayers, 0x60000);
        query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        query.m_filter = &customFilter;

        hkRotationf rot;
        rot.setIdentity();

        hknpBSWorld* pLockWorld;
        PhysicsWorldLock eLock = kPhysicsWorldLockRead;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pLockWorld = apWorld->spWorldNP;
            if (pLockWorld)
                pLockWorld->markForRead();
        }
        else
        {
            pLockWorld = 0;
            eLock = kPhysicsWorldLockNone;
        }

        apWorld->spWorldNP->castShape(query, rot, &arCollector, 0);

        if (pLockWorld)
        {
            if (eLock == kPhysicsWorldLockRead)
                pLockWorld->unmarkForRead();
            else
                pLockWorld->unmarkForWrite();
        }
    }
    return arCollector.getNumHits();
}
}   // namespace DecalCaster
}   // namespace ns_DecalCaster_ShapeCast
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x141da5b30  bshavok/DecalCaster.cpp:150
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_DecalCaster_GetPenetrations {
#define HKVOLATILE_SPECIAL_MEMBERS

extern const float fBS2HkScaleSC_DecalCaster;     // world-to-havok scale
extern const __m128 vBS2HkScaleSC_DecalCaster;    // world-to-havok scale (vector)
extern const hkUint32 hknpBSCustomCollisionFilter_QueryFilterValueSC;  // collision filter info for the decal query

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            hkInt32 i[4];
            __m128 v;
        };
    };
    extern const XMVECTORI32 g_XMMask3;
}


template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};


class hknpShape : public hkReferencedObject
{
public:
    __forceinline hknpShape(hkUint16 flags, hkUint8 dispatchType)
    {
        m_properties = 0;
        m_flags = flags;
        m_numShapeKeyBits = 0;
        m_dispatchType = dispatchType;
        m_userData = 0;
    }

    virtual hknpShapeType::Enum getType() const = 0;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hknpConvexShape(hkUint16 flags, int numVertices, hkReal radius, int sizeOfBaseClass)
        : hknpShape(flags, 1)
    {
        m_convexRadius = radius;
        m_vertices.m_size = hkUint16(numVertices);
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - offsetof(hknpConvexShape, m_vertices));
    }

    virtual hknpShapeType::Enum getType() const;

    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
    __forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
        : hknpConvexShape(0x111, 4, radius, sizeof(hknpSphereShape))
    {
        hkcdVertex* vertices = getVertices();
        vertices[0] = (const hkcdVertex&)center;
        vertices[1] = (const hkcdVertex&)center;
        vertices[2] = (const hkcdVertex&)center;
        vertices[3] = (const hkcdVertex&)center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }

    virtual hknpShapeType::Enum getType() const;

    static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter center, hkReal radius, hkUint8* buffer)
    {
        hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
        shape->setMemorySizeAndFlags(0);
        return shape;
    }
};


struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum FilterType
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(FilterType type) : m_type(type) {}

    hkEnum<FilterType, hkUint8> m_type;
};

// Bethesda filter that only accepts the given collision layers
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(hkUint64 aCustomCollideLayers)
        : hknpCollisionFilter(TYPE_USER), uiCollideLayers(aCustomCollideLayers), bUnk24(false)
    {
        uiUnk20 = 0x60000;
    }

    virtual bool isCollisionEnabledStub() const;

    hkUint64 uiCollideLayers;   // 18
    hkUint32 uiUnk20;           // 20
    bool bUnk24;                // 24
};

struct hknpCollisionQuery
{
    hknpCollisionQuery() : m_filter(0), m_levelOfDetail(0) {}

    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& shape, hkReal maxDistance) : m_shape(&shape), m_maxDistance(maxDistance), m_body(0) {}

    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const void*> m_body;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpWorld
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryTransform, hknpCollisionQueryCollector* collector) const;
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld : public hknpWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

namespace DecalCaster
{
    void GetPenetrations(bhkWorld* apWorld, const NiPoint3A& arPos, float afRadius, hknpCollisionQueryCollector& arCollector, unsigned __int64 aCustomCollideLayers) throw();
}

// src: PC_PDB_2019 0x141da5b30
void DecalCaster::GetPenetrations(bhkWorld* apWorld, const NiPoint3A& arPos, float afRadius, hknpCollisionQueryCollector& arCollector, unsigned __int64 aCustomCollideLayers) throw()
{
    if (apWorld)
    {
        __declspec(align(16)) hkUint8 shapeBuffer[256];
        hknpSphereShape* pShape = hknpSphereShape::createInPlace(hkVector4f::getZero(), fBS2HkScaleSC_DecalCaster * afRadius, shapeBuffer);

        arCollector.reset();

        hknpClosestPointsQuery query(*pShape, 0.0f);
        hknpBSCustomCollisionFilter customFilter(aCustomCollideLayers);
        hkTransformf queryTransf;
        queryTransf.setIdentity();
        queryTransf.getTranslation().m_quad = _mm_and_ps(_mm_mul_ps(*reinterpret_cast<const __m128*>(&arPos), vBS2HkScaleSC_DecalCaster), DirectX::g_XMMask3.v);

        query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        query.m_filter = &customFilter;

        hknpBSWorld* pLockWorld = 0;
        int lockType = 0;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pLockWorld = apWorld->spWorldNP;
            if (pLockWorld)
                pLockWorld->markForRead();
        }
        else
        {
            pLockWorld = 0;
            lockType = 2;
        }

        apWorld->spWorldNP->getClosestPoints(query, queryTransf, &arCollector);

        if (pLockWorld)
        {
            if (lockType == 0)
                pLockWorld->unmarkForRead();
            else
                pLockWorld->unmarkForWrite();
        }
    }
}
}   // namespace ns_DecalCaster_GetPenetrations
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x142af7e80  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_DecalCaster;
extern float fBS2HkScaleSC_DecalCaster;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_DecalCaster()
{
    fBS2HkScaleSC_DecalCaster = 1.0f / fHk2BSScaleSC_DecalCaster;
}

// @f4 0x142af7ea0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_DecalCaster;
extern float vBS2HkScaleSC_DecalCaster;
extern float vBS2HkScaleSC_m128_f32_1_DecalCaster;
extern float vBS2HkScaleSC_m128_f32_2_DecalCaster;

void init_bhkConvert_vBS2HkScaleSC_DecalCaster()
{
	vBS2HkScaleSC_DecalCaster = fBS2HkScaleSC_DecalCaster;
	vBS2HkScaleSC_m128_f32_1_DecalCaster = fBS2HkScaleSC_DecalCaster;
	vBS2HkScaleSC_m128_f32_2_DecalCaster = fBS2HkScaleSC_DecalCaster;
}
