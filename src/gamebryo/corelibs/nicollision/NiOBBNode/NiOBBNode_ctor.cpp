#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <math.h>
#include <string.h>
#include "types/NiOBBRoot.h"
#include "NiAVObject.h"
#include "types/NiPick.h"

// src: PC_PDB_2019 0x141c030d0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (the game's global array new and delete over the memory manager, and their parameters)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (Gamebryo's block allocation)
void* NiMalloc(unsigned __int64 stSizeInBytes);
void NiFree(void* pvMem);

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (members, constructor and its parameter); both centres start at the origin and the axes and
// extents at zero, as the game's constructor (also out of line at 0x141c05240) stores them; the memset destinations
// are untyped, as the game's code shows: each block is zeroed on its own
class NiOBBox
{
public:
    NiOBBox(NiOBBRoot* pRoot = 0) : m_center(NiPoint3_ZERO), m_wCenter(NiPoint3_ZERO), m_pRoot(pRoot)
    {
        memset(m_basis, 0, sizeof(m_basis));
        memset((void*)m_extent, 0, sizeof(m_extent));
        memset(m_wBasis, 0, sizeof(m_wBasis));
        memset((void*)m_wExtent, 0, sizeof(m_wExtent));
    }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PDB 1.10.155 (virtual slots 0 to 4, members, constructor, CreateRecursive and their parameters)
class NiOBBNode
{
public:
    NiOBBNode(NiOBBRoot* pRoot, unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex,
              const NiPoint3* pWVertex, int iBinSize);
    virtual ~NiOBBNode();

    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3&, const NiPoint3&, NiPick&, bool&, NiAVObject*, unsigned int);

protected:
    void CreateRecursive(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex,
                         const NiPoint3* pWVertex, float* pArea, NiPoint3* pCentroid, int i0, int i1, int* pISplit,
                         int* pOSplit, int iBinSize);

    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

static inline void Scale(NiPoint3& pt, float fScalar)
{
    float inverse = 1.0f / fScalar;
    pt.x *= inverse;
    pt.y *= inverse;
    pt.z *= inverse;
}

static inline NiPoint3 Cross(const NiPoint3& a, const NiPoint3& pt)
{
    return NiPoint3(a.y * pt.z - a.z * pt.y, a.z * pt.x - a.x * pt.z, a.x * pt.y - a.y * pt.x);
}

// Builds the box tree over a triangle list: each triangle's area and centroid go to scratch arrays, the triangles'
// indices to a split array, and the tree is built recursively from them; the scratch arrays are freed after.
NiOBBNode::NiOBBNode(NiOBBRoot* pRoot, unsigned short usTriangles, const unsigned short* pTriList,
                     const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize)
{
    // each triangle's area and centroid
    float* pArea = static_cast<float*>(NiMalloc(sizeof(float) * usTriangles));
    NiPoint3* pCentroid = new NiPoint3[usTriangles];

    unsigned short triangle;
    unsigned short corner;
    for (triangle = 0, corner = 0; triangle < usTriangles; triangle++)
    {
        unsigned short first = pTriList[corner++];
        unsigned short second = pTriList[corner++];
        unsigned short third = pTriList[corner++];

        NiPoint3 firstEdge = pVertex[second];
        firstEdge -= pVertex[first];
        NiPoint3 secondEdge = pVertex[third];
        secondEdge -= pVertex[first];
        NiPoint3 normal = Cross(firstEdge, secondEdge);
        pArea[triangle] = 0.5f * normal.Length();

        NiPoint3& centroid = pCentroid[triangle];
        centroid = pVertex[first];
        centroid.x = pVertex[second].x + centroid.x;
        centroid.y = pVertex[second].y + centroid.y;
        centroid.z = pVertex[second].z + centroid.z;
        centroid += pVertex[third];
        Scale(centroid, 3.0f);
    }

    // the triangles in their first order, and the space to split them into
    int* pISplit = static_cast<int*>(NiMalloc(sizeof(int) * usTriangles));
    for (int index = 0; index < usTriangles; index++)
        pISplit[index] = index;
    int* pOSplit = static_cast<int*>(NiMalloc(sizeof(int) * usTriangles));

    CreateRecursive(pRoot, pTriList, pVertex, pWVertex, pArea, pCentroid, 0, usTriangles - 1, pISplit, pOSplit,
                    iBinSize);

    NiFree(pOSplit);
    NiFree(pISplit);
    delete[] pCentroid;
    NiFree(pArea);

    m_uiChangeStamp = 0;
}

