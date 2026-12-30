// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/triInfo.h"
#include "types/sortByIndex.h"
#include "types/sortByKey.h"

// @f4 0x1418313c0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:507
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:418 + PC_PDB_2019 0x1418313c0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;

// src: Havok 2013.2 Common/Base/Types/Geometry/hkGeometry.h:18 + PC_PDB_2019
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const; // HK_DECLARE_POD_TYPE()

        void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }

        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };

    virtual ~hkGeometry();   // slot 0 (+0x0)
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> m_triangles;   // 0x20
};

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.h:18 + PC_PDB_2019
class hkGeometryUtils
{
public:
    static hkResult removeDuplicateTrianglesFast(struct hkGeometry& meshGeometry, hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>& newTriangles);
};

// @f4-second-body 0x1418355f0
hkUint64 hashTriangle(const hkGeometry::Triangle& t1)
{
    const int mask = (1<<21) - 1;
    hkUint64 x = t1.m_a & (mask);
    hkUint64 y = t1.m_b & (mask);
    hkUint64 z = t1.m_c & (mask);

    return (x<<42) | (y<<21) | z ;
}

typedef hkGeometryUtils hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkGeometry hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 48 ? 1 : -1];
typedef char hkl_off1_m_vertices[offsetof(hkl_t1, m_vertices) == 16 ? 1 : -1];
typedef char hkl_off1_m_triangles[offsetof(hkl_t1, m_triangles) == 32 ? 1 : -1];
typedef hkGeometry::Triangle hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_a[offsetof(hkl_t2, m_a) == 0 ? 1 : -1];
typedef char hkl_off2_m_b[offsetof(hkl_t2, m_b) == 4 ? 1 : -1];
typedef char hkl_off2_m_c[offsetof(hkl_t2, m_c) == 8 ? 1 : -1];
typedef char hkl_off2_m_material[offsetof(hkl_t2, m_material) == 12 ? 1 : -1];

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:358-378
static inline bool _sameTriangleConsideringWinding(const hkGeometry::Triangle& triA, const hkGeometry::Triangle& triB)
{
    const int* tA = reinterpret_cast<const int*>(&triA);
    const int* tB = reinterpret_cast<const int*>(&triB);

    return ((tA[0] == tB[0]) && (tA[1] == tB[1]) && (tA[2] == tB[2]))
        || ((tA[0] == tB[1]) && (tA[1] == tB[2]) && (tA[2] == tB[0]))
        || ((tA[0] == tB[2]) && (tA[1] == tB[0]) && (tA[2] == tB[1]));
}




// src: Havok 2013.2 Common/Base/Algorithm/Sort/hkSort.h:19, 180 + hkSort.inl:142-150
namespace hkAlgorithm
{
    template<typename T>
    __forceinline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<> void quickSortRecursive<triInfo, sortByKey>(triInfo* pArr, int d, int h, sortByKey cmpLess);
    template<> void quickSortRecursive<triInfo, sortByIndex>(triInfo* pArr, int d, int h, sortByIndex cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:418-492
hkResult hkGeometryUtils::removeDuplicateTrianglesFast(struct hkGeometry& meshGeometry, hkArray<hkGeometry::Triangle>& newTriangles)
{
    int size = meshGeometry.m_triangles.getSize();
    if (size == 0)
    {
        return HK_SUCCESS;
    }

    hkArray<triInfo>::Temp sortArray(size);
    if (sortArray.begin() == 0)
    {
        return HK_FAILURE;
    }

    for (int t = 0; t < meshGeometry.m_triangles.getSize(); t++)
    {
        hkGeometry::Triangle triangle = meshGeometry.m_triangles[t];
        if (triangle.m_a > triangle.m_b) { hkAlgorithm::swap(triangle.m_a, triangle.m_b); }
        if (triangle.m_a > triangle.m_c) { hkAlgorithm::swap(triangle.m_a, triangle.m_c); }
        if (triangle.m_b > triangle.m_c) { hkAlgorithm::swap(triangle.m_b, triangle.m_c); }

        triInfo& entry = sortArray[t];

        entry.m_key = hashTriangle(triangle);
        entry.m_index = t;
    }

    hkAlgorithm::quickSort(sortArray.begin(), sortArray.getSize(), sortByKey());

    for (int t = sortArray.getSize() - 1; t >= 1; t--)
    {
        const hkUint64 key1 = sortArray[t].m_key;

        int lastMatch = -1;
        for (int t2 = t - 1; t2 >= 0 && key1 == sortArray[t2].m_key; t2--)
        {
            hkGeometry::Triangle& tri1 = meshGeometry.m_triangles[sortArray[t].m_index];
            hkGeometry::Triangle& tri2 = meshGeometry.m_triangles[sortArray[t2].m_index];

            if (_sameTriangleConsideringWinding(tri1, tri2))
            {
                lastMatch = t2;
            }
        }

        if (lastMatch != -1)
        {
            sortArray.removeAt(t);
        }
    }

    hkAlgorithm::quickSort(sortArray.begin(), sortArray.getSize(), sortByIndex());

    newTriangles.clear();

    for (int t = 0; t < sortArray.getSize(); t++)
    {
        int originalIndex = sortArray[t].m_index;
        newTriangles.pushBack(meshGeometry.m_triangles[originalIndex]);
    }

    meshGeometry.m_triangles = newTriangles;
    return HK_SUCCESS;
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
