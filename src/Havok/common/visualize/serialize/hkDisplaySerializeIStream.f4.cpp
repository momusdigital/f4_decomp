// Functions of Havok/common/visualize/serialize/hkDisplaySerializeIStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkMeshBody.h"
#include "types/hkStreamReader.h"

// @f4 0x141a95130  Havok/common/visualize/serialize/hkDisplaySerializeIStream.cpp:93
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: RTTI
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

// src: RTTI
class hkMemoryMeshBody : public hkMeshBody {};

// src: RTTI
class hkResource : public hkReferencedObject {
public:
    template <class T>
    T* getContents() const;  // src: PC_PDB_2019 0x141a95a60
};

// src: RTTI
class hkObjectResource : public hkResource {};

namespace hkSerializeUtil {

struct ErrorDetails;

// src: PC_PDB_2019 hkSerializeUtil::LoadOptions
struct LoadOptions {
    LoadOptions() : unk00(0), m_classNameReg(0), m_typeInfoReg(0) {}

    int unk00;
    void* m_classNameReg;
    void* m_typeInfoReg;
};

hkObjectResource* loadOnHeap(const void* buffer, int size, ErrorDetails* error, LoadOptions options);  // src: PC_PDB_2019 0x141501130

}

// src: PC_PDB_2019 hkSphere
class hkSphere {
public:
    void LocalSet(const hkVector4f& center, float radius) {
        m_pos = center;
        m_pos.m_quad.m128_f32[3] = radius;
    }

    hkVector4f m_pos;
};

// src: RTTI
class hkDisplayGeometry : public hkReferencedObject {
public:
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

// src: PC_PDB_2019 0x1419292c0
class hkDisplayConvex : public hkDisplayGeometry {
public:
    hkDisplayConvex(hkGeometry* geometry);  // src: PC_PDB_2019 0x1419292c0
};

// src: PC_PDB_2019 0x1419280f0
class hkDisplaySphere : public hkDisplayGeometry {
public:
    hkDisplaySphere(const hkSphere& sphere, int resolution);  // src: PC_PDB_2019 0x1419280f0

    char pad70[0x20];
};

// src: PC_PDB_2019 0x141928e60
class hkDisplayCapsule : public hkDisplayGeometry {
public:
    hkDisplayCapsule(const hkVector4f& top, const hkVector4f& bottom, float radius, int sides, int segments);  // src: PC_PDB_2019 0x141928e60

    char pad70[0x30];
};

// src: PC_PDB_2019 0x141aabf00
class hkDisplayTaperedCapsule : public hkDisplayGeometry {
public:
    hkDisplayTaperedCapsule(const hkVector4f& top, const hkVector4f& bottom, float topRadius, float bottomRadius,  // src: PC_PDB_2019 0x141aabf00
                            int sides, int segments);

    char pad70[0x30];
};

// src: PC_PDB_2019 0x141aabd00
class hkDisplayCylinder : public hkDisplayGeometry {
public:
    hkDisplayCylinder(const hkVector4f& top, const hkVector4f& bottom, float radius, int sides, int segments);  // src: PC_PDB_2019 0x141aabd00

    char pad70[0x30];
};

// src: PC_PDB_2019 0x141aab250
class hkDisplayBox : public hkDisplayGeometry {
public:
    hkDisplayBox(const hkVector4f& halfExtents);  // src: PC_PDB_2019 0x141aab250

    char pad70[0x10];
};

// src: PC_PDB_2019 0x141929670
class hkDisplayAABB : public hkDisplayGeometry {
public:
    hkDisplayAABB(const hkVector4f& minExtent, const hkVector4f& maxExtent);  // src: PC_PDB_2019 0x141929670

    char pad70[0x20];
};

// src: PC_PDB_2019 0x141aa9820
class hkDisplayCone : public hkDisplayGeometry {
public:
    hkDisplayCone(float angle, float height, int segments, const hkVector4f& axis, const hkVector4f& position);  // src: PC_PDB_2019 0x141aa9820

    char pad70[0x30];
};

// src: PC_PDB_2019 0x141aa9fa0
class hkDisplaySemiCircle : public hkDisplayGeometry {
public:
    hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal, const hkVector4f& perp, float thetaMin,  // src: PC_PDB_2019 0x141aa9fa0
                        float thetaMax, float radius, int segments);

    char pad70[0x40];
};

// src: PC_PDB_2019 0x141aaa700
class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkDisplayPlane(const hkVector4f& normal, const hkVector4f& perpToNormal, const hkVector4f& center,  // src: PC_PDB_2019 0x141aaa700
                   const hkVector4f& extent);

    char pad70[0x40];
};

// src: PC_PDB_2019 0x141aaabd0
class hkDisplayMesh : public hkDisplayGeometry {
public:
    hkDisplayMesh(hkMeshBody* mesh);  // src: PC_PDB_2019 0x141aaabd0

    char pad70[0x20];
};

// src: PC_PDB_2019 0x14192a4a0
class hkDisplayWireframe : public hkDisplayGeometry {
public:
    hkDisplayWireframe();  // src: PC_PDB_2019 0x14192a4a0

    hkArray<hkVector4f> m_lines;
};

// src: PC_PDB_2019 0x1419413e0
class hkIArchive : public hkReferencedObject {
public:
    void readArrayGeneric(void* buffer, int elementSize, int numElements);  // src: PC_PDB_2019 0x1419413e0
    int readRaw(void* buffer, int numBytes);  // src: PC_PDB_2019 0x141941500
    char read8() {  // src: PC_PDB_2019 0x141a95cf0
        char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }
    int read32() {
        int value;
        readArrayGeneric(&value, 4, 1);
        return value;
    }
    float readFloat32() {  // src: PC_PDB_2019 0x1417e6930
        float value;
        readArrayGeneric(&value, 4, 1);
        return value;
    }

