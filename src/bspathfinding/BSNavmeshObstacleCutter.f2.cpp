// Functions of bspathfinding/BSNavmeshObstacleCutter in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "NiTransform.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "types/BSNavmeshTriangle.h"

// @f4 0x14255cbd0  bspathfinding/BSNavmeshObstacleCutter.cpp:139
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshObstacleCutter_Segment_GetClosestPoint {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct NiPoint2
{
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float Dot(const NiPoint2& aRhs) const { return x * aRhs.x + y * aRhs.y; }
    float SqrLength() const { return x * x + y * y; }
    float x;
    float y;
};

inline NiPoint3 operator/(const NiPoint3& a, float f) { float fInv = 1.0f / f; return a * fInv; }

namespace BSNavmeshObstacleCutter
{
class Segment
{
public:
    void GetClosestPoint(const NiPoint3& arPoint, NiPoint3& arClosestPoint) const;

    NiPoint3 Pos0;
    NiPoint3 Pos1;
};
}

// src: PC_PDB_2019 0x14255cbd0
void BSNavmeshObstacleCutter::Segment::GetClosestPoint(const NiPoint3& arPoint, NiPoint3& arClosestPoint) const
{
    NiPoint2 kPointOffset(arPoint.x - Pos0.x, arPoint.y - Pos0.y);
    NiPoint2 kSegDir(Pos1.x - Pos0.x, Pos1.y - Pos0.y);
    float fDot = kSegDir.Dot(kPointOffset);
    if (fDot > 0.0f)
    {
        float fLengthSqr = kSegDir.SqrLength();
        if (fDot < fLengthSqr)
        {
            arClosestPoint = Pos0 + (Pos1 - Pos0) * fDot / fLengthSqr;
            return;
        }
    }
    arClosestPoint = (fDot <= 0.0f) ? Pos0 : Pos1;
}
}   // namespace ns_BSNavmeshObstacleCutter_Segment_GetClosestPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14255ccd0  bspathfinding/BSNavmeshObstacleCutter.cpp:154
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshObstacleCutter_Segment_GetPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, struct and member names of the stand-in type)
namespace BSNavmeshObstacleCutter
{
	struct Segment
	{
		NiPoint3 Pos0;
		NiPoint3 Pos1;

		float GetPosition(const NiPoint3& arPos, float afHeight) const; // src: PC_PDB_2019 0x14255ccd0
	};
}

