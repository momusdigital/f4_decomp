#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "shared/AngleSinCos.h"

class BSNavmeshInfo;
class BSPathingNode;

// Which way round the circle an arc runs. The values are reasoned from the tangents this file builds: 0 gives the
// counter-clockwise tangent (-sin, cos).
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_COUNTERCLOCKWISE = 0,
    ANGLE_DIRECTION_CLOCKWISE = 1,
};


// A centre and a radius (member names reasoned; the PDB block names only the type).
struct Sphere
{
    NiPoint3 Center;   // 0x00
    float fRadius;     // 0x0c
};

// A triangle of a navmesh (0x10 bytes; member names reasoned).
struct BSFastNavmeshTriangleHandle
{
    BSFastNavmeshTriangleHandle() {}
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& arOther) : pNavmeshInfo(arOther.pNavmeshInfo), usTriangle(arOther.usTriangle) {}

    const BSNavmeshInfo* pNavmeshInfo;   // 0x00
    unsigned short usTriangle;           // 0x08
};

// An edge of a navmesh triangle (0x18 bytes; member names reasoned).
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriangleHandle
{
    unsigned int uiEdge;   // 0x10
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeLocation: an edge and a point on it)
struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;   // 0x18
};

// src: PC_PDB_2019 (BSPathSmootherPOV)
struct BSPathSmootherPOV
{
    enum POV_TYPE;

    POV_TYPE eType;                       // 0x00
    Sphere SphereData;                    // 0x04
    BSFastNavmeshEdgeHandle EdgeHandle;   // 0x18
    float fCostFactor;                    // 0x30
    BSPathSmootherPOV* pAvoidNode;        // 0x38
};

// src: PC_PDB_2019 (BSPathingLocation::BSPathingLocation; the object is 0x30 bytes and owns a cell reference)
class BSPathingLocation
{
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();

    char unknown_0000[0x30];
};

// src: PC_PDB_2019 (BSTArray<BSPathingNode,BSScrapArrayAllocator>::Add<BSPathingLocation,NiPoint3>)
template <class T, class Allocator>
class BSTArray
{
public:
    template <class A, class B>
    unsigned int Add(A aFirst, B aSecond);
};

// The height component given to the tangents of ground path nodes. Its real name is not in the published symbols,
// so it keeps its placeholder.
extern float NiPoint3_ZERO_z;

namespace
{
    struct GroundNodeAndTangentModifyFunctor
    {
        static float GetTangentHeight() { return NiPoint3_ZERO_z; }
    };

    // Adds a path node at an edge location, with the tangent the arc has there: three radii long, at right angles
    // to the direction the angle gives.
    template <class Modify>
    struct NodeAndTangentFunctor
    {
        // src: PC_PDB_2019 0x14255a4a0
        bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
        {
            BSFastNavmeshEdgeLocation newNodeLocation(arLocation);
            NiPoint3 kTangent;
            kTangent.z = Modify::GetTangentHeight();
            kTangent.x = arAngle.fSin;
            kTangent.y = arAngle.fCos;
            if (aeDir == ANGLE_DIRECTION_COUNTERCLOCKWISE)
                kTangent.x = -kTangent.x;
            else
                kTangent.y = -kTangent.y;
            kTangent *= arPOV.SphereData.fRadius * 3.0f;
            pNodes->Add(BSPathingLocation(newNodeLocation), kTangent);
            return true;
        }

        BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;   // 0x00
    };

    template struct NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor>;
}
