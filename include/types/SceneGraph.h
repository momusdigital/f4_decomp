// SceneGraph: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSceneGraph.h"

class NiRTTI;

class SceneGraph : public BSSceneGraph
{
public:
    virtual ~SceneGraph();
    virtual const NiRTTI *GetRTTI() const;
    virtual float GetNearDistance();
    virtual float GetFarDistance();

    float fCustomNearDistance;   // 0x160
    float fCustomFarDistance;   // 0x164
    bool bCustomNearDistanceActive;   // 0x168
    bool bCustomFarDistanceActive;   // 0x169
};   // 0x170
