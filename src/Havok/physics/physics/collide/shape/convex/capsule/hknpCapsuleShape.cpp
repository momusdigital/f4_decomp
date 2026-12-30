// Functions of Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1416583f0  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:29
namespace ns_hknpCapsuleShape_createCapsuleShape {

enum DispatchTypeEnum
{
    kDispatchConvex = 1
};

class hknpShape : public hkReferencedObject
{
public:
    hkFlags<int, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 m_pad28;

protected:
    hknpShape(float radius)
    {
        m_convexRadius = radius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = kDispatchConvex;
        m_userData = 0;
    }
    hknpShape(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hknpConvexShape : public hknpShape
{
public:
    hkUint32 m_vertices;
    hkUint32 m_pad34;
    hkUint32 m_pad38;
    hkUint32 m_pad3c;

protected:
    hknpConvexShape(float radius) : hknpShape(radius)
    {
    }
};

struct hknpConvexPolytopeShapeFace
{
    hkUint16 firstIndex;
    hkUint8 numIndices;
    hkUint8 minHalfAngle;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    static int calcConvexPolytopeShapeSize(int numVertices, int numFaces, int numEdges, int objectSize);

    hkRelArray<hkVector4f> planes;
    hkRelArray<hknpConvexPolytopeShapeFace> faces;
    hkRelArray<hkUint8> indices;

protected:
    hknpConvexPolytopeShape(float radius, int numVertices, int numFaces, int numEdges)
        : hknpConvexShape(radius)
    {
        m_vertices = ((hkUint32)0x40 << 16) | (hkUint32)(hkUint16)numVertices;
        m_flags.setAll(0x103);
        planes.m_size = (hkUint16)numVertices;
        planes.m_offset = 0xb0;
        faces.m_size = (hkUint16)numFaces;
        faces.m_offset = 0x12c;
        indices.m_size = (hkUint16)numEdges;
        indices.m_offset = 0x148;
    }
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    static hknpCapsuleShape* createCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius);

    hkVector4f m_a;
    hkVector4f m_b;

protected:
    void init(const hkVector4f& a, const hkVector4f& b);

    hknpCapsuleShape(float radius, int numVertices, int numFaces, int numEdges)
        : hknpConvexPolytopeShape(radius, numVertices, numFaces, numEdges)
    {
    }
};

// src: PC_PDB_2019 0x1416583f0
hknpCapsuleShape* hknpCapsuleShape::createCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius)
{
    int numEdges = 24;
    int numFaces = 6;
    int numVertices = 8;
    int size = hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(numVertices, numFaces, numEdges, (int)sizeof(hknpCapsuleShape));
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(size);
    hknpCapsuleShape* shape;
    if (mem)
    {
        shape = new (mem) hknpCapsuleShape(radius, numVertices, numFaces, numEdges);
        shape->init(a, b);
    }
    else
    {
        shape = 0;
    }
    shape->setMemorySizeAndFlags(size);
    return shape;
}
}   // namespace ns_hknpCapsuleShape_createCapsuleShape

// @f4 0x141658510  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:39
namespace ns_hknpCapsuleShape_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag
{
    int m_finished;
};

struct hknpCapsuleShape
{
    void* m0;
    uint64_t m8;
    uint16_t m_typeAndFlags;

    hknpCapsuleShape* hknpCapsuleShape_ctor(hkFinishLoadedObjectFlag flag);
};

extern "C" void hknpConvexPolytopeShape_ctor(void*, hkFinishLoadedObjectFlag);
extern "C" uint8_t hknpCapsuleShape_vftable;

