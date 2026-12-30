#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x142510f30 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and constant names, the constant's value, layouts)
// Private stand-ins until include/ has these types.

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// The game's global array new over the memory manager.
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPoint) : x(kPoint.x), y(kPoint.y), z(kPoint.z) {}

    NiPoint3 operator-(const NiPoint3& kPoint) const
    {
        NiPoint3 kDifference(*this);
        kDifference -= kPoint;
        return kDifference;
    }

    NiPoint3& operator-=(const NiPoint3& kPoint)
    {
        x -= kPoint.x;
        y -= kPoint.y;
        z -= kPoint.z;
        return *this;
    }

    NiPoint3& operator=(const NiPoint3& kPoint)
    {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshBounds
{
public:
    struct NavMeshBoundsTriangle
    {
        unsigned short Vertices[3];
    };

    NiPoint3 BoundingBoxMin;
    NiPoint3 BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    unsigned short uiNumTriangles;
    unsigned short uiNumVertices;
};

class BSCompressedNavmeshBounds
{
public:
    struct NavMeshBoundsTriangle
    {
        unsigned char Vertices[3];
    };

    struct NavMeshBoundsVertex
    {
        unsigned char Coords[3];
    };

    void FromBSNavmeshBounds(const BSNavmeshBounds& arBounds);

    static const float fMaxCoordSC;

    NiPoint3 BoundingBoxMin;
    NiPoint3 BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NavMeshBoundsVertex* pVertices;
    unsigned char uiNumTriangles;
    unsigned char uiNumVertices;
};

const float BSCompressedNavmeshBounds::fMaxCoordSC = 250.0f;

// Packs navmesh bounds into bytes: the same box, at most 255 triangles with byte vertex indices, and at most 255
// vertices, each coordinate scaled from the box's minimum to 0..250 (fMaxCoordSC) along its axis.
void BSCompressedNavmeshBounds::FromBSNavmeshBounds(const BSNavmeshBounds& arBounds)
{
    BoundingBoxMin = arBounds.BoundingBoxMin;
    BoundingBoxMax = arBounds.BoundingBoxMax;

    if (arBounds.uiNumTriangles)
    {
        uiNumTriangles = (unsigned char)((255 < arBounds.uiNumTriangles) ? 255 : arBounds.uiNumTriangles);
        pTriangles = new NavMeshBoundsTriangle[uiNumTriangles];
        for (unsigned short i = 0; i < uiNumTriangles; ++i)
        {
            pTriangles[i].Vertices[0] = (unsigned char)arBounds.pTriangles[i].Vertices[0];
            pTriangles[i].Vertices[1] = (unsigned char)arBounds.pTriangles[i].Vertices[1];
            pTriangles[i].Vertices[2] = (unsigned char)arBounds.pTriangles[i].Vertices[2];
        }
    }

    if (arBounds.uiNumVertices)
    {
        uiNumVertices = (unsigned char)((255 < arBounds.uiNumVertices) ? 255 : arBounds.uiNumVertices);
        pVertices = new NavMeshBoundsVertex[uiNumVertices];

        NiPoint3 kSize = BoundingBoxMax - BoundingBoxMin;
        float fScaleX = (kSize.x >= 1.0f) ? fMaxCoordSC / kSize.x : fMaxCoordSC;
        float fScaleY = (kSize.y >= 1.0f) ? fMaxCoordSC / kSize.y : fMaxCoordSC;
        float fScaleZ = (kSize.z >= 1.0f) ? fMaxCoordSC / kSize.z : fMaxCoordSC;

        for (unsigned short i = 0; i < uiNumVertices; ++i)
        {
            const NiPoint3& kVertex = arBounds.pVertices[i];
            NavMeshBoundsVertex& kPacked = pVertices[i];
            kPacked.Coords[0] = (unsigned char)((kVertex.x - BoundingBoxMin.x) * fScaleX);
            kPacked.Coords[1] = (unsigned char)((kVertex.y - BoundingBoxMin.y) * fScaleY);
            kPacked.Coords[2] = (unsigned char)((kVertex.z - BoundingBoxMin.z) * fScaleZ);
        }
    }
}
