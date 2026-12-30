// Functions of gamebryo/corelibs/nicollision/NiOBBNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint4.h"
#include "NiAVObject.h"
#include "types/NiOBBRoot.h"

// @f4 0x141c04140  gamebryo/corelibs/nicollision/NiOBBNode.cpp:142
namespace ns_NiOBBNode_ComputeOBB {
// src: PC_PDB_2019 0x141c04140 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, operators)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return NiPoint3(scale * point.x, scale * point.y, scale * point.z);
}


// src: PDB 1.10.155 (member, constructors, EigenSolveSymmetric)
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& aRhs)
    {
        m_pEntry[0] = aRhs.m_pEntry[0];
        m_pEntry[1] = aRhs.m_pEntry[1];
        m_pEntry[2] = aRhs.m_pEntry[2];
    }

    void EigenSolveSymmetric(float[3], NiPoint3[3]);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, default constructor, MakeIdentity)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    void MakeIdentity();

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (members, GetCenter, GetBasis, GetExtent, SetRoot, Transform)
class NiOBBox
{
public:
    NiPoint3& GetCenter() { return m_center; }
    NiPoint3* GetBasis() { return m_basis; }
    float* GetExtent() { return m_extent; }
    void SetRoot(NiOBBRoot* pRoot) { m_pRoot = pRoot; }
    void Transform(const NiTransform&);

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PDB 1.10.155 (slot 0, members, ComputeOBB, ComputeCovarianceAndMean)
class NiOBBNode
{
public:
    virtual ~NiOBBNode();

    void ComputeOBB(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
                    NiPoint3* pCentroid, int i0, int i1, int* pISplit);

protected:
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short*, const NiPoint3*, float*, NiPoint3*, int, int, int*);

    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// Fits the node's box to the triangles pISplit[i0..i1]: the axes are the eigenvectors of the triangles' covariance,
// the extents the half spans of the vertices along them, and the centre moves to the middle of those spans.
void NiOBBNode::ComputeOBB(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
                           NiPoint3* pCentroid, int i0, int i1, int* pISplit)
{
    NiPoint3& boxCenter = m_box.GetCenter();
    NiPoint3* axes = m_box.GetBasis();
    float* halfSizes = m_box.GetExtent();

    NiMatrix3 C = ComputeCovarianceAndMean(pTriList, pVertex, pArea, pCentroid, i0, i1, pISplit);
    float eigenvalue[3];
    C.EigenSolveSymmetric(eigenvalue, axes);

    // the lowest and highest projections on the three axes
    NiPoint3 low(0.0f, 0.0f, 0.0f);
    NiPoint3 high(0.0f, 0.0f, 0.0f);
    for (unsigned short index = (unsigned short)i0; index <= i1; index++)
    {
        int triangle = pISplit[index];
        int corner = 3 * triangle;
        const NiPoint3& first = pVertex[pTriList[corner++]];
        const NiPoint3& second = pVertex[pTriList[corner++]];
        const NiPoint3& third = pVertex[pTriList[corner++]];

        NiPoint3 offset;
        float along0, along1, along2;

        offset = first - boxCenter;
        along0 = axes[0] * offset;
        along1 = axes[1] * offset;
        along2 = axes[2] * offset;
        if (along0 < low.x) low.x = along0; else if (along0 > high.x) high.x = along0;
        if (along1 < low.y) low.y = along1; else if (along1 > high.y) high.y = along1;
        if (along2 < low.z) low.z = along2; else if (along2 > high.z) high.z = along2;

        offset = second - boxCenter;
        along0 = axes[0] * offset;
        along1 = axes[1] * offset;
        along2 = axes[2] * offset;
        if (along0 < low.x) low.x = along0; else if (along0 > high.x) high.x = along0;
        if (along1 < low.y) low.y = along1; else if (along1 > high.y) high.y = along1;
        if (along2 < low.z) low.z = along2; else if (along2 > high.z) high.z = along2;

        offset = third - boxCenter;
        along0 = axes[0] * offset;
        along1 = axes[1] * offset;
        along2 = axes[2] * offset;
        if (along0 < low.x) low.x = along0; else if (along0 > high.x) high.x = along0;
        if (along1 < low.y) low.y = along1; else if (along1 > high.y) high.y = along1;
        if (along2 < low.z) low.z = along2; else if (along2 > high.z) high.z = along2;
    }

    NiPoint3 halfSpan = 0.5f * (high - low);
    halfSizes[0] = halfSpan.x;
    halfSizes[1] = halfSpan.y;
    halfSizes[2] = halfSpan.z;

    NiPoint3 shift = 0.5f * (high + low);
    boxCenter += axes[0] * shift.x + axes[1] * shift.y + axes[2] * shift.z;

    // the world box from the model box
    NiTransform I;
    I.MakeIdentity();
    m_box.Transform(I);

    m_box.SetRoot(pRoot);
}
}   // namespace ns_NiOBBNode_ComputeOBB