hknpCapsuleShape* hknpCapsuleShape::hknpCapsuleShape_ctor(hkFinishLoadedObjectFlag flag)
{
    hknpConvexPolytopeShape_ctor(this, flag);
    ((void**)this)[0] = &hknpCapsuleShape_vftable;
    if (flag.m_finished)
    {
        m_typeAndFlags |= (uint16_t)0x1c3;
    }
    return this;
}
}   // namespace ns_hknpCapsuleShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141658550  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:61
extern void hknpConvexPolytopeShape_calcConvexPolytopeShapeSize(uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCapsuleShape_calcSize(void)
{
  hknpConvexPolytopeShape_calcConvexPolytopeShapeSize((uint64_t)(8), (uint64_t)(6), (uint64_t)(0x18), (uint64_t)(0x70));
  return;
}

// @f4 0x141658570  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:66
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hknpCapsuleShape_getNumberOfSupportVertices()
{
    return 8;
}

// @f4 0x141658580  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:71
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCapsuleShape_getSupportVertices {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getSupportVertices@hknpCapsuleShape@@UEBAPEBVhkcdVertex@@PEAV2@H@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Convex/Capsule/hknpCapsuleShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
class hknpCapsuleShape;
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	hkVector4f m_a;
	hkVector4f m_b;
};
const hkcdVertex* hknpCapsuleShape::getSupportVertices(hkcdVertex* __restrict vertexBuffer, int bufferSize) const
{
    (hkVector4f&)vertexBuffer[0] = m_a;
    vertexBuffer[1].setInterpolate(m_a, m_b, hkSimdFloat32::fromFloat(1.0f / 7.0f));
    vertexBuffer[2].setInterpolate(m_a, m_b, hkSimdFloat32::fromFloat(2.0f / 7.0f));
    vertexBuffer[3].setInterpolate(m_a, m_b, hkSimdFloat32::fromFloat(3.0f / 7.0f));
    vertexBuffer[4].setInterpolate(m_a, m_b, hkSimdFloat32::fromFloat(4.0f / 7.0f));
    vertexBuffer[5].setInterpolate(m_a, m_b, hkSimdFloat32::fromFloat(5.0f / 7.0f));
    vertexBuffer[6].setInterpolate(m_a, m_b, hkSimdFloat32::fromFloat(6.0f / 7.0f));
    (hkVector4f&)vertexBuffer[7] = m_b;
    vertexBuffer[0].setInt24W(0);
    vertexBuffer[1].setInt24W(1);
    vertexBuffer[2].setInt24W(2);
    vertexBuffer[3].setInt24W(3);
    vertexBuffer[4].setInt24W(4);
    vertexBuffer[5].setInt24W(5);
    vertexBuffer[6].setInt24W(6);
    vertexBuffer[7].setInt24W(7);
    return vertexBuffer;
}
}   // namespace ns_hknpCapsuleShape_getSupportVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416586a0  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:176
float hknpCapsuleShape_calcMinAngleBetweenFaces()
{
    return 1.5707964f;
}

// @f4 0x1416586b0  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:181
namespace ns_hknpCapsuleShape_getSignedDistances {
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery
    {
        const hkVector4f* m_sphereCenters;
        int m_numSpheres;
        float m_spheresRadius;
        float m_maxDistance;
        int m_levelOfDetail;
    };

    struct SdfContactPoint
    {
        hkVector4f m_position;
        hkVector4f m_normal;
        float m_distance;
        unsigned short m_vertexId;
        unsigned int m_queryShapeKey;
        unsigned int m_shapeKey;
        unsigned short m_shapeTag;
    };

    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;

    hkUint16 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint32 unk28;
    hkUint32 unk2C;
};

class hknpCapsuleShape : public hknpShape
{
public:
    virtual void getSignedDistances(const hknpShape::SdfQuery& query, hknpShape::SdfContactPoint* contactsOut) const;

    hkUint32 unk30;
    hkUint32 unk34;
    hkUint32 unk38;
    hkUint32 unk3C;
    hkUint32 unk40;
    hkUint32 unk44;
    hkUint32 unk48;
    hkUint32 unk4C;
    hkVector4f m_a;
    hkVector4f m_b;
};

static __forceinline hkSimdFloat32 pointSegmentDistanceSquared(hkVector4fParameter p, hkVector4fParameter a, hkVector4fParameter b, hkVector4f& closestPointOut)
{
    hkVector4f ab;
    ab.setSub(a, b);
    hkVector4f ap;
    ap.setSub(a, p);
    hkSimdFloat32 t;
    t.setDiv(ap.dot<3>(ab), ab.lengthSquared<3>());
    t.setClampedZeroOne(t);

    hkVector4f diff;
    diff.setSubMul(ap, ab, t);
    closestPointOut.setAdd(diff, p);
    closestPointOut.setW(t);
    return diff.lengthSquared<3>();
}

