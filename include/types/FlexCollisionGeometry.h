// FlexCollisionGeometry: union
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FlexCollisionCapsule.h"
#include "types/FlexCollisionPlane.h"
#include "types/FlexCollisionSDF.h"
#include "types/FlexCollisionSphere.h"
#include "types/FlexCollisionTriangleMesh.h"

union FlexCollisionGeometry
{
public:
    union
    {
        FlexCollisionSphere mSphere;   // 0x0
        FlexCollisionCapsule mCapsule;   // 0x0
        FlexCollisionPlane mPlane;   // 0x0
        FlexCollisionTriangleMesh mTriMesh;   // 0x0
        FlexCollisionSDF mSDF;   // 0x0
    };
};   // 0x10