// @f4 0x141c04b20  gamebryo/corelibs/nicollision/NiOBBNode.cpp:272
namespace ns_NiOBBNode_DivideTriangles {
struct PartitionPoint
{
    float x, y, z;
    PartitionPoint operator-(const PartitionPoint& other) const {
        PartitionPoint d = *this;
        d.x -= other.x;
        d.y -= other.y;
        d.z -= other.z;
        return d;
    }
    float Dot(const PartitionPoint& other) const { return x * other.x + y * other.y + z * other.z; }
};

class NiOBBNode
{
    virtual ~NiOBBNode();
    struct Box { PartitionPoint center, axis[3]; } box;
public:
    void Split(const PartitionPoint* centroids, int first, int last, const int* triangles,
               int& leftEnd, int& rightBegin, int* split) const;
};

// src: RTTI and the bounding box tree builder
void NiOBBNode::Split(const PartitionPoint* pCentroid, int i0, int i1, const int* pISplit,
                      int& j0, int& j1, int* pOSplit) const
{
    const int lo = i0;
    const int middle = (lo + i1) / 2;
    j0 = lo - 1;
    j1 = i1 + 1;
    const Box& bounds = box;
    const PartitionPoint* currentAxis = bounds.axis;
    int direction, i;
    for (direction = 0; direction < 3 && (j0 < lo || j1 > i1); ++direction) {
        j0 = lo - 1;
        j1 = i1 + 1;
        const PartitionPoint& origin = bounds.center;
        for (i = lo; i <= i1; ++i) {
            const PartitionPoint& splitAxis = currentAxis[direction];
            int tri = pISplit[i];
            const PartitionPoint& point = pCentroid[tri];
            PartitionPoint d = point - origin;
            float side = d.Dot(splitAxis);
            if (side > 0.0f)
                pOSplit[++j0] = tri;
            else if (side < 0.0f)
                pOSplit[--j1] = tri;
            else if (i <= middle)
                pOSplit[++j0] = tri;
            else
                pOSplit[--j1] = tri;
        }
    }
    if (direction == 3 && (j0 < lo || j1 > i1)) {
        j0 = middle;
        j1 = middle + 1;
        for (i = lo; i <= i1; ++i)
        {
            const int& in = pISplit[i];
            int& out = pOSplit[i];
            out = in;
        }
    }
}
}   // namespace ns_NiOBBNode_DivideTriangles

// @f4 0x141c04fe0  gamebryo/corelibs/nicollision/NiOBBNode.cpp:406
namespace ns_NiOBBNode_BoxBoxCollision {
// src: PC_PDB_2019 0x141c04fe0
// NiOBBNode::BoxBoxCollision


struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    bool operator!=(const NiPoint3& pt) const { return !(*this == pt); }
    NiPoint3 operator*(float scalar) const { return NiPoint3(x * scalar, y * scalar, z * scalar); }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    friend NiPoint3 operator*(float scalar, const NiPoint3& pt)
    {
        return NiPoint3(scalar * pt.x, scalar * pt.y, scalar * pt.z);
    }
};

extern NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

struct NiOBBRoot
{
    uint8_t rootData[0x1c];
    NiPoint3 m_kVelocity; // +0x1c
};

struct NiOBBox
{
    uint8_t axisData[0x3c];
    NiPoint3 m_kCenter;   // +0x3c
    uint8_t extentData[0x30];
    NiOBBRoot* m_pkRoot;  // +0x78

    NiPoint3 GetCenter() const { return m_kCenter; }

    int FindIntersection(const NiOBBox& kBox, float& fTime, NiPoint3& kIntersect);  // FindIntersection
    void ComputeNormal(const NiPoint3& kPoint, NiPoint3& kNormal) const;         // ComputeNormal
};

struct NiCollisionGroup
{
    struct Intersect
    {
        NiAVObject* pkRoot0;
        NiAVObject* pkRoot1;
        NiAVObject* pkObj0;
        NiAVObject* pkObj1;
        float fTime;
        NiPoint3 kPoint;
        NiPoint3 kNormal0;
        NiPoint3 kNormal1;
        void* pvCallbackData0;
        void* pvCallbackData1;

        Intersect()
            : pkRoot0(0), pkRoot1(0), pkObj0(0), pkObj1(0), fTime(0.0f), kPoint(NiPoint3_ZERO),
              kNormal0(NiPoint3_ZERO), kNormal1(NiPoint3_ZERO), pvCallbackData0(0), pvCallbackData1(0)
        {
        }
    };
};

struct NiOBBNode
{
    void* vtable;
    NiOBBox m_box;        // +0x08
    NiOBBNode* m_pLeft;   // +0x88
    NiOBBNode* m_pRight;  // +0x90
    uint32_t m_uiChangeStamp;

    int CollisionCallback(NiCollisionGroup::Intersect& kIntr); // CollisionCallback
    int BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
                      NiAVObject* pkObj1, bool& bCollision);
};

int NiOBBNode::BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
                             NiAVObject* pkObj1, bool& bCollision)
{
    NiCollisionGroup::Intersect intr;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;

    const NiPoint3 kVelocity0 = m_box.m_pkRoot->m_kVelocity;
    const NiPoint3 kVelocity1 = pTestNode->m_box.m_pkRoot->m_kVelocity;
    int bIntersect;
    if (kVelocity0.x == NiPoint3_ZERO.x && kVelocity0.y == NiPoint3_ZERO.y && kVelocity0.z == NiPoint3_ZERO.z
        && kVelocity1.x == NiPoint3_ZERO.x && kVelocity1.y == NiPoint3_ZERO.y && kVelocity1.z == NiPoint3_ZERO.z)
    {
        intr.fTime = 0.0f;
        intr.kPoint = (pTestNode->m_box.m_kCenter + m_box.m_kCenter) * 0.5f;
        bIntersect = 1;
    }
    else
        bIntersect = m_box.FindIntersection(pTestNode->m_box, intr.fTime, intr.kPoint);

    if (bIntersect)
    {
        bCollision = true;
        m_box.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestNode->m_box.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    return 0;
}
}   // namespace ns_NiOBBNode_BoxBoxCollision
