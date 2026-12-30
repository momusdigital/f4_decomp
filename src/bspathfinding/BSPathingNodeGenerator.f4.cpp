// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshMath.h"

// @f4 0x14255a6a0  bspathfinding/BSPathingNodeGenerator.cpp:457
// src: PC_PDB_2019 0x14255a6a0
// `anonymous namespace'::WaterNodeAndTangentModifyFunctor::operator()

extern "C" NiPoint3 NiPoint3_ZERO;


class BSPathingLocation {
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& aOther);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& aOther);

    float x, y, z;
    char pad[31];
    unsigned char flags;
    char pad2[4];
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    char pad[8];
    NiPoint3 Tangent;
};

namespace {

class WaterNodeAndTangentModifyFunctor {
public:
    const NiPoint3* planeNormal;
    const NiPoint3* planePoint;

    bool operator()(BSPathingNode& arNodeToModify) const;
};

bool WaterNodeAndTangentModifyFunctor::operator()(BSPathingNode& arNodeToModify) const
{
    BSPathingLocation nodeLoc(arNodeToModify.Location);
    NiPoint3 nodeLocation;
    nodeLocation.x = nodeLoc.x;
    nodeLocation.y = nodeLoc.y;
    nodeLocation.z = nodeLoc.z;

    float fplaneZ = nodeLoc.z;
    if (BSNavmeshMath::SnapPointToPlane(nodeLocation, *planeNormal, *planePoint, fplaneZ) &&
        fplaneZ > nodeLocation.z)
    {
        nodeLoc.x = nodeLocation.x;
        nodeLoc.y = nodeLocation.y;
        nodeLocation.z = fplaneZ;
        nodeLoc.z = fplaneZ;
        arNodeToModify.Location = nodeLoc;

        NiPoint3 nodeTangent;
        nodeTangent.x = arNodeToModify.Tangent.x;
        nodeTangent.y = arNodeToModify.Tangent.y;
        nodeTangent.z = arNodeToModify.Tangent.z;
        if (BSNavmeshMath::SnapPointToPlane(nodeTangent, NiPoint3_ZERO, *planePoint, nodeTangent.z))
        {
            arNodeToModify.Tangent.x = nodeTangent.x;
            arNodeToModify.Tangent.y = nodeTangent.y;
            arNodeToModify.Tangent.z = nodeTangent.z;
        }
    }

    arNodeToModify.Location.flags |= 0x10;
    return true;
}

} // namespace