// src: PC_PDB_2019 0x1416586b0
void hknpCapsuleShape::getSignedDistances(const hknpShape::SdfQuery& query, hknpShape::SdfContactPoint* contactsOut) const
{
    const hkLong numSpheres = query.m_numSpheres;
    if (numSpheres <= 0)
    {
        return;
    }

    const hkVector4f* centers = query.m_sphereCenters;
    hknpShape::SdfContactPoint* __restrict cp = contactsOut;
    for (hkLong i = 0; i < numSpheres; ++i, ++centers, ++cp)
    {
        const hkVector4f center = *centers;

        hkVector4f closest;
        pointSegmentDistanceSquared(center, m_a, m_b, closest);

        hkVector4f normal;
        normal.setSub(center, closest);
        hkSimdFloat32 dist = normal.normalizeWithLength<3>();

        hkSimdFloat32 spheresRadius;
        spheresRadius.setFromFloat(query.m_spheresRadius);
        hkSimdFloat32 convexRadius;
        convexRadius.setFromFloat(m_convexRadius);
        dist.sub(spheresRadius + convexRadius);

        dist.store<1>(&cp->m_distance);
        cp->m_position.setAddMul(closest, normal, convexRadius);
        cp->m_normal = normal;
        cp->m_shapeTag = 0xffff;
        cp->m_shapeKey = 0xffffffff;
    }
}
}   // namespace ns_hknpCapsuleShape_getSignedDistances

// @f4 0x1416588c0  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:204
namespace ns_hknpCapsuleShape_getSignedDistanceContacts {
// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/ContactPoint/hkContactPoint.h (members and distance accessors, cut to what this function uses)
class hkContactPoint
{
public:
    void setDistance(hkReal d) { m_separatingNormal(3) = d; }
    hkReal getDistance() const { return m_separatingNormal(3); }

    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

class hknpShape;

// Private stand-ins, cut to what this function uses, until include/ has them.
// src: PDB 1.10.155 (hknpCdBody size and the members at +0x28, +0x30 and +0x38)
struct hknpCdBody
{
    uint8_t unknown000[0x28];
    const unsigned int m_shapeKey;
    uint8_t unknown02c[0x4];
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h (Writer members used here)
class hkBlockStreamBase
{
public:
    class Writer
    {
    public:
        enum { BLOCK_DATA_SIZE = 0xfe0 };

    protected:
        void* allocateAndAccessNewBlock();   // src: PC_PDB_2019 0x14175e7b0

    public:
        void* m_blockStream;            // 0x00
        char* m_currentBlock;           // 0x08
        int m_currentByteLocation;      // 0x10
        int m_currentBlockNumElems;     // 0x14
    };
};

// src: Havok 2014.1.0 SDK, hkBlockStream.h (class hkBlockStream<T> and its Writer's reserve and advance, cut to what this function uses; the Writer's members are those of hkBlockStreamBaseIterators.h)
template <class T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* reserve(int numBytes = sizeof(T))
        {
            if (m_currentByteLocation + numBytes <= BLOCK_DATA_SIZE)
                return reinterpret_cast<T*>(m_currentBlock + 0x20 + m_currentByteLocation);
            return static_cast<T*>(allocateAndAccessNewBlock());
        }
        void advance(int numBytes = sizeof(T))
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }
    };
};

// src: PDB 1.10.155 (class hkLineSegmentUtil: the static capsuleCapsuleManifold with its five parameters, named as the PDB names them)
class hkLineSegmentUtil
{
public:
    static int capsuleCapsuleManifold(const hkVector4f* capsAPointsIn, hkReal capsARadius, const hkVector4f* capsBPoints, hkReal capsBRadius,
                                      hkContactPoint* points);   // src: PC_PDB_2019 0x141890ac0
};

// src: PDB 1.10.155 (class hknpShape: m_convexRadius at 0x14, getType at virtual slot 4 (+0x20) and getSignedDistanceContacts at slot 18 (+0x90); the other slots are gaps named by their offset, and the gap after m_convexRadius also stands for the derived convex bases up to 0x50, where hknpCapsuleShape's m_a begins)
class hknpShape
{
public:
    // src: PDB 1.10.155 (hknpShape::SdfContactPoint, size 0x40, members at their offsets)
    struct SdfContactPoint
    {
        hkVector4f m_position;              // 0x00
        hkVector4f m_normal;                // 0x10
        hkReal m_distance;                  // 0x20
        hkUint16 m_vertexId;                // 0x24
        unsigned int m_queryShapeKey;       // 0x28
        unsigned int m_shapeKey;            // 0x2c
        hkUint16 m_shapeTag;                // 0x30
        uint8_t unknown032[0xe];
    };

    virtual ~hknpShape();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual int getType() const;   // +0x20
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;   // src: PC_PDB_2019 0x1414d8bb0

    uint8_t unknown008[0xc];
    hkReal m_convexRadius;          // 0x14
    uint8_t unknown018[0x38];
};

// src: PDB 1.10.155 (class hknpCapsuleShape: m_a at 0x50 and m_b at 0x60, getSignedDistanceContacts overriding slot 18)
class hknpCapsuleShape : public hknpShape
{
public:
    virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;

