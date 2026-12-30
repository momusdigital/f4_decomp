// BSPathSmootherPOV: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/Sphere.h"

struct BSPathSmootherPOV
{
public:
    // src: PC_PDB_2019
    enum POV_TYPE
    {
        POV_TYPE_INVALID = -1,
        POV_TYPE_LEFT_VERTEX,
        POV_TYPE_RIGHT_VERTEX,
        POV_TYPE_START,
        POV_TYPE_GOAL,
        POV_TYPE_AVOIDNODE,
        POV_TYPE_AVOIDNODE_ACTOR,
        POV_TYPE_NAVMESH_START_EDGE_HELPER,
        POV_TYPE_NAVMESH_GOAL_EDGE_HELPER,
        POV_TYPE_AVOIDNODE_START_HELPER,
        POV_TYPE_AVOIDNODE_GOAL_HELPER,
    };

    int eType;   // 0x0
    Sphere SphereData;   // 0x4
    BSFastNavmeshEdgeHandle EdgeHandle;   // 0x18
    float fCostFactor;   // 0x30
    BSPathSmootherPOV *pAvoidNode;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QStart() const;
    bool QGoal() const;
    bool QLeftVert() const;
    bool QRightVert() const;
    bool QVert() const;
    bool QStartEdgeHelper() const;
    bool QGoalEdgeHelper() const;
    bool QAvoidActor() const;
    bool QStartAvoidHelper() const;
    bool QGoalAvoidHelper() const;
};   // 0x40
