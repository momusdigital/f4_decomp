// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCompositeShape.h"
#include "types/FlexCollisionGeometry.h"
extern "C"
{
    extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_utility[16 * 4];
}

// @f4 0x140274b50  shared/nvflex/utility.cpp:785
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility


class hknpHeightFieldShape : public hknpCompositeShape
{
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};
class hknpCompressedHeightFieldShape : public hknpHeightFieldShape
{
  public:
    hkArray<hkUint16> m_storage, m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset, m_scale;
};

template <class T> class MeshArray : public BSTArray<T, BSTArrayHeapAllocator>
{
  public:
    MeshArray() {}
    ~MeshArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    bool SetSize(unsigned newSize)
    {
        if (newSize != 0 && newSize != size)
        {
            if (newSize > this->capacity)
            {
                bool ok = this->capacity == 0 ? this->Allocate(newSize, sizeof(T))
                                              : this->Reallocate(newSize, size, 0, 0, sizeof(T));
                if (!ok)
                    return false;
                Construct(size, newSize - size);
            }
            else if (newSize >= size)
            {
                Construct(size, newSize - size);
            }
        }
        size = newSize;
        return true;
    }
    void Construct(unsigned first, unsigned count)
    {
        T* item = static_cast<T*>(this->data) + first;
        for (unsigned i = 0; i < count; ++i, ++item)
            new (item) T;
    }
};

struct FlexTriangleMesh;
extern "C" void flexUpdateTriangleMesh(FlexTriangleMesh* mesh, const float* positions, const int* indices,
                                       int numVertices, int numTriangles, const float* lower,
                                       const float* upper, int flags);

template <class T> inline T Min(T a, T b)
{
    return !(a >= b) ? a : b;
}
template <class T> inline T Max(T a, T b)
{
    return a > b ? a : b;
}

namespace NVFlex
{
namespace timer
{
class CPU;
}
template <class T> class Timer
{
    const char* name;
    double enterTime;
    bool myTimerOff;

  public:
    Timer(const char*);
    ~Timer();
};
struct CollisionObjectInfo;
struct Quaternion;
class PinnedArrayAllocator
{
  public:
    void* data;
    unsigned capacity;
};
class CollisionGeometryCache
{
  public:
    FlexTriangleMesh* FindTriangleMesh(const hknpShape* parent, unsigned key);
    FlexTriangleMesh* CreateTriangleMesh(const hknpShape* parent, unsigned key);
};
struct TriangleIndices
{
    int v0, v1, v2;
    TriangleIndices() : v0(-1), v1(-1), v2(-1) {}
    TriangleIndices(int a, int b, int c) : v0(a), v1(b), v2(c) {}
};
void getMeshShape(const hknpShape& s, FlexTriangleMesh* mesh, const hkTransformf& trans, float scale,
                  bool bodyIsInCache, CollisionObjectInfo& objectInfo,
                  BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMins,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMaxs,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& positions,
                  BSTArray<Quaternion, PinnedArrayAllocator>& rotations,
                  BSTArray<NiPoint4, PinnedArrayAllocator>& prevPositions,
                  BSTArray<Quaternion, PinnedArrayAllocator>& prevRotations,
                  BSTArray<int, PinnedArrayAllocator>& offsets, BSTArray<int, PinnedArrayAllocator>& flags);
}

namespace NVFlex
{
// src: PC_PDB_2019 0x140274b50
void convertCompressedHeightFieldShape(
    CollisionGeometryCache* cache, const hknpCompressedHeightFieldShape& shape, const hkTransformf& trans,
    float scale, float flexRadius, bool bodyIsInCache, CollisionObjectInfo& objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator>& aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator>& positions,
    BSTArray<Quaternion, PinnedArrayAllocator>& rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator>& prevPositions,
    BSTArray<Quaternion, PinnedArrayAllocator>& prevRotations, BSTArray<int, PinnedArrayAllocator>& offsets,
    BSTArray<int, PinnedArrayAllocator>& flags)
{
    Timer<timer::CPU> t("NVFlex::convertCompressedHeightFieldShape");
    FlexTriangleMesh* mesh = cache->FindTriangleMesh(&shape, 0);
    if (!mesh)
    {
        MeshArray<NiPoint3> vertices;
        MeshArray<TriangleIndices> indices;
        NiPoint3 lower(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
        NiPoint3 upper(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
        int xRes = shape.m_intSizeX;
        int zRes = shape.m_intSizeZ;
        int stride = zRes + 1;
        unsigned numVertices = (xRes + 1) * stride;
        unsigned numTriangles = xRes * zRes * 2;
        vertices.SetSize(numVertices);
        indices.SetSize(numTriangles);

        const hkVector4f& intToFloat = shape.m_intToFloatScale;
        float scaleX = intToFloat.getComponent<0>().getReal();
        float scaleY = intToFloat.getComponent<1>().getReal();
        float scaleZ = intToFloat.getComponent<2>().getReal();
        const hkArray<hkUint16>& storage = shape.m_storage;
        unsigned vertex = 0;
        for (int i = 0; i <= xRes; ++i)
        {
            for (int j = 0; j <= zRes; ++j)
            {
                float height = storage[i * stride + j] * shape.m_scale + shape.m_offset;
                hkVector4f p;
                p.set(j * scaleZ, height * scaleY, i * scaleX, 0.0f);
                NiPoint3 v;
                v.x = p.getComponent(0).getReal() * 69.99125f;
                v.y = p.getComponent(1).getReal() * 69.99125f;
                v.z = p.getComponent(2).getReal() * 69.99125f;
                NiPoint3& position = vertices[vertex];
                vertices[vertex].x = v.x;
                position.y = v.y;
                position.z = v.z;
                float lowerX = Min(lower.x, v.x);
                float lowerY = Min(lower.y, v.y);
                float lowerZ = Min(lower.z, v.z);
                lower.x = lowerX;
                lower.y = lowerY;
                lower.z = lowerZ;
                float upperX = Max(upper.x, v.x);
                float upperY = Max(upper.y, v.y);
                float upperZ = Max(upper.z, v.z);
                upper.x = upperX;
                upper.y = upperY;
                upper.z = upperZ;
                ++vertex;
            }
        }

        unsigned triangle = 0;
        for (int i = 0; i < xRes; ++i)
        {
            for (int j = 0; j < zRes; ++j)
            {
                int v0 = i * stride + j;
                int v1 = v0 + 1;
                int v2 = v0 + stride;
                int v3 = v2 + 1;
                if ((i + j) & 1)
                {
                    indices[triangle] = TriangleIndices(v0, v2, v1);
                    indices[triangle + 1] = TriangleIndices(v2, v3, v1);
                }
                else
                {
                    indices[triangle] = TriangleIndices(v0, v2, v3);
                    indices[triangle + 1] = TriangleIndices(v0, v3, v1);
                }
                triangle += 2;
            }
        }

        if (indices.size != 0)
        {
            mesh = cache->CreateTriangleMesh(&shape, 0);
            flexUpdateTriangleMesh(mesh, &vertices[0].x, &indices[0].v0, vertices.size, indices.size,
                                   &lower.x, &upper.x, 0);
        }
    }
    if (mesh)
        getMeshShape(shape, mesh, trans, scale, bodyIsInCache, objectInfo, geometries, aabbMins, aabbMaxs,
                     positions, rotations, prevPositions, prevRotations, offsets, flags);
}
} // namespace NVFlex
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