    hkVector4f m_a;   // 0x50
    hkVector4f m_b;   // 0x60
};

// src: PC_PDB_2019 0x1416588c0
int hknpCapsuleShape::getSignedDistanceContacts(const hknpCdBody& queryBody, hkReal maxDistance, int vertexIdOffset,
                                                hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const
{
    const hknpShape* queryShape = queryBody.m_leafShape;
    if (queryShape->getType() != 3)
    {
        hknpShape::getSignedDistanceContacts(queryBody, maxDistance, vertexIdOffset, contactPointsOut);
    }
    else
    {
        const hknpCapsuleShape* queryCapsule = static_cast<const hknpCapsuleShape*>(queryShape);
        hkVector4f queryPoints[2];
        queryPoints[0]._setTransformedPos(*queryBody.m_transform, queryCapsule->m_a);
        queryPoints[1]._setTransformedPos(*queryBody.m_transform, queryCapsule->m_b);

        hkContactPoint cps[3];
        cps[0].setDistance(maxDistance);
        cps[1].setDistance(maxDistance);
        cps[2].setDistance(maxDistance);
        hkLineSegmentUtil::capsuleCapsuleManifold(queryPoints, queryCapsule->m_convexRadius, &m_a, m_convexRadius, cps);

        for (int i = 0; i < 3; i++)
        {
            if (cps[i].getDistance() < maxDistance)
            {
                SdfContactPoint* __restrict point = contactPointsOut.reserve();   // __restrict: the bytes differ without it (measured)
                point->m_position = cps[i].m_position;
                point->m_normal = cps[i].m_separatingNormal;
                point->m_distance = cps[i].getDistance();
                point->m_vertexId = static_cast<hkUint8>(i + vertexIdOffset);
                point->m_queryShapeKey = queryBody.m_shapeKey;
                point->m_shapeKey = 0xffffffff;
                point->m_shapeTag = 0xffff;
                contactPointsOut.advance();
            }
        }
    }
    return 3;
}
}   // namespace ns_hknpCapsuleShape_getSignedDistanceContacts

// @f4 0x141658a90  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.cpp:48
namespace ns_hknpCapsuleShape_buildMassProperties {
// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h,
// Common/Base/Math/Vector/hkVector4f.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;
typedef __m128 hkQuadFloat32;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};





// Private stand-ins, cut to what this function uses, until include/ has them.
// src: PC_PDB_2019 0x141658a90, 0x1414d9650, 0x1417ba120 (hknpCapsuleShape, hknpShape, hknpShape::MassConfig and
// hknpShapeUtil, named in the map's names)
// src: PDB 1.10.155 (hknpConvexShape and hknpConvexPolytopeShape, the class keywords, base classes, member names and
// offsets, parameter names)
class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig;

    // src: PC_PDB_2019 0x1414d9650
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;

    uint8_t unknown010[0x4];
    float m_convexRadius;
    uint8_t unknown018[0x18];
};

class hknpConvexShape : public hknpShape
{
public:
    uint8_t unknown030[0x10];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    uint8_t unknown040[0x10];
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    // src: PC_PDB_2019 0x141658a90
    virtual void buildMassProperties(const hknpShape::MassConfig& massConfig,
                                     hkDiagonalizedMassProperties& massPropertiesOut) const;

    hkVector4f m_a;
    hkVector4f m_b;
};

class hknpShapeUtil
{
public:
    // src: PC_PDB_2019 0x1417ba120
    static hkResult buildCapsuleMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& axisStart,
                                               const hkVector4f& axisEnd, float radius,
                                               hkDiagonalizedMassProperties& massPropertiesOut);
};

// src: PC_PDB_2019 0x141658a90 (function name)
// src: PDB 1.10.155 (parameter and local names)
void hknpCapsuleShape::buildMassProperties(const hknpShape::MassConfig& massConfig,
                                           hkDiagonalizedMassProperties& massPropertiesOut) const
{
    hkResult result =
        hknpShapeUtil::buildCapsuleMassProperties(massConfig, m_a, m_b, m_convexRadius, massPropertiesOut);
    if (result == HK_FAILURE)
    {
        hknpShape::buildMassProperties(massConfig, massPropertiesOut);
    }
}
}   // namespace ns_hknpCapsuleShape_buildMassProperties

// @f4 0x141659430  Havok/geometry/internal/algorithms/distance/hkcddistancepointline.inl:37
// src: PC_PDB_2019 0x141659430
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hknpCapsuleShape(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