    hkStreamReader* m_streamReader;
    char pad18[8];
};

// src: PC_PDB_2019 0x141a94e70
class hkDisplaySerializeIStream : public hkIArchive {
public:
    void readDisplayGeometry(hkDisplayGeometry*& dg);
    void readQuadVector4(hkVector4f& v);  // src: PC_PDB_2019 0x141a94e70
    void readTransform(hkTransformf& t);  // src: PC_PDB_2019 0x141a94ea0
    void readGeometry(hkGeometry& g);  // src: PC_PDB_2019 0x141a94f90
    void readVectorArray(hkArray<hkVector4f>& a);  // src: PC_PDB_2019 0x141a95060
};

// src: PC_PDB_2019 0x141a95130
void hkDisplaySerializeIStream::readDisplayGeometry(hkDisplayGeometry*& dg)
{
    hkTransformf transform;
    switch (read8()) {
    case 6: {
        readTransform(transform);
        hkGeometry* geometry = new hkGeometry;
        readGeometry(*geometry);
        dg = new hkDisplayConvex(geometry);
        dg->m_transform = transform;
        break;
    }
    case 1: {
        readTransform(transform);
        const float radius = readFloat32();
        hkVector4f position;
        readQuadVector4(position);
        hkSphere sphere;
        sphere.LocalSet(position, radius);
        const int resolution = read32();
        read32();
        dg = new hkDisplaySphere(sphere, resolution);
        dg->m_transform = transform;
        break;
    }
    case 8: {
        readTransform(transform);
        const float radius = readFloat32();
        hkVector4f top;
        readQuadVector4(top);
        hkVector4f bottom;
        readQuadVector4(bottom);
        const int sides = read32();
        const int segments = read32();
        dg = new hkDisplayCapsule(top, bottom, radius, sides, segments);
        dg->m_transform = transform;
        break;
    }
    case 10: {
        readTransform(transform);
        const float bottomRadius = readFloat32();
        const float topRadius = readFloat32();
        hkVector4f top;
        readQuadVector4(top);
        hkVector4f bottom;
        readQuadVector4(bottom);
        const int sides = read32();
        const int segments = read32();
        dg = new hkDisplayTaperedCapsule(top, bottom, topRadius, bottomRadius, sides, segments);
        dg->m_transform = transform;
        break;
    }
    case 9: {
        readTransform(transform);
        const float radius = readFloat32();
        hkVector4f top;
        readQuadVector4(top);
        hkVector4f bottom;
        readQuadVector4(bottom);
        const int sides = read32();
        const int segments = read32();
        dg = new hkDisplayCylinder(top, bottom, radius, sides, segments);
        dg->m_transform = transform;
        break;
    }
    case 2: {
        readTransform(transform);
        hkVector4f halfExtents;
        readQuadVector4(halfExtents);
        dg = new hkDisplayBox(halfExtents);
        dg->m_transform = transform;
        break;
    }
    case 3: {
        hkVector4f minExtent;
        readQuadVector4(minExtent);
        hkVector4f maxExtent;
        readQuadVector4(maxExtent);
        dg = new hkDisplayAABB(minExtent, maxExtent);
        break;
    }
    case 4: {
        hkVector4f position;
        readQuadVector4(position);
        hkVector4f axis;
        readQuadVector4(axis);
        const float angle = readFloat32();
        const float height = readFloat32();
        const int segments = read32();
        dg = new hkDisplayCone(angle, height, segments, axis, position);
        break;
    }
    case 5: {
        hkVector4f center;
        readQuadVector4(center);
        hkVector4f normal;
        readQuadVector4(normal);
        hkVector4f perp;
        readQuadVector4(perp);
        const float radius = readFloat32();
        const float thetaMin = readFloat32();
        const float thetaMax = readFloat32();
        const int segments = read32();
        dg = new hkDisplaySemiCircle(center, normal, perp, thetaMin, thetaMax, radius, segments);
        break;
    }
    case 7: {
        hkVector4f center;
        readQuadVector4(center);
        hkVector4f normal;
        readQuadVector4(normal);
        hkVector4f perpToNormal;
        readQuadVector4(perpToNormal);
        const __m128 extent = _mm_set1_ps(readFloat32());
        hkVector4f extent3;
        extent3.m_quad = _mm_shuffle_ps(extent, _mm_unpackhi_ps(extent, extent3.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
        dg = new hkDisplayPlane(normal, perpToNormal, center, extent3);
        break;
    }
    case 11: {
        hkArray<char> meshAsTagfile;
        const int numBytes = read32();
        meshAsTagfile.setSize(numBytes);
        readRaw(meshAsTagfile.begin(), numBytes);
        hkObjectResource* resource = hkSerializeUtil::loadOnHeap(
            meshAsTagfile.begin(), meshAsTagfile.getSize(), 0, hkSerializeUtil::LoadOptions());
        hkMemoryMeshBody* body = resource->getContents<hkMemoryMeshBody>();
        body->addReference();
        resource->removeReference();
        dg = new hkDisplayMesh(body);
        body->removeReference();
        break;
    }
    case 12: {
        readTransform(transform);
        hkDisplayWireframe* wireframe = new hkDisplayWireframe;
        readVectorArray(wireframe->m_lines);
        dg = wireframe;
        dg->m_transform = transform;
        break;
    }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