// src: PC_PDB_2019 0x14255ccd0
float BSNavmeshObstacleCutter::Segment::GetPosition(const NiPoint3& arPos, float afHeight) const
{
	NiPoint3 kVec = arPos - Pos0;
	NiPoint3 kDir = Pos1 - Pos0;
	float fLengthSquared = kDir.Dot(kDir);
	float fDot = kDir.Dot(kVec);
	float fFactor;
	if (fDot > 0.0f && fDot < fLengthSquared)
		fFactor = fDot / fLengthSquared;
	else
		fFactor = fDot <= 0.0f ? 0.0f : 1.0f;
	NiPoint3 kPoint = Pos0 + kDir * fFactor;
	float fX = arPos.x - kPoint.x;
	float fY = arPos.y - kPoint.y;
	float fZ = arPos.z - kPoint.z;
	if (fZ > afHeight)
		fZ -= afHeight;
	else if (fZ > 0.0f)
		fZ = 0.0f;
	if (fY * fY + fX * fX >= 25.0f || fabsf(fZ) >= 64.0f)
		return -FLT_MAX;
	return 1.0f - fFactor;
}
}   // namespace ns_BSNavmeshObstacleCutter_Segment_GetPosition
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14255d060  bspathfinding/BSNavmeshObstacleCutter.cpp:209
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshObstacleCutter_ClipTriangle {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline void SetRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
static inline void CopyRow(NiPoint4 &dest, const NiPoint4 &src) {
    SetRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
}

struct BSNavmeshVertex : NiPoint3 {
    BSNavmeshVertex(const NiPoint3 &p) : NiPoint3(p) {}
};
template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
class BSNavmesh {
  public:
    char baseData[0x10];
    NavArray<BSNavmeshVertex> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    unsigned short AddVertex(const BSNavmeshVertex &aVertex);
};
static inline __m128 AsVector(const NiPoint3A &p) { return _mm_load_ps(&p.x); }
struct __declspec(align(16)) Margin : NiPoint3A {
    Margin(float v) {
        x = v;
        y = v;
        z = v;
    }
};
class BSNavmeshObstacleData {
  public:
    char header[0x20];
    NiPoint3 position;
    char obstacleShape[0x70 - 0x2c];
    NiMatrix3 rotation;
    char localBounds[0x20];
    __declspec(align(16)) NiPoint3A boundMin, boundMax;
};
namespace BSNavmeshMath {
struct OrientedBoundingBox {
    OrientedBoundingBox() { transform.m_fScale = 1.0f; }
    NiTransform transform;
    NiPoint3 min, max;
    bool Contains2D(const NiPoint3 &arPoint) const;
};
}
static inline NiPoint3 PointFromVector(__m128 p) { return NiPoint3(p.m128_f32[0], p.m128_f32[1], p.m128_f32[2]); }

class BSNavmeshObstacleCutter {
    BSNavmeshObstacleData *spObstacle;
    struct Segment {
        NiPoint3 start, end;
        Segment(const NiPoint3 &a, const NiPoint3 &b) : start(a), end(b) {}
    };
    struct Plane;
    void SplitEdge(BSNavmesh &arNavmesh, unsigned short ausPrimaryTriIndex, int aiPrimarySplitEdgeIndex,
                   unsigned short ausCutVertIndex);
    bool ClipTriangle(BSNavmesh &arNavmesh, unsigned short ausTriIndex, const Plane &arPlane);
};

struct BSNavmeshObstacleCutter::Plane {
    NiPoint3 normal;
    float distance;
    float Distance(const NiPoint3 &p) const { return normal.Dot(p) - distance; }
    bool GetIntersection(const Segment &arSegment, NiPoint3 &arOutIntersection) const;
};

// src: PC_PDB_2019 0x14255d060
bool BSNavmeshObstacleCutter::ClipTriangle(BSNavmesh &arNavmesh, unsigned short ausTriIndex,
                                           const Plane &arPlane) {
    bool clipped = false;
    BSNavmeshMath::OrientedBoundingBox obb;
    const NiMatrix3 &rotation = spObstacle->rotation;
    CopyRow(obb.transform.m_Rotate.m_pEntry[0], rotation.m_pEntry[0]);
    CopyRow(obb.transform.m_Rotate.m_pEntry[1], rotation.m_pEntry[1]);
    CopyRow(obb.transform.m_Rotate.m_pEntry[2], rotation.m_pEntry[2]);
    obb.transform.m_Translate = spObstacle->position;
    obb.transform.m_fScale = 1.0f;
    obb.min = PointFromVector(_mm_sub_ps(AsVector(spObstacle->boundMin), AsVector(Margin(0.1f))));
    obb.max = PointFromVector(_mm_add_ps(AsVector(spObstacle->boundMax), AsVector(Margin(0.1f))));

    const BSNavmeshTriangle &tri = arNavmesh.Triangles[ausTriIndex];
    unsigned short first = tri.Vertices[0], second = tri.Vertices[1], third = tri.Vertices[2];
    NiPoint3 vertPos[3] = {arNavmesh.Vertices[first], arNavmesh.Vertices[second], arNavmesh.Vertices[third]};
    Segment edges[3] = {Segment(vertPos[0], vertPos[1]), Segment(vertPos[1], vertPos[2]),
                        Segment(vertPos[2], vertPos[0])};

    bool bisVertOnPlane[3];
    int behind = 0, on = 0;
    for (int i = 0; i < 3; ++i) {
        float d = arPlane.Distance(vertPos[i]);
        bisVertOnPlane[i] = d >= -7.5f && d <= 0.1f;
        if (d < 0.1f)
            ++behind;
        if (bisVertOnPlane[i])
            ++on;
    }

    if (behind != 3 && on != 2) {
        if (on == 3) {
            clipped = true;
        } else {
            for (int i = 0; i < 3 && !clipped; ++i) {
                if (bisVertOnPlane[i])
                    continue;
                int next = (i + 1) % 3;
                if (bisVertOnPlane[next])
                    continue;
                NiPoint3 intersection;
                if (arPlane.GetIntersection(edges[i], intersection) && obb.Contains2D(intersection) &&
                    (vertPos[i] - intersection).SqrXYLength() > 56.25f &&
                    (vertPos[next] - intersection).SqrXYLength() > 56.25f) {
                    unsigned short index = arNavmesh.AddVertex(BSNavmeshVertex(intersection));
                    if (index != first && index != second && index != third) {
                        SplitEdge(arNavmesh, ausTriIndex, i, index);
                        clipped = true;
                    }
                }
            }
        }
    }
    return clipped;
}
}   // namespace ns_BSNavmeshObstacleCutter_ClipTriangle
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
